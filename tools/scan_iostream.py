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
    # The same two objects compiled without /Ob2 (no automatic inlining): four
    # functions each, a wrapper (call ctor-stub; jmp atexit-stub), the
    # constructor stub, the atexit registration and the destructor stub.
    def wrapper(a: int):
        b = img.read(a, index[a])
        if index[a] != 10 or b[0] != 0xE8 or b[5] != 0xE9:
            return None
        return ((a + 5 + struct.unpack_from("<i", b, 1)[0]) & 0xFFFFFFFF,
                (a + 10 + struct.unpack_from("<i", b, 6)[0]) & 0xFFFFFFFF)

    def ctor_stub(a: int):
        b = img.read(a, index[a])
        if index[a] == 11 and b[0] == 0xB9 and b[5:7] == b"\xFF\x25":
            return imports.get(struct.unpack_from("<I", b, 7)[0], ("", ""))[1]
        return None

    def atexit_stub(a: int):
        b = img.read(a, index[a])
        return index[a] == 12 and b[0] == 0x68 and b[5] == 0xE8 and b[10:12] == b"\x59\xC3"

    ob1 = []
    i = 0
    while i + 8 <= len(order):
        addrs = order[i:i + 8]
        ok = not any(a in claimed for a in addrs)
        if ok:
            for k, (ctor, dtor) in enumerate((("??0Init@ios_base@std@@QAE@XZ", "??1Init@ios_base@std@@QAE@XZ"),
                                              ("??0_Winit@std@@QAE@XZ", "??1_Winit@std@@QAE@XZ"))):
                w, c, x, d = addrs[4 * k:4 * k + 4]
                ok = ok and wrapper(w) == (c, x) and ctor_stub(c) == ctor and atexit_stub(x) and ctor_stub(d) == dtor
        if ok:
            ob1.append(addrs)
            i += 8
        else:
            i += 1
    print(f"image: {label}\n{len(groups)} unclaimed <iostream> groups, {len(ob1)} more compiled without /Ob2")
    if not args.write:
        return
    ranges_ob1 = {}
    for g in ob1:
        src = f"src/tu/tu_{g[0]:08x}.cpp"
        (ROOT / src).write_text(
            "// Source file (real name unknown) that includes <iostream>, compiled without\n"
            "// /Ob2: each static object gets separate constructor, atexit and destructor\n"
            f"// functions. The code just before {fmt_addr(g[0])} most likely belongs here.\n#include <iostream>\n")
        ranges_ob1[src] = [fmt_addr(g[0]), fmt_addr(g[7] + index[g[7]])]
    if ranges_ob1:
        (BUILD / "iostream_ob1_ranges.json").write_text(json.dumps(ranges_ob1, indent=1) + "\n")
    ranges = {}
    for g in groups:
        src = f"src/tu/tu_{g[0]:08x}.cpp"
        (ROOT / src).write_text(
            "// Source file (real name unknown) that includes <iostream> but no NetImmerse\n"
            "// headers: its static initialisers are the two <iostream> objects. The code\n"
            f"// just before {fmt_addr(g[0])} most likely belongs here.\n#include <iostream>\n")
        ranges[src] = [fmt_addr(g[0]), fmt_addr(g[3] + index[g[3]])]
    if ranges:
        (BUILD / "iostream_ranges.json").write_text(json.dumps(ranges, indent=1) + "\n")
    print(f"wrote {len(groups)} sources and build/iostream_ranges.json")


if __name__ == "__main__":
    main()
