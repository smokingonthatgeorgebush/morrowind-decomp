#!/usr/bin/env python3
"""Set up Visual C++ 6.0 for this project from YOUR OWN install media.

The compiler is proprietary and is not distributed by this project. Point
this tool at a Visual Studio 6.0 / Visual C++ 6.0 disc image, a mounted or
copied disc, or an existing installation:

  python3 tools/get_vc6.py /path/to/VS6_disc1.iso   ~/vc6
  python3 tools/get_vc6.py /run/media/$USER/VS6ENT1  ~/vc6
  python3 tools/get_vc6.py "/path/to/Microsoft Visual Studio" ~/vc6

Optionally apply a service pack you have (its compiler files are overlaid):

  python3 tools/get_vc6.py --service-pack /path/to/vs6sp5.exe ~/vc6

It copies only what the build needs (VC98/Bin, Include, Lib, plus
MSPDB60.DLL next to CL.EXE), then runs the compiler once under Wine to
report its version and compile a test file. Afterwards:

  export MW_MSVC_ROOT=~/vc6/VC98
"""
from __future__ import annotations

import argparse
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

ARCHIVE_EXT = {".iso", ".img", ".bin", ".zip", ".7z", ".cab", ".exe", ".nrg", ".mdf"}
SP_FILES = {"cl.exe", "c1.dll", "c1xx.dll", "c2.dll", "link.exe", "lib.exe", "mspdb60.dll", "msobj10.dll"}


def run_7z(archive: Path, out: Path) -> None:
    exe = shutil.which("7z") or shutil.which("7za") or shutil.which("7zz")
    if not exe:
        raise SystemExit("error: 7-Zip (7z) is needed to read disc images and service packs")
    out.mkdir(parents=True, exist_ok=True)
    r = subprocess.run([exe, "x", "-y", f"-o{out}", str(archive)], capture_output=True, text=True)
    if r.returncode not in (0, 1):            # 1 = warnings
        raise SystemExit(f"error: 7z could not extract {archive}:\n{r.stdout[-800:]}{r.stderr[-800:]}")


def cab_links(cab: Path) -> tuple[bool, list[str]]:
    """(is a continuation volume, names of the volumes it refers to) from a CAB header."""
    d = cab.read_bytes()[:512]
    if d[:4] != b"MSCF":
        return False, []
    flags, _set_id, _index = struct.unpack_from("<HHH", d, 30)
    pos = 36
    if flags & 4:                                  # cfhdrRESERVE_PRESENT
        cb_header = struct.unpack_from("<H", d, pos)[0]
        pos += 4 + cb_header
    names = []

    def cstr():
        nonlocal pos
        end = d.index(0, pos)
        s = d[pos:end].decode("latin1")
        pos = end + 1
        return s

    if flags & 1:                                  # cfhdrPREV_CABINET
        names.append(cstr())
        cstr()
    if flags & 2:                                  # cfhdrNEXT_CABINET
        names.append(cstr())
        cstr()
    return bool(flags & 1), names


def extract_nested(root: Path, depth: int = 2) -> None:
    """Expand .cab files under root. Spanned sets (a service pack's
    VS6sp6B1/B2/B3.cab) are opened from their first volume only, with links
    added so the next volume's name resolves despite case differences."""
    for _ in range(depth):
        cabs = [p for p in root.rglob("*") if p.suffix.lower() == ".cab" and p.is_file() and not p.is_symlink()]
        if not cabs:
            return
        firsts = []
        for cab in cabs:
            continuation, names = cab_links(cab)
            for n in names:
                target = cab.parent / n
                if not target.exists():
                    real = ci_child(cab.parent, n)
                    if real is not None:
                        target.symlink_to(real.name)
            if not continuation:
                firsts.append(cab)
        for cab in firsts:
            run_7z(cab, cab.with_suffix(".cab.d"))
        for cab in cabs:
            cab.unlink()
        for link in [p for p in root.rglob("*") if p.is_symlink() and p.suffix.lower() == ".cab"]:
            link.unlink()


def ci_child(d: Path, name: str) -> Path | None:
    if not d.is_dir():
        return None
    return next((p for p in d.iterdir() if p.name.lower() == name.lower()), None)


def find_vc98(root: Path) -> Path | None:
    for cl in root.rglob("*"):
        if cl.name.lower() == "cl.exe" and cl.parent.name.lower() == "bin" and cl.parent.parent.name.lower() == "vc98":
            return cl.parent.parent
    return None


def find_file(root: Path, name: str) -> Path | None:
    return next((p for p in root.rglob("*") if p.name.lower() == name.lower() and p.is_file()), None)


INF_RENAME = re.compile(r"vc98\\((?:[^,<>\\]+\\)*)([^,<>\\]+)<([^>]+)>", re.IGNORECASE)


def restore_long_names(media: Path, vc98: Path) -> int:
    """VC6 discs store headers under 8.3 names (STREAMBF for <streambuf>);
    the setup INF maps them back ("vc98\\include\\streambf<streambuf>")."""
    renamed = 0
    for inf in media.rglob("*"):
        if inf.suffix.lower() != ".inf" or not inf.is_file():
            continue
        for m in INF_RENAME.finditer(inf.read_text(errors="replace")):
            folder = vc98
            for part in filter(None, m.group(1).split("\\")):
                folder = ci_child(folder, part) or folder / part.upper()
            short = ci_child(folder, m.group(2))
            if short is not None and short.name != m.group(3) and not (folder / m.group(3)).exists():
                short.rename(folder / m.group(3))
                renamed += 1
    return renamed


def wine_env() -> dict:
    env = dict(os.environ, WINEDEBUG="-all")
    if os.environ.get("MW_WINEPREFIX"):
        env["WINEPREFIX"] = os.environ["MW_WINEPREFIX"]
    return env


def verify(vc98: Path) -> None:
    cl = ci_child(ci_child(vc98, "Bin"), "CL.EXE")
    cmd = [str(cl)] if os.name == "nt" else [os.environ.get("MW_WINE", "wine"), str(cl)]
    r = subprocess.run(cmd, capture_output=True, text=True, errors="replace", env=wine_env())
    banner = (r.stdout + r.stderr)
    m = re.search(r"Version\s+([\d.]+)", banner)
    if not m:
        raise SystemExit(f"error: CL.EXE did not run correctly:\n{banner[-800:]}")
    print(f"compiler: {m.group(1)}")
    os.environ["MW_MSVC_ROOT"] = str(vc98)
    from mwtools.coff import CoffObject
    from mwtools.msvc import Toolchain, compile_unit
    with tempfile.TemporaryDirectory() as t:
        src = Path(t) / "probe.cpp"
        src.write_text("struct Probe { virtual ~Probe(); float v; float Get() const; };\n"
                       "float Probe::Get() const { return v < 0.0f ? 0.0f : v; }\n")
        ok, out = compile_unit(Toolchain.locate(), src, Path(t) / "probe.obj", ["/O2", "/GX", "/MD"])
        if not ok:
            raise SystemExit(f"error: test compile failed:\n{out}")
        fns = [s.name for s in CoffObject(str(Path(t) / "probe.obj")).defined_functions()]
        print(f"test compile OK, object defines: {', '.join(fns)}")


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("source", nargs="?", help="disc image, disc folder, or existing Visual Studio folder")
    ap.add_argument("dest", help="where to put the compiler (e.g. ~/vc6)")
    ap.add_argument("--service-pack", help="a VS6 service pack installer you have (e.g. vs6sp5.exe)")
    args = ap.parse_args()
    dest = Path(args.dest).expanduser().resolve()
    target = dest / "VC98"

    with tempfile.TemporaryDirectory(dir=dest.parent if dest.parent.exists() else None) as tmp:
        tmp = Path(tmp)
        if args.source:
            src = Path(args.source).expanduser()
            if src.is_file() and src.suffix.lower() in ARCHIVE_EXT:
                print(f"extracting {src.name} ...")
                run_7z(src, tmp / "media")
                src = tmp / "media"
            vc98 = find_vc98(src)
            if vc98 is None:
                raise SystemExit(
                    "error: no VC98/Bin/CL.EXE found there. If the disc stores files compressed, install it "
                    "with its SETUP.EXE under Wine instead:\n"
                    "  WINEPREFIX=~/.wine-vc6 wine /path/to/disc/SETUP.EXE\n"
                    "then rerun this tool on ~/.wine-vc6/drive_c/'Program Files (x86)'/'Microsoft Visual Studio'")
            print(f"found {vc98}")
            target.mkdir(parents=True, exist_ok=True)
            for part in ("Bin", "Include", "Lib"):
                p = ci_child(vc98, part)
                if p is None:
                    raise SystemExit(f"error: {vc98} has no {part} folder")
                shutil.copytree(p, target / part.upper(), dirs_exist_ok=True)
            pdb = find_file(src, "MSPDB60.DLL")
            if pdb is None:
                raise SystemExit("error: MSPDB60.DLL not found on the media (normally Common/MSDev98/Bin)")
            shutil.copy2(pdb, target / "BIN" / "MSPDB60.DLL")
            n = restore_long_names(src, target)
            if n:
                print(f"restored {n} long file names from the setup INF")
        elif not (target / "BIN").exists():
            raise SystemExit("error: give the install media, or an existing dest to apply a service pack to")

        if args.service_pack:
            print(f"applying {Path(args.service_pack).name} ...")
            run_7z(Path(args.service_pack).expanduser(), tmp / "sp")
            extract_nested(tmp / "sp")
            replaced = []
            for f in (tmp / "sp").rglob("*"):
                if f.is_file() and f.name.lower() in SP_FILES:
                    existing = ci_child(target / "BIN", f.name)
                    shutil.copy2(f, existing or target / "BIN" / f.name.upper())
                    replaced.append(f.name.upper())
            # SP5 ships C2.DLL once per edition under disguised names, e.g.
            # "os\system\msvcep.dll<c2.dll>" with version 12.0.8966.0 for
            # Professional/Enterprise; the 11.x ones are the no-optimizer editions.
            for inf in (tmp / "sp").rglob("*"):
                if inf.suffix.lower() != ".inf" or not inf.is_file():
                    continue
                for line in inf.read_text(errors="replace").splitlines():
                    m = re.search(r"=\s*\d+,([^,<>]+)<c2\.dll>", line, re.IGNORECASE)
                    if not m:
                        continue
                    version = next((f for f in line.split(",") if re.fullmatch(r"\d+\.\d+\.\d+\.\d+", f.strip())), "")
                    if not version.startswith("12."):
                        continue
                    src_name = m.group(1).replace("\\", "/").split("/")[-1]
                    hit = find_file(tmp / "sp", src_name)
                    if hit is not None:
                        shutil.copy2(hit, target / "BIN" / "C2.DLL")
                        replaced.append(f"C2.DLL (from {src_name}, {version})")
            if not replaced:
                raise SystemExit("error: no compiler files found in that service pack")
            print(f"updated: {', '.join(sorted(set(replaced)))}")

    verify(target)
    print(f"\nready. add this to your shell (or .env.sh):\n  export MW_MSVC_ROOT={target}")


if __name__ == "__main__":
    main()
