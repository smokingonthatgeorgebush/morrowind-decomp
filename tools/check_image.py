#!/usr/bin/env python3
"""Check that a Morrowind.exe is a version this project targets.

  python3 tools/check_image.py --image /path/to/Morrowind.exe
  python3 tools/check_image.py --image ... --print        # show its fingerprint
  python3 tools/check_image.py --image ... --add "GOG"    # maintainers: accept it

The tools only read the file. An image is accepted if its SHA-256 matches
build/image_check.json, or if the hashes of its code and data sections all
match (so copies that differ only in their wrapper or headers are accepted).
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwtools.pe import PEImage  # noqa: E402
from mwtools.project import (IMAGE_CHECK_JSON, ImageRejected, check_image, fingerprint,  # noqa: E402
                             load_json, resolve_image_path, save_json)


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--image", help="path to Morrowind.exe (or set MW_IMAGE)")
    ap.add_argument("--print", action="store_true", help="print the image's fingerprint as JSON")
    ap.add_argument("--add", metavar="LABEL", help="add this image to the accepted list")
    args = ap.parse_args()

    img = PEImage(resolve_image_path(args.image))
    fp = fingerprint(img)
    if args.print:
        print(json.dumps(fp, indent=2))
        if not args.add:
            return
    if args.add:
        if fp["file_version"] != "1.6.1820":
            raise SystemExit(f"refusing: FileVersion is {fp['file_version']}, the project targets 1.6.1820")
        data = load_json(IMAGE_CHECK_JSON)
        data["accepted"].append({"label": args.add, **fp})
        save_json(IMAGE_CHECK_JSON, data)
        print(f"added '{args.add}' to {IMAGE_CHECK_JSON.name}")
        return
    try:
        print(f"OK: {check_image(img)}")
    except ImageRejected as e:
        print(f"REJECTED: {e}")
        sys.exit(1)


if __name__ == "__main__":
    main()
