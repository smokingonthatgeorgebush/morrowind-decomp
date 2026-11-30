#!/usr/bin/env python3
"""Attach setup calls that open a file's initialiser block.

scan_initializers.py only kept "call FUN; mov [g],eax; ret" initialisers
between two loader registrations. A NetImmerse header can also start a
file's block with them (the animation header opens with three such calls
before NiKeyframeData registers), leaving them unmatched just before the
block. This walks back from each src/tu block over adjacent, unmatched
call-and-store initialisers and adds them at the top of that file's list.

  python3 tools/extend_blocks.py --image ...           # report
  python3 tools/extend_blocks.py --image ... --write   # edit sources and build/tu_ranges.json
"""
from __future__ import annotations

import argparse
import json
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwtools.project import BUILD, ROOT, fmt_addr, load_index, load_json, load_units, open_checked_image, parse_addr  # noqa: E402


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--image", help="path to your Morrowind.exe (or set MW_IMAGE)")
    ap.add_argument("--write", action="store_true")
    args = ap.parse_args()
    img, label = open_checked_image(args.image)
    index = load_index()
    order = sorted(index)
    pos = {a: i for i, a in enumerate(order)}
    claimed = {f.address for u in load_units() for f in u.functions}
    ranges = load_json(BUILD / "tu_ranges.json")

    def setup_call(a: int):
        if a in claimed or index[a] != 11:
            return None
        b = img.read(a, 11)
        if b[0] == 0xE8 and b[5] == 0xA3 and b[10] == 0xC3:
            return (a + 5 + struct.unpack_from("<i", b, 1)[0]) & 0xFFFFFFFF
        return None

    changes = {}
    for src, (lo, hi) in ranges.items():
        lo = parse_addr(lo)
        if lo not in pos:
            continue
        calls, i = [], pos[lo] - 1
        while i >= 0 and (t := setup_call(order[i])) is not None:
            calls.insert(0, (order[i], t))
            i -= 1
        if calls:
            changes[src] = calls
    print(f"image: {label}\n{sum(len(c) for c in changes.values())} leading setup calls in {len(changes)} files")
    if not args.write:
        return
    for src, calls in changes.items():
        path = ROOT / src
        text = path.read_text()
        lines = "".join(f"static int s_iFUN_{t:08x} = FUN_{t:08x}();\n" for _, t in calls)
        anchor = "#include <ni/NiRegisterLoaders.h>\n"
        j = text.index(anchor) + len(anchor)
        # after the remaining includes that directly follow
        while text.startswith("#include", j):
            j = text.index("\n", j) + 1
        if text.startswith("\n", j):
            j += 1
        text = text[:j] + lines + text[j:]
        path.write_text(text)
        ranges[src][0] = fmt_addr(calls[0][0])
    # every callee must be declared
    hdr = ROOT / "include" / "ni" / "NiRegisterLoaders.h"
    h = hdr.read_text()
    for t in sorted({t for c in changes.values() for _, t in c}):
        if f"int FUN_{t:08x}();" not in h:
            h = h.replace("\n#endif // NI_REGISTER_LOADERS_H", f"int FUN_{t:08x}();\n\n#endif // NI_REGISTER_LOADERS_H")
    hdr.write_text(h)
    (BUILD / "tu_ranges.json").write_text(json.dumps(ranges, indent=1) + "\n")
    print(f"edited {len(changes)} sources")
    (BUILD / "extended_files.txt").write_text("\n".join(changes) + "\n")


if __name__ == "__main__":
    main()
