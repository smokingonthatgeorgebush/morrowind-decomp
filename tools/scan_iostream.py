#!/usr/bin/env python3
"""Source files that include <iostream> but no NetImmerse headers.

<iostream> defines two static objects (ios_base::Init and _Winit), so every
file that includes it ends with four compiler-generated functions:
    mov ecx,obj; call [ctor]; push dtor; call _atexit; pop ecx; ret   (x2)
    mov ecx,obj; jmp [dtor]                                           (x2)
Groups that no reconstructed file covers yet each mark the end of a source
file of their own; this writes one per group (src/tu/tu_<address>.cpp).

  python3 tools/scan_iostream.py --image ...           # report
  python3 tools/scan_iostream.py --image ... --write   # write sources and build/iostream_ranges.json
"""
from __future__ import annotations

import argparse
import json
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwtools.project import BUILD, ROOT, fmt_addr, load_index, load_units, open_checked_image  # noqa: E402

SEQUENCE = [("init", "??0Init@ios_base@std@@QAE@XZ"), ("dtor", "??1Init@ios_base@std@@QAE@XZ"),
            ("init", "??0_Winit@std@@QAE@XZ"), ("dtor", "??1_Winit@std@@QAE@XZ")]


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--image", help="path to your Morrowind.exe (or set MW_IMAGE)")
    ap.add_argument("--write", action="store_true")
    args = ap.parse_args()
    img, label = open_checked_image(args.image)
    imports = img.imports()
    index = load_index()
    order = sorted(index)
    claimed = {f.address for u in load_units() for f in u.functions}

    def kind(a: int):
        n = index[a]
        b = img.read(a, n)
        if n == 23 and b[0] == 0xB9 and b[5:7] == b"\xFF\x15" and b[11] == 0x68 and b[16] == 0xE8 and b[21:23] == b"\x59\xC3":
            return ("init", imports.get(struct.unpack_from("<I", b, 7)[0], ("", ""))[1])
        if n == 11 and b[0] == 0xB9 and b[5:7] == b"\xFF\x25":
            return ("dtor", imports.get(struct.unpack_from("<I", b, 7)[0], ("", ""))[1])
        return None

    groups = []
    i = 0
    while i + 4 <= len(order):
        addrs = order[i:i + 4]
        if not any(a in claimed for a in addrs) and [kind(a) for a in addrs] == SEQUENCE:
            groups.append(addrs)
            i += 4
        else:
            i += 1
    print(f"image: {label}\n{len(groups)} unclaimed <iostream> groups")
    if not args.write:
        return
    ranges = {}
    for g in groups:
        src = f"src/tu/tu_{g[0]:08x}.cpp"
        (ROOT / src).write_text(
            "// Source file (real name unknown) that includes <iostream> but no NetImmerse\n"
            "// headers: its static initialisers are the two <iostream> objects. The code\n"
            f"// just before {fmt_addr(g[0])} most likely belongs here.\n#include <iostream>\n")
        ranges[src] = [fmt_addr(g[0]), fmt_addr(g[3] + index[g[3]])]
    (BUILD / "iostream_ranges.json").write_text(json.dumps(ranges, indent=1) + "\n")
    print(f"wrote {len(groups)} sources and build/iostream_ranges.json")


if __name__ == "__main__":
    main()
