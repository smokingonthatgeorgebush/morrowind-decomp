#!/usr/bin/env python3
"""Build build/function_index.json: the start address and size of every
function in Morrowind.exe's code sections.

This is a heuristic first pass with no disassembler. It relies on how Visual
C++ 6 lays out release code:

  * functions start on 16-byte boundaries,
  * the gap after a function is filled with 0x90 (nop),
  * so a 16-aligned address preceded by nop padding, with a terminating
    instruction (ret / ret n / jmp) or a jump table before the padding,
    is almost always a function start.

Starts are also accepted, even without padding, when they are the target of
direct calls (E8 rel32) or of pointers stored in .rdata/.data (vtables,
callback tables) and sit on a 16-byte boundary.

The index can later be replaced with one exported from Ghidra/IDA using
--from-list (one hex address per line).

The index holds addresses and sizes only, never code bytes.
"""
from __future__ import annotations

import argparse
import struct
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwtools.pe import PEImage  # noqa: E402
from mwtools.project import INDEX_JSON, fmt_addr, open_checked_image, save_json  # noqa: E402

PAD = (0x90, 0xCC)
# push ebp/ebx/esi/edi/ecx, sub esp, mov reg,[esp+x], jmp [mem], mov eax,imm, push imm
PROLOGUE_FIRST_BYTES = (0x55, 0x53, 0x56, 0x57, 0x51, 0x83, 0x81, 0x8B, 0xFF, 0xB8, 0x6A, 0x68, 0x64, 0xA1)


def ends_with_terminator(buf: bytes, end: int, code_lo: int, code_hi: int, base: int = 0) -> bool:
    """Does the code that ends at buf[end] (exclusive) end in a ret/jmp or a
    jump table (array of pointers into code)?"""
    if end >= 1 and buf[end - 1] == 0xC3:                     # ret
        return True
    if end >= 3 and buf[end - 3] == 0xC2:                     # ret n
        return True
    if end >= 5 and buf[end - 5] == 0xE9:                     # jmp rel32
        return True
    if end >= 2 and buf[end - 2] == 0xEB:                     # jmp rel8
        return True
    if end >= 6 and buf[end - 6] == 0xFF and buf[end - 5] in (0x25, 0x24):  # jmp [mem]
        return True
    if end >= 7 and buf[end - 7] == 0xFF and buf[end - 6] == 0x24:          # jmp [reg*4+tbl]
        return True
    if end >= 2 and buf[end - 2] == 0xFF and (buf[end - 1] & 0xF8) == 0xE0:  # jmp reg
        return True
    if end >= 8 and end % 4 == 0:                             # jump/indirect table
        a, b = struct.unpack_from("<II", buf, end - 8)
        if code_lo <= a < code_hi and code_lo <= b < code_hi:
            return True
    return False


def scan(img: PEImage) -> tuple[list[tuple[int, int]], dict]:
    code = img.code_sections()
    if not code:
        raise SystemExit("no code sections")
    lo = min(s.va for s in code)
    hi = max(s.va + s.vsize for s in code)

    def in_code(va: int) -> bool:
        return any(s.va <= va < s.va + s.vsize for s in code)

    # references: direct call targets and pointers stored in data sections
    call_refs: Counter[int] = Counter()
    for s in code:
        buf = img.read(s.va, s.vsize)
        i = buf.find(b"\xE8")
        while i != -1 and i + 5 <= len(buf):
            tgt = (s.va + i + 5 + struct.unpack_from("<i", buf, i + 1)[0]) & 0xFFFFFFFF
            if in_code(tgt):
                call_refs[tgt] += 1
            i = buf.find(b"\xE8", i + 1)
    ptr_refs: Counter[int] = Counter()
    for s in img.sections:
        if s.is_code or s.name in (".rsrc", ".bind", ".reloc"):
            continue
        buf = img.read(s.va, min(s.vsize, s.raw_size))
        for (v,) in struct.iter_unpack("<I", buf[: len(buf) & ~3]):
            if in_code(v):
                ptr_refs[v] += 1

    starts: set[int] = set()
    why = Counter()
    for s in code:
        buf = img.read(s.va, s.vsize)
        starts.add(s.va)
        first = (s.va + 15) & ~15
        for va in range(first, s.va + s.vsize, 16):
            off = va - s.va
            if off == 0 or buf[off] in PAD:
                continue
            referenced = call_refs[va] > 0 or ptr_refs[va] > 0
            if buf[off - 1] in PAD:
                j = off - 1
                while j > 0 and buf[j - 1] in PAD and off - j < 16:
                    j -= 1
                if ends_with_terminator(buf, j, lo, hi, s.va) or referenced:
                    starts.add(va)
                    why["padded"] += 1
            elif referenced and ends_with_terminator(buf, off, lo, hi, s.va):
                starts.add(va)
                why["referenced, unpadded"] += 1

    # Second pass: some code (CRT stubs, C libraries built with other flags)
    # is packed without 16-byte alignment. Accept unaligned call/pointer
    # targets that directly follow a terminator or padding.
    for va in set(call_refs) | set(ptr_refs):
        if va in starts or va % 16 == 0:
            continue
        s = img.section_for_va(va)
        off = va - s.va
        buf = img.read(s.va, s.vsize) if off < 16 else img.read(va - 16, 16 + 8)
        pos = off if off < 16 else 16
        if buf[pos] in PAD:
            continue
        strong = call_refs[va] >= 2 or ptr_refs[va] > 0 or buf[pos] in PROLOGUE_FIRST_BYTES
        if strong and (buf[pos - 1] in PAD or ends_with_terminator(buf, pos, lo, hi, s.va)):
            starts.add(va)
            why["referenced, unaligned"] += 1

    funcs: list[tuple[int, int]] = []
    ordered = sorted(starts)
    for k, va in enumerate(ordered):
        s = img.section_for_va(va)
        sec_end = s.va + s.vsize
        nxt = ordered[k + 1] if k + 1 < len(ordered) and ordered[k + 1] < sec_end else sec_end
        body = img.read(va, nxt - va)
        n = len(body)
        while n > 0 and body[n - 1] in PAD:
            n -= 1
        if nxt == sec_end:                      # trailing zero fill at section end
            while n > 0 and body[n - 1] == 0:
                n -= 1
        if n:
            funcs.append((va, n))
    stats = {
        "functions": len(funcs),
        "bytes": sum(n for _, n in funcs),
        "confirmed_by_call_or_pointer": sum(1 for va, _ in funcs if call_refs[va] or ptr_refs[va]),
        "by_rule": dict(why),
        "by_section": dict(Counter(img.section_for_va(va).name for va, _ in funcs)),
    }
    return funcs, stats


def from_list(img: PEImage, path: str) -> list[tuple[int, int]]:
    addrs = sorted({int(line.split()[0], 16) for line in open(path) if line.strip() and not line.startswith("#")})
    out = []
    for k, va in enumerate(addrs):
        s = img.section_for_va(va)
        end = s.va + s.vsize
        nxt = addrs[k + 1] if k + 1 < len(addrs) and addrs[k + 1] < end else end
        body = img.read(va, nxt - va)
        n = len(body)
        while n and body[n - 1] in PAD:
            n -= 1
        out.append((va, n))
    return out


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--image", help="path to your Morrowind.exe (or set MW_IMAGE)")
    ap.add_argument("--from-list", help="text file of function start addresses (e.g. a Ghidra export)")
    ap.add_argument("--dry-run", action="store_true", help="print statistics without writing the index")
    args = ap.parse_args()
    img, label = open_checked_image(args.image)
    if args.from_list:
        funcs, stats = from_list(img, args.from_list), {"source": args.from_list}
        method = f"imported from {Path(args.from_list).name}"
    else:
        funcs, stats = scan(img)
        method = "heuristic: 16-byte aligned starts after nop padding, plus call/pointer targets"
    print(f"image: {label}")
    for k, v in stats.items():
        print(f"  {k}: {v}")
    if args.dry_run:
        return
    save_json(INDEX_JSON, {
        "target": "Morrowind.exe 1.6.1820",
        "method": method,
        "note": "addresses and sizes only; size excludes trailing nop padding",
        "sections": {s.name: [fmt_addr(s.va), fmt_addr(s.va + s.vsize)] for s in img.code_sections()},
        "functions": [[fmt_addr(va), n] for va, n in funcs],
    }, compact_lists=True)
    print(f"wrote {INDEX_JSON.relative_to(INDEX_JSON.parents[1])} ({len(funcs)} functions)")


if __name__ == "__main__":
    main()
