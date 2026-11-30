"""Minimal read-only PE32 reader (standard library only).

Only reads the file. Nothing here modifies, unpacks or runs the image.
"""
from __future__ import annotations

import hashlib
import struct
from dataclasses import dataclass

IMAGE_SCN_CNT_CODE = 0x00000020
IMAGE_SCN_CNT_UNINITIALIZED_DATA = 0x00000080


@dataclass
class Section:
    name: str
    va: int          # absolute virtual address (image base already added)
    vsize: int
    raw_ptr: int
    raw_size: int
    characteristics: int

    @property
    def is_code(self) -> bool:
        return bool(self.characteristics & IMAGE_SCN_CNT_CODE)

    @property
    def end(self) -> int:
        return self.va + max(self.vsize, self.raw_size)

    def contains(self, va: int) -> bool:
        return self.va <= va < self.end


class PEImage:
    def __init__(self, path: str):
        self.path = path
        with open(path, "rb") as f:
            self.data = f.read()
        d = self.data
        if d[:2] != b"MZ":
            raise ValueError(f"{path}: not an MZ executable")
        e_lfanew = struct.unpack_from("<I", d, 0x3C)[0]
        if d[e_lfanew:e_lfanew + 4] != b"PE\0\0":
            raise ValueError(f"{path}: missing PE signature")
        (self.machine, nsec, self.timestamp, _, _, szopt,
         self.characteristics) = struct.unpack_from("<HHIIIHH", d, e_lfanew + 4)
        if self.machine != 0x14C:
            raise ValueError(f"{path}: not an x86 (i386) image")
        opt = e_lfanew + 24
        magic, self.linker_major, self.linker_minor = struct.unpack_from("<HBB", d, opt)
        if magic != 0x10B:
            raise ValueError(f"{path}: not PE32")
        self.entry_rva = struct.unpack_from("<I", d, opt + 16)[0]
        self.image_base = struct.unpack_from("<I", d, opt + 28)[0]
        ndirs = struct.unpack_from("<I", d, opt + 92)[0]
        self.dirs = [struct.unpack_from("<II", d, opt + 96 + 8 * k) for k in range(ndirs)]
        self.sections: list[Section] = []
        sh = opt + szopt
        for k in range(nsec):
            name, vsz, va, rsz, rptr = struct.unpack_from("<8sIIII", d, sh + 40 * k)
            ch = struct.unpack_from("<I", d, sh + 40 * k + 36)[0]
            self.sections.append(Section(name.rstrip(b"\0").decode("latin1"),
                                         self.image_base + va, vsz, rptr, rsz, ch))
        self._imports = None

    # ------------------------------------------------------------------ access
    @property
    def entry_va(self) -> int:
        return self.image_base + self.entry_rva

    def section(self, name: str) -> Section | None:
        return next((s for s in self.sections if s.name == name), None)

    def section_for_va(self, va: int) -> Section | None:
        return next((s for s in self.sections if s.contains(va)), None)

    def code_sections(self) -> list[Section]:
        return [s for s in self.sections if s.is_code]

    def is_mapped(self, va: int) -> bool:
        return self.section_for_va(va) is not None

    def read(self, va: int, n: int) -> bytes:
        """Read n bytes at a virtual address. Bytes past a section's raw data
        (uninitialised .bss tail) read as zero. Raises if unmapped."""
        s = self.section_for_va(va)
        if s is None or va + n > s.end:
            raise ValueError(f"read of {n} bytes at {va:#x} is outside any section")
        off = va - s.va
        raw = self.data[s.raw_ptr + off: s.raw_ptr + min(off + n, s.raw_size)] if off < s.raw_size else b""
        return raw + b"\0" * (n - len(raw))

    def u32(self, va: int) -> int:
        return struct.unpack("<I", self.read(va, 4))[0]

    def section_bytes(self, s: Section) -> bytes:
        return self.data[s.raw_ptr: s.raw_ptr + s.raw_size]

    # ------------------------------------------------------------- fingerprint
    def sha256(self) -> str:
        return hashlib.sha256(self.data).hexdigest()

    def section_sha256(self, name: str) -> str | None:
        s = self.section(name)
        if s is None:
            return None
        # Hash only the bytes that belong to the section (vsize), not file padding.
        return hashlib.sha256(self.read(s.va, s.vsize)).hexdigest()

    # ----------------------------------------------------------------- imports
    def _rva_off(self, rva: int) -> int | None:
        s = self.section_for_va(self.image_base + rva)
        if s is None:
            return None
        return s.raw_ptr + (self.image_base + rva - s.va)

    def _cstr(self, off: int) -> str:
        end = self.data.index(b"\0", off)
        return self.data[off:end].decode("latin1")

    def imports(self) -> dict[int, tuple[str, str]]:
        """Map IAT slot VA -> (dll, name). Ordinal imports are named '#N'."""
        if self._imports is not None:
            return self._imports
        out: dict[int, tuple[str, str]] = {}
        if len(self.dirs) > 1 and self.dirs[1][0]:
            o = self._rva_off(self.dirs[1][0])
            while o is not None:
                ilt, _, _, name_rva, iat = struct.unpack_from("<IIIII", self.data, o)
                if name_rva == 0:
                    break
                dll = self._cstr(self._rva_off(name_rva))
                t = self._rva_off(ilt or iat)
                slot = self.image_base + iat
                while True:
                    v = struct.unpack_from("<I", self.data, t)[0]
                    if v == 0:
                        break
                    if v & 0x80000000:
                        name = f"#{v & 0xFFFF}"
                    else:
                        name = self._cstr(self._rva_off(v) + 2)
                    out[slot] = (dll, name)
                    t += 4
                    slot += 4
                o += 20
        self._imports = out
        return out

    # ----------------------------------------------------------------- version
    def version_string(self, key: str = "FileVersion") -> str | None:
        k = key.encode("utf-16le") + b"\0\0"
        rsrc = self.section(".rsrc")
        hay = self.section_bytes(rsrc) if rsrc else self.data
        i = hay.find(k)
        if i < 0:
            return None
        j = i + len(k)
        while hay[j:j + 2] == b"\0\0":
            j += 2
        e = j
        while hay[e:e + 2] != b"\0\0":
            e += 2
        return hay[j:e].decode("utf-16le", "replace")
