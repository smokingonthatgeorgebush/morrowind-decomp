"""Run Visual C++ compilers (CL.EXE), natively on Windows or under Wine.

Environment:
  MW_MSVC_ROOT        folder holding the VC6 toolchain: either the "VC98"
                      folder itself or the Visual Studio folder that contains
                      VC98/ and Common/MSDev98/ (it must contain Bin/CL.EXE).
  MW_MSVC_ROOT_VC6PP  folder holding a copy of the VC6 Service Pack 5 toolchain
                      with the Visual C++ 6.0 Processor Pack applied (C2.DLL
                      13.00.9044). Needed for NetImmerse units.
  MW_MSVC_ROOT_VC70   folder holding the Visual C++ .NET 2002 (VC7.0)
                      toolchain (it must contain bin/CL.EXE).
  MW_MSVC_ROOT_VC71   folder holding the Visual C++ .NET 2003 (VC7.1)
                      toolchain (it must contain bin/CL.EXE). Needed for the
                      zlib units, which were built with VC7.1.
  MW_WINEPREFIX       optional Wine prefix to use (Linux/macOS only). For
                      VC7.1, MW_WINEPREFIX_VC71 overrides it.
  MW_WINE             optional wine binary (default: wine).
"""
from __future__ import annotations

import os
import subprocess
from dataclasses import dataclass
from pathlib import Path

from .project import ROOT


class ToolchainMissing(Exception):
    pass


# The units.json "compiler" key selects one of these. Keep the default at vc6
# so every existing recipe keeps working unchanged.
COMPILER_ENV = {
    "vc6": "MW_MSVC_ROOT",
    "vc6pp": "MW_MSVC_ROOT_VC6PP",
    "vc70": "MW_MSVC_ROOT_VC70",
    "vc71": "MW_MSVC_ROOT_VC71",
}
COMPILER_LABEL = {
    "vc6": "Visual C++ 6.0",
    "vc6pp": "Visual C++ 6.0 Service Pack 5 with the Processor Pack",
    "vc70": "Visual C++ .NET 2002 (VC7.0)",
    "vc71": "Visual C++ .NET 2003 (VC7.1)",
}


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
    compiler: str = "vc6"
    wineprefix: str | None = None

    @classmethod
    def locate(cls, compiler: str = "vc6") -> "Toolchain":
        env = COMPILER_ENV.get(compiler)
        if env is None:
            raise ToolchainMissing(f"unknown compiler {compiler!r} (known: {', '.join(sorted(COMPILER_ENV))})")
        root = os.environ.get(env)
        if not root:
            raise ToolchainMissing(
                f"set {env} to your {COMPILER_LABEL[compiler]} folder (see docs/toolchain.md)")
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
        prefix_var = "MW_WINEPREFIX_VC71" if compiler == "vc71" else "MW_WINEPREFIX"
        wineprefix = os.environ.get(prefix_var) or os.environ.get("MW_WINEPREFIX")
        return cls(vc98, cl, include, dll_dirs, compiler, wineprefix)


def toolchains_for(units: list) -> dict[str, "Toolchain"]:
    """Locate only the compilers the selected units actually need."""
    return {name: Toolchain.locate(name) for name in sorted({u.compiler for u in units})}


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
        if tc.wineprefix:
            env["WINEPREFIX"] = tc.wineprefix
        cmd = [os.environ.get("MW_WINE", "wine"), str(tc.cl), *args]
    proc = subprocess.run(cmd, cwd=ROOT, env=env, capture_output=True, text=True, errors="replace")
    out = (proc.stdout + proc.stderr).strip()
    return proc.returncode == 0 and obj.exists(), out
