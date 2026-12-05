"""Compare a compiled function with the original bytes in Morrowind.exe.

A function matches when:
  * every byte that is not a relocation site is identical,
  * every relocation resolves to the same address the original uses:
      - calls/references to functions in build/units.json,
      - named data in build/symbols.json,
      - imports (__imp_ symbols) through the image's import table,
      - jump tables and labels inside the function itself,
  * or, for literals the compiler emits into the object (string literals,
    float constants), the original's pointer targets identical bytes,
  * and the original function has the same length (the rest up to the next
    function in build/function_index.json is padding).
"""
from __future__ import annotations

import struct
from dataclasses import asdict, dataclass, field

from .coff import REL_DIR32, REL_REL32, RELOC_NAMES, SYM_CLASS_STATIC, CoffObject, FunctionBlob
from .pe import PEImage
from .project import Resolver, fmt_addr

PAD = (0x90, 0xCC)
MAX_LITERAL = 4096


@dataclass
class RelocCheck:
    offset: int
    type: str
    symbol: str
    status: str            # ok | bad | unresolved | literal | literal-bad
    expected: int | None   # value the original should hold at the site
    original: int          # value the original holds
    implied_target: int    # where the original's reference points
    note: str = ""


@dataclass
class Result:
    name: str
    address: int
    status: str            # match | mismatch | unresolved | missing | error
    size: int = 0
    original_size: int | None = None
    diff_bytes: int = 0
    first_diff: int | None = None
    relocs: list[RelocCheck] = field(default_factory=list)
    message: str = ""

    def to_json(self) -> dict:
        d = asdict(self)
        d["address"] = fmt_addr(self.address)
        for r in d["relocs"]:
            r["expected"] = None if r["expected"] is None else fmt_addr(r["expected"])
            r["original"] = fmt_addr(r["original"])
            r["implied_target"] = fmt_addr(r["implied_target"])
        return d


def _trim_padding(b: bytes) -> bytes:
    n = len(b)
    while n and b[n - 1] in PAD:
        n -= 1
    return b[:n]


def function_bytes(blob: FunctionBlob) -> bytes:
    """The function's bytes without trailing padding (kept if a relocation reaches into it)."""
    trimmed = _trim_padding(blob.data)
    if any(r.offset + 4 > len(trimmed) for r in blob.relocs):
        return blob.data
    return trimmed


def _literal_matches(img: PEImage, obj: CoffObject, sym, addend: int, target: int) -> tuple[bool, str]:
    sec = obj.section(sym.section)
    start, end = obj.symbol_extent(sym)
    lo = start + addend
    # Local const arrays are often coalesced: the compiler may address a
    # neighbouring array as "symbol + size".  Allow the addend to land just
    # past this symbol's extent, but still inside the same section; the bytes
    # are compared against the object data below.
    if not (start <= lo <= len(sec.data)):
        return False, "addend points outside the literal"
    # A reference inside the literal only needs that symbol's bytes.  If the
    # addend lands at/after the extent, it may name a coalesced neighbour, so
    # retain the old bounded-overrun behaviour.
    hi = min(len(sec.data), end if lo < end else lo + MAX_LITERAL)
    if hi <= lo:
        if lo == len(sec.data):
            # one-past-the-end pointer, e.g. a loop bound over a const array
            return True, "pointer is the end of the literal"
        return False, "addend points outside the literal"
    want = sec.data[lo:hi]
    try:
        have = img.read(target, len(want))
    except ValueError:
        return False, f"original points to unmapped {fmt_addr(target)}"
    skip = set()
    for r in sec.relocs:                     # pointers inside the literal (e.g. vtable slots)
        if lo <= r.offset < hi:
            skip.update(range(r.offset - lo, r.offset - lo + 4))
    bad = [i for i in range(len(want)) if i not in skip and want[i] != have[i]]
    if bad:
        return False, f"literal bytes differ at +{bad[0]:#x}"
    note = f"{len(want)} literal bytes identical"
    if skip:
        note += f" ({len(skip)} pointer bytes not checked)"
    return True, note


def _is_static_code(obj: CoffObject, sym) -> bool:
    """A file-local function: it may only resolve within its own unit."""
    return (sym.is_defined and sym.storage_class == SYM_CLASS_STATIC
            and obj.section(sym.section).is_code)


def compare_blob(img: PEImage, obj: CoffObject, blob: FunctionBlob, address: int,
                 resolver: Resolver, index: dict[int, int] | None = None,
                 local: dict[str, int] | None = None) -> Result:
    """local: this unit's own functions (name -> address). File-local
    (static) symbols resolve only through it."""
    data = function_bytes(blob)
    res = Result(blob.name, address, "match", size=len(data))
    try:
        orig = img.read(address, len(data))
    except ValueError as e:
        res.status, res.message = "error", str(e)
        return res

    covered: set[int] = set()
    bad_bytes: set[int] = set()
    unresolved = False
    for r in blob.relocs:
        if r.type not in (REL_DIR32, REL_REL32):
            res.status = "error"
            res.message = f"unsupported relocation {RELOC_NAMES.get(r.type, hex(r.type))} at +{r.offset:#x}"
            return res
        sym = obj.symbols[r.symbol]
        site = address + r.offset
        addend = struct.unpack_from("<i", data, r.offset)[0]
        orig_val = struct.unpack_from("<I", orig, r.offset)[0]
        if r.type == REL_DIR32:
            implied = (orig_val - addend) & 0xFFFFFFFF
        else:
            implied = (orig_val + site + 4 - addend) & 0xFFFFFFFF
        covered.update(range(r.offset, r.offset + 4))

        target = None
        status, note = "unresolved", ""
        in_own_section = sym.section == blob.section.number
        inside = in_own_section and blob.start <= sym.value < blob.start + len(blob.data)
        if inside and not (sym.is_function and sym.value != blob.start):
            target = address + (sym.value - blob.start)          # jump table / label / self
        elif (named := (local or {}).get(sym.name) if _is_static_code(obj, sym)
                         else resolver.lookup(sym.name, local)) is not None:
            target = named
        elif sym.is_defined and not sym.is_function and obj.section(sym.section).is_code and not in_own_section:
            # a code label in another section, e.g. the C++ exception-handler stub
            # VC6 puts in .text$x: compare its bytes at the address the original uses
            ok, note = _literal_matches(img, obj, sym, addend, (implied + addend) & 0xFFFFFFFF)
            status = "literal" if ok else "literal-bad"
            if not ok:
                bad_bytes.update(range(r.offset, r.offset + 4))
        elif sym.is_defined and not obj.section(sym.section).is_code and not obj.section(sym.section).is_bss:
            ok, note = _literal_matches(img, obj, sym, addend, (implied + addend) & 0xFFFFFFFF)
            status = "literal" if ok else "literal-bad"
            if not ok:
                bad_bytes.update(range(r.offset, r.offset + 4))
        else:
            note = f"name it in build/symbols.json; the original points to {fmt_addr(implied)}"
            if not img.is_mapped(implied):
                note = f"the original's value here ({fmt_addr(orig_val)}) points nowhere - likely a code difference"
                bad_bytes.update(range(r.offset, r.offset + 4))
                status = "bad"
            unresolved = unresolved or status == "unresolved"

        expected = None
        if target is not None:
            if r.type == REL_DIR32:
                expected = (target + addend) & 0xFFFFFFFF
            else:
                expected = (target + addend - (site + 4)) & 0xFFFFFFFF
            status = "ok" if expected == orig_val else "bad"
            if status == "bad":
                bad_bytes.update(range(r.offset, r.offset + 4))
                note = f"original points to {fmt_addr(implied)}, expected {fmt_addr(target)}"
        res.relocs.append(RelocCheck(r.offset, RELOC_NAMES[r.type], sym.name, status,
                                     expected, orig_val, implied, note))

    for i in range(len(data)):
        if i not in covered and data[i] != orig[i]:
            bad_bytes.add(i)
    res.diff_bytes = len(bad_bytes)
    res.first_diff = min(bad_bytes) if bad_bytes else None

    if index is not None and address in index:
        res.original_size = index[address]
        if res.original_size != len(data):
            res.status = "mismatch"
            res.message = f"size {len(data)} but the original is {res.original_size} bytes"
            return res
    elif index:
        res.message = "address is not a function start in build/function_index.json"

    if bad_bytes:
        res.status = "mismatch"
        res.message = res.message or f"{len(bad_bytes)} bytes differ, first at +{res.first_diff:#x}"
    elif unresolved:
        res.status = "unresolved"
        res.message = res.message or "bytes match but some references are not named yet"
    return res


def compare_function(img: PEImage, obj: CoffObject, name: str, address: int,
                     resolver: Resolver, index: dict[int, int] | None = None,
                     local: dict[str, int] | None = None) -> Result:
    blob = obj.function(name)
    if blob is None:
        defined = ", ".join(s.name for s in obj.defined_functions()) or "none"
        return Result(name, address, "missing",
                      message=f"symbol not defined in {obj.path}; it defines: {defined}")
    return compare_blob(img, obj, blob, address, resolver, index, local)
