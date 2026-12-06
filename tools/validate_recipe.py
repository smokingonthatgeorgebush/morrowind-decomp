#!/usr/bin/env python3
"""Checks that need neither the game nor the compiler (used by CI):

  * build/units.json and build/symbols.json are well formed,
  * every unit's source file exists,
  * no address or name is claimed twice,
  * listed functions are starts in build/function_index.json (warning only),
  * naked asm appears only in build/asm_thunks.json sources or the two
    legacy generated files grandfathered by this check,
  * no game files or binaries are committed.
"""
from __future__ import annotations

import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwtools.msvc import COMPILER_ENV  # noqa: E402
from mwtools.project import ROOT, SYMBOLS_JSON, UNITS_JSON, load_index, load_json, parse_addr  # noqa: E402

FORBIDDEN_EXT = {".exe", ".dll", ".bsa", ".esm", ".esp", ".nif", ".kf", ".dds", ".tga", ".bik",
                 ".mp3", ".wav", ".obj", ".lib", ".pdb", ".idb", ".i64", ".gpr", ".rep", ".iso"}
SOURCE_EXT = {".cpp", ".c", ".cc", ".h", ".hpp"}
# Generated files that predate the thunk manifest. No new file may be added
# here: new naked asm belongs in a build/asm_thunks.json family (src/asm/).
LEGACY_GENERATED_NAKED = {
    "src/game/delay_stubs.cpp", "src/game/small_templates.cpp",
    "src/d3dx/delay_stubs.cpp", "src/d3dx/small_templates.cpp",
}


def approved_naked_sources() -> set[str]:
    allowed = set(LEGACY_GENERATED_NAKED)
    try:
        manifest = load_json(ROOT / "build" / "asm_thunks.json")
    except (OSError, ValueError):
        return allowed
    for group in manifest.get("groups", []):
        if group.get("source"):
            allowed.add(group["source"])
    return allowed


def tracked_files() -> list[Path]:
    try:
        out = subprocess.run(["git", "ls-files", "-co", "--exclude-standard"], cwd=ROOT,
                             capture_output=True, text=True, check=True).stdout
        return [ROOT / line for line in out.splitlines() if line]
    except (OSError, subprocess.CalledProcessError):
        return [p for p in ROOT.rglob("*") if p.is_file() and ".git" not in p.parts]


def main() -> None:
    errors: list[str] = []
    warnings: list[str] = []
    index = load_index()

    units = load_json(UNITS_JSON)
    defaults = units.get("defaults", {})
    if not isinstance(defaults.get("flags", []), list):
        errors.append("units.json: defaults.flags must be a list")
    default_compiler = defaults.get("compiler", "vc6")
    if default_compiler not in COMPILER_ENV:
        errors.append(f"units.json: defaults.compiler {default_compiler!r} is unknown")
    seen_addr: dict[int, str] = {}
    seen_name: dict[str, str] = {}
    for u in units.get("units", []):
        src = u.get("source", "")
        if not src.startswith("src/"):
            errors.append(f"{src}: sources must live under src/")
        if not (ROOT / src).is_file():
            errors.append(f"{src}: file does not exist")
        for key in ("flags", "extra_flags"):
            if key in u and not all(isinstance(f, str) for f in u[key]):
                errors.append(f"{src}: {key} must be a list of strings")
        if u.get("compiler", default_compiler) not in COMPILER_ENV:
            errors.append(f"{src}: compiler {u.get('compiler')!r} is unknown")
        for k, v in u.get("data", {}).items():
            try:
                parse_addr(v)
            except ValueError:
                errors.append(f"{src}: data {k} has a bad address {v!r}")
        for f in u.get("functions", []):
            try:
                a = parse_addr(f["address"])
            except (KeyError, ValueError):
                errors.append(f"{src}: bad function entry {f}")
                continue
            name = f.get("name", "")
            if not name:
                errors.append(f"{src}: function at {a:#x} has no name")
            if a in seen_addr:
                errors.append(f"{a:#010x} is claimed by both {seen_addr[a]} and {src}")
            if name in seen_name and seen_name[name] == src:
                errors.append(f"{src}: {name} is listed twice")
            elif name in seen_name and not name.startswith("_$E"):
                # allowed for file-local (static) functions; they resolve within their unit only.
                # _$E... are compiler-generated static initialisers: always file-local, never reported.
                warnings.append(f"{name} is listed in both {seen_name[name]} and {src} (fine if both are static)")
            seen_addr[a], seen_name[name] = src, src
            if index and a not in index:
                warnings.append(f"{src}: {a:#010x} is not a start in function_index.json")

    # Approved vendor assembly/MMX sources: every listed function must still
    # be registered from that exact source.
    asm_sources_path = ROOT / "build" / "asm_sources.json"
    if asm_sources_path.is_file():
        try:
            manifest = load_json(asm_sources_path)
        except (OSError, ValueError) as e:
            errors.append(f"build/asm_sources.json: {e}")
        else:
            owners = {}
            for u in units.get("units", []):
                for f in u.get("functions", []):
                    owners[(parse_addr(f["address"]), f.get("name", ""))] = u.get("source", "")
            for family in manifest.get("families", []):
                for v in family.get("sources", []):
                    path = v.get("path", "")
                    if not (ROOT / path).is_file():
                        errors.append(f"build/asm_sources.json: {path} does not exist")
                    for f in v.get("functions", []):
                        key = (parse_addr(f.get("address", "0")), f.get("name", ""))
                        if owners.get(key) != path:
                            errors.append(f"build/asm_sources.json: {f.get('name')} at "
                                          f"{f.get('address')} is not registered from {path}")

    syms = load_json(SYMBOLS_JSON).get("symbols", {})
    for k, v in syms.items():
        try:
            parse_addr(v)
        except ValueError:
            errors.append(f"symbols.json: {k} has a bad address {v!r}")
        if k in seen_name:
            errors.append(f"symbols.json: {k} is also a function in units.json")

    approved_naked = approved_naked_sources()
    for p in tracked_files():
        rel = p.relative_to(ROOT)
        rel_posix = rel.as_posix()
        if p.suffix.lower() in FORBIDDEN_EXT:
            errors.append(f"{rel}: game files and binaries must not be committed")
        elif p.is_file() and p.stat().st_size >= 2 and p.read_bytes()[:2] == b"MZ":
            errors.append(f"{rel}: looks like a Windows executable")
        elif (p.suffix.lower() in SOURCE_EXT and p.is_file()
              and rel_posix not in approved_naked):
            try:
                text = p.read_text(encoding="utf-8", errors="ignore")
            except OSError:
                continue
            if "__declspec(naked)" in text:
                errors.append(
                    f"{rel}: unapproved naked asm; move it into a family listed in "
                    f"build/asm_thunks.json (src/asm/)")

    for w in warnings:
        print(f"warning: {w}")
    for e in errors:
        print(f"error: {e}")
    n = sum(len(u.get("functions", [])) for u in units.get("units", []))
    print(f"{len(units.get('units', []))} units, {n} functions, {len(syms)} symbols: "
          + ("OK" if not errors else f"{len(errors)} errors"))
    sys.exit(1 if errors else 0)


if __name__ == "__main__":
    main()
