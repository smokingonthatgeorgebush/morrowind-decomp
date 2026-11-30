"""Run the Visual C++ 6.0 compiler (CL.EXE), natively on Windows or under Wine.

Environment:
  MW_MSVC_ROOT    folder holding the VC6 toolchain: either the "VC98" folder
                  itself or the Visual Studio folder that contains VC98/ and
                  Common/MSDev98/ (it must contain Bin/CL.EXE).
  MW_WINEPREFIX   optional Wine prefix to use (Linux/macOS only).
  MW_WINE         optional wine binary (default: wine).
"""
from __future__ import annotations

import os
import subprocess
from dataclasses import dataclass
from pathlib import Path

from .project import ROOT


class ToolchainMissing(Exception):
    pass


def _ci_find(base: Path, *parts: str) -> Path | None:
    """Case-insensitive path lookup (VC6 ships upper-case file names)."""
    cur = base
    for part in parts:
        if not cur.is_dir():
            return None
        hit = next((p for p in cur.iterdir() if p.name.lower() == part.lower()), None)
        if hit is None:
            return None
        cur = hit
    return cur


@dataclass
class Toolchain:
    vc98: Path
    cl: Path
    include: list[Path]
    dll_dirs: list[Path]

    @classmethod
    def locate(cls) -> "Toolchain":
        root = os.environ.get("MW_MSVC_ROOT")
        if not root:
            raise ToolchainMissing("set MW_MSVC_ROOT to your Visual C++ 6.0 folder (see docs/toolchain.md)")
        root_p = Path(root).expanduser()
        vc98 = root_p if _ci_find(root_p, "Bin", "CL.EXE") else _ci_find(root_p, "VC98")
        cl = _ci_find(vc98, "Bin", "CL.EXE") if vc98 else None
        if cl is None:
            raise ToolchainMissing(f"no Bin/CL.EXE under {root_p} or {root_p}/VC98")
        include = [p for p in (_ci_find(vc98, "Include"),) if p]
        dll_dirs = [cl.parent]
        msdev = _ci_find(vc98.parent, "Common", "MSDev98", "Bin")   # MSPDB60.DLL lives here
        if msdev:
            dll_dirs.append(msdev)
        return cls(vc98, cl, include, dll_dirs)


def _native() -> bool:
    return os.name == "nt"


def to_host_path(p: Path) -> str:
    """Path as CL.EXE should see it."""
    p = Path(p).resolve()
    return str(p) if _native() else "Z:" + str(p).replace("/", "\\")


def compile_unit(tc: Toolchain, source: Path, obj: Path, flags: list[str],
                 include_dirs: list[Path] | None = None) -> tuple[bool, str]:
    obj.parent.mkdir(parents=True, exist_ok=True)
    if obj.exists():
        obj.unlink()
    incs = [ROOT / "include"] + list(include_dirs or [])
    args = ["/nologo", "/c", *flags,
            *[f"/I{to_host_path(i)}" for i in incs],
            f"/Fo{to_host_path(obj)}", to_host_path(source)]
    env = dict(os.environ)
    env["INCLUDE"] = ";".join(to_host_path(i) for i in tc.include)
    if _native():
        env["PATH"] = os.pathsep.join([*(str(d) for d in tc.dll_dirs), env.get("PATH", "")])
        cmd = [str(tc.cl), *args]
    else:
        env["WINEDEBUG"] = "-all"
        env["WINEPATH"] = ";".join(to_host_path(d) for d in tc.dll_dirs)
        if os.environ.get("MW_WINEPREFIX"):
            env["WINEPREFIX"] = os.environ["MW_WINEPREFIX"]
        cmd = [os.environ.get("MW_WINE", "wine"), str(tc.cl), *args]
    proc = subprocess.run(cmd, cwd=ROOT, env=env, capture_output=True, text=True, errors="replace")
    out = (proc.stdout + proc.stderr).strip()
    return proc.returncode == 0 and obj.exists(), out
