"""Project layout, recipe files and the symbol resolver."""
from __future__ import annotations

import json
import os
import re
from dataclasses import dataclass, field
from functools import lru_cache
from pathlib import Path

from .pe import PEImage

ROOT = Path(__file__).resolve().parents[2]
BUILD = ROOT / "build"
UNITS_JSON = BUILD / "units.json"
SYMBOLS_JSON = BUILD / "symbols.json"
INDEX_JSON = BUILD / "function_index.json"
IMAGE_CHECK_JSON = BUILD / "image_check.json"
OBJ_DIR = BUILD / "obj"

FINGERPRINT_SECTIONS = (".text", "TAKEOUT_", ".rdata", ".data")


def parse_addr(v) -> int:
    return v if isinstance(v, int) else int(str(v), 16)


def fmt_addr(a: int) -> str:
    return f"0x{a:08x}"


def load_json(path: Path):
    with open(path, encoding="utf-8") as f:
        return json.load(f)


def save_json(path: Path, obj, compact_lists: bool = False) -> None:
    text = json.dumps(obj, indent=1 if compact_lists else 2, ensure_ascii=False)
    if compact_lists:
        # keep [addr, size] pairs on one line so the index stays diff-friendly
        text = re.sub(r"\[\s+(\"0x[0-9a-f]+\"),\s+(\d+)\s+\]", r"[\1, \2]", text)
    path.write_text(text + "\n", encoding="utf-8")


# ---------------------------------------------------------------- the recipe
@dataclass
class FunctionEntry:
    address: int
    name: str


@dataclass
class Unit:
    source: str
    flags: list[str]
    module: str = "game"
    functions: list[FunctionEntry] = field(default_factory=list)
    data: dict[str, int] = field(default_factory=dict)   # file-local (static) data: name -> address
    compiler: str = "vc6"                                # a key of msvc.COMPILER_ENV

    @property
    def obj_path(self) -> Path:
        rel = Path(self.source).with_suffix(".obj")
        return OBJ_DIR / rel


def load_units(path: Path = UNITS_JSON) -> list[Unit]:
    data = load_json(path)
    defaults = data.get("defaults", {})
    base_flags = list(defaults.get("flags", []))
    base_compiler = defaults.get("compiler", "vc6")
    units = []
    for u in data.get("units", []):
        flags = list(u["flags"]) if "flags" in u else base_flags + list(u.get("extra_flags", []))
        fns = [FunctionEntry(parse_addr(f["address"]), f["name"]) for f in u.get("functions", [])]
        data = {k: parse_addr(v) for k, v in u.get("data", {}).items()}
        units.append(Unit(u["source"], flags, u.get("module", "game"), fns, data,
                          u.get("compiler", base_compiler)))
    return units


def load_index(path: Path = INDEX_JSON) -> dict[int, int]:
    """address -> size (padding trimmed)."""
    if not path.exists():
        return {}
    data = load_json(path)
    return {parse_addr(a): int(s) for a, s in data["functions"]}


@lru_cache(maxsize=None)
def third_party_regions(path: Path = INDEX_JSON) -> tuple[tuple[int, int], ...]:
    """Half-open [start, end) regions of statically linked third-party code."""
    if not path.exists():
        return ()
    data = load_json(path)
    return tuple((parse_addr(r["start"]), parse_addr(r["end"]))
                 for r in data.get("third_party_regions", []))


def in_third_party_region(address: int, path: Path = INDEX_JSON) -> bool:
    return any(lo <= address < hi for lo, hi in third_party_regions(path))


# ------------------------------------------------------------ image checking
class ImageRejected(Exception):
    pass


def fingerprint(img: PEImage) -> dict:
    return {
        "file_sha256": img.sha256(),
        "file_version": img.version_string("FileVersion"),
        "sections": {n: h for n in FINGERPRINT_SECTIONS if (h := img.section_sha256(n))},
    }


def check_image(img: PEImage) -> str:
    """Return the label of the accepted image this file matches, or raise."""
    if not IMAGE_CHECK_JSON.exists():
        raise ImageRejected(f"{IMAGE_CHECK_JSON} is missing")
    accepted = load_json(IMAGE_CHECK_JSON)["accepted"]
    fp = fingerprint(img)
    for entry in accepted:
        if entry.get("file_sha256") == fp["file_sha256"]:
            return entry["label"]
    for entry in accepted:
        want = entry.get("sections") or {}
        if want and all(fp["sections"].get(n) == h for n, h in want.items()):
            return entry["label"] + " (matched by section hashes)"
    raise ImageRejected(
        f"{img.path} is not a recognised Morrowind.exe 1.6.1820 "
        f"(file sha256 {fp['file_sha256']}, FileVersion {fp['file_version']}).\n"
        "Run tools/check_image.py --print on it to see its fingerprint.")


def resolve_image_path(arg: str | None) -> str:
    path = arg or os.environ.get("MW_IMAGE")
    if not path:
        raise SystemExit("error: pass --image /path/to/Morrowind.exe or set MW_IMAGE")
    return path


def open_checked_image(arg: str | None) -> tuple[PEImage, str]:
    img = PEImage(resolve_image_path(arg))
    try:
        label = check_image(img)
    except ImageRejected as e:
        raise SystemExit(f"error: {e}")
    return img, label


# ------------------------------------------------------------ symbol resolver
_STDCALL_SUFFIX = re.compile(r"@\d+$")
# Placeholder names carry their own address: FUN_0070c510, DAT_007c5f0c (C or C++ decorated).
# Absolute symbols the C runtime defines (no address in the image).
ABSOLUTE_SYMBOLS = {"__except_list": 0}   # fs:[0], head of the SEH chain
_PLACEHOLDER = re.compile(r"^(?:\?|_)?(?:FUN|DAT)_([0-9a-fA-F]{8})(?:@|$)")


class Resolver:
    """Maps object-file symbol names to addresses in the original image."""

    def __init__(self, units: list[Unit], symbols: dict[str, int], imports: dict[int, tuple[str, str]]):
        # File-local (static) C functions may share a name across units
        # (libjpeg has many "start_pass"), so a function name listed in more
        # than one unit is ambiguous program-wide: it resolves only through
        # its own unit (see unit_local()).
        seen: dict[str, set[int]] = {}
        for u in units:
            for f in u.functions:
                seen.setdefault(f.name, set()).add(f.address)
        self.addr: dict[str, int] = {n: next(iter(a)) for n, a in seen.items() if len(a) == 1}
        self.ambiguous = {n for n, a in seen.items() if len(a) > 1}
        self.addr.update(symbols)
        self.import_slot: dict[str, int] = {}
        for slot, (_dll, name) in imports.items():
            self.import_slot.setdefault(name, slot)

    @classmethod
    def from_project(cls, img: PEImage, units: list[Unit] | None = None) -> "Resolver":
        units = load_units() if units is None else units
        syms = {}
        if SYMBOLS_JSON.exists():
            syms = {k: parse_addr(v) for k, v in load_json(SYMBOLS_JSON).get("symbols", {}).items()}
        return cls(units, syms, img.imports())

    @staticmethod
    def unit_local(unit: Unit) -> dict[str, int]:
        """Names private to one source file: its functions and its static data."""
        return {**unit.data, **{f.name: f.address for f in unit.functions}}

    def lookup(self, name: str, local: dict[str, int] | None = None) -> int | None:
        if local and name in local:
            return local[name]
        if name in self.addr:
            return self.addr[name]
        if name in ABSOLUTE_SYMBOLS:
            return ABSOLUTE_SYMBOLS[name]
        if m := _PLACEHOLDER.match(name):
            return int(m.group(1), 16)
        if name.startswith("__imp_"):
            rest = name[len("__imp_"):]
            if rest in self.import_slot:                 # C++ decorated import
                return self.import_slot[rest]
            plain = _STDCALL_SUFFIX.sub("", rest[1:] if rest.startswith("_") else rest)
            return self.import_slot.get(plain)
        return None
