"""Minimal COFF (.obj) reader for x86 objects produced by Visual C++ 6.

Reads sections, relocations and the symbol table, and extracts the bytes and
relocations of individual functions.
"""
from __future__ import annotations

import struct
from dataclasses import dataclass, field

# relocation types (IMAGE_REL_I386_*)
REL_ABSOLUTE = 0x00
REL_DIR32 = 0x06
REL_DIR32NB = 0x07
REL_SECTION = 0x0A
REL_SECREL = 0x0B
REL_REL32 = 0x14
RELOC_NAMES = {REL_DIR32: "DIR32", REL_REL32: "REL32", REL_DIR32NB: "DIR32NB",
               REL_SECTION: "SECTION", REL_SECREL: "SECREL"}

SCN_CNT_CODE = 0x20
SCN_CNT_UNINIT = 0x80
SCN_LNK_COMDAT = 0x1000
SCN_LNK_NRELOC_OVFL = 0x01000000

SYM_CLASS_EXTERNAL = 2
SYM_CLASS_STATIC = 3
SYM_CLASS_LABEL = 6
SYM_TYPE_FUNCTION = 0x20


@dataclass
class Reloc:
    offset: int      # offset within the section
    symbol: int      # symbol table index
    type: int


@dataclass
class CoffSection:
    number: int      # 1-based section number
    name: str
    characteristics: int
    data: bytes
    relocs: list[Reloc] = field(default_factory=list)

    @property
    def is_code(self) -> bool:
        return bool(self.characteristics & SCN_CNT_CODE)

    @property
    def is_bss(self) -> bool:
        return bool(self.characteristics & SCN_CNT_UNINIT)


@dataclass
class CoffSymbol:
    index: int
    name: str
    value: int
    section: int     # 1-based; 0 = undefined/external, negative = absolute/debug
    type: int
    storage_class: int

    @property
    def is_function(self) -> bool:
        return self.section > 0 and (self.type & 0xF0) == SYM_TYPE_FUNCTION

    @property
    def is_defined(self) -> bool:
        return self.section > 0


@dataclass
class FunctionBlob:
    name: str
    section: CoffSection
    start: int                   # offset in section
    data: bytes
    relocs: list[Reloc]          # offsets relative to the function start


class CoffObject:
    def __init__(self, path: str):
        self.path = path
        with open(path, "rb") as f:
            d = f.read()
        machine, nsec, _ts, symptr, nsyms, szopt, _ch = struct.unpack_from("<HHIIIHH", d, 0)
        if machine != 0x14C:
            raise ValueError(f"{path}: not an i386 COFF object (machine {machine:#x})")
        strtab_off = symptr + 18 * nsyms
        strtab = d[strtab_off:]

        def long_name(off: int) -> str:
            end = strtab.index(b"\0", off)
            return strtab[off:end].decode("latin1")

        self.sections: list[CoffSection] = []
        sh = 20 + szopt
        for k in range(nsec):
            raw_name, _vs, _va, rsz, rptr, relptr, _lnptr, nrel, _nln, ch = \
                struct.unpack_from("<8sIIIIIIHHI", d, sh + 40 * k)
            name = raw_name.rstrip(b"\0").decode("latin1")
            if name.startswith("/"):
                name = long_name(int(name[1:]))
            data = b"" if ch & SCN_CNT_UNINIT else d[rptr:rptr + rsz]
            if ch & SCN_CNT_UNINIT:
                data = b"\0" * rsz
            relocs = []
            first = 0
            if ch & SCN_LNK_NRELOC_OVFL and nrel == 0xFFFF:
                nrel = struct.unpack_from("<I", d, relptr)[0]
                first = 1
            for r in range(first, nrel):
                off, sym, typ = struct.unpack_from("<IIH", d, relptr + 10 * r)
                relocs.append(Reloc(off, sym, typ))
            self.sections.append(CoffSection(k + 1, name, ch, data, relocs))

        self.symbols: dict[int, CoffSymbol] = {}
        i = 0
        while i < nsyms:
            o = symptr + 18 * i
            raw = d[o:o + 8]
            if raw[:4] == b"\0\0\0\0":
                name = long_name(struct.unpack_from("<I", raw, 4)[0])
            else:
                name = raw.rstrip(b"\0").decode("latin1")
            value, secnum, typ, sclass, naux = struct.unpack_from("<IhHBB", d, o + 8)
            self.symbols[i] = CoffSymbol(i, name, value, secnum, typ, sclass)
            i += 1 + naux

    # ------------------------------------------------------------------ query
    def section(self, number: int) -> CoffSection:
        return self.sections[number - 1]

    def defined_functions(self) -> list[CoffSymbol]:
        return [s for s in self.symbols.values()
                if s.is_function and s.storage_class in (SYM_CLASS_EXTERNAL, SYM_CLASS_STATIC)]

    def find_symbol(self, name: str) -> CoffSymbol | None:
        best = None
        for s in self.symbols.values():
            if s.name == name and (best is None or (s.is_defined and not best.is_defined)):
                best = s
        return best

    def symbol_extent(self, sym: CoffSymbol) -> tuple[int, int]:
        """[start, end) of a defined symbol within its section.

        A function runs until the next function or external symbol, so local
        labels and jump tables stay part of it. A data symbol (string
        literal, constant) runs until the next named symbol of any kind."""
        sec = self.section(sym.section)

        def is_boundary(s: CoffSymbol) -> bool:
            if s.section != sym.section or s.value <= sym.value or s.name == sec.name:
                return False
            if sym.is_function or sec.is_code:
                return s.is_function or s.storage_class == SYM_CLASS_EXTERNAL
            return s.storage_class in (SYM_CLASS_EXTERNAL, SYM_CLASS_STATIC, SYM_CLASS_LABEL)

        nxt = [s.value for s in self.symbols.values() if is_boundary(s)]
        return sym.value, min(nxt) if nxt else len(sec.data)

    def function(self, name: str) -> FunctionBlob | None:
        sym = self.find_symbol(name)
        if sym is None or not sym.is_defined:
            return None
        sec = self.section(sym.section)
        start, end = self.symbol_extent(sym)
        relocs = [Reloc(r.offset - start, r.symbol, r.type)
                  for r in sec.relocs if start <= r.offset < end]
        return FunctionBlob(name, sec, start, sec.data[start:end], relocs)
