#!/usr/bin/env python3
"""Reconstruct the UI element ID registrations of Morrowind's menu files.

Every menu source file registers the names of its UI elements at start-up:
    static UI_ID s_idMenuAlchemy_scrollpane = UI_RegisterID("MenuAlchemy_scrollpane");
VC6 compiles each into a 20-byte static initialiser:
    push "Name"; call UI_RegisterID; add esp,4; mov [id],ax; ret

  python3 tools/scan_ui_ids.py --image ...           # report
  python3 tools/scan_ui_ids.py --image ... --write   # write sources, header, build/ui_ranges.json

A run of registrations that directly follows a file's initialisers (an
src/tu block or RTTI definition) belongs to that file and is appended;
other runs start a file of their own. Only names taken from the exe's
strings and addresses are written, never code bytes.
"""
from __future__ import annotations

import argparse
import json
import re
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwtools.project import BUILD, ROOT, fmt_addr, load_index, load_json, load_units, open_checked_image  # noqa: E402

REGISTER = 0x0058DF10   # UI_RegisterID (MWSE: TES3_ui_registerID)
HEADER = ROOT / "include" / "game" / "ui_id.h"


def ident(name: str) -> str:
    return re.sub(r"\W", "_", name)


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--image", help="path to your Morrowind.exe (or set MW_IMAGE)")
    ap.add_argument("--write", action="store_true")
    args = ap.parse_args()
    img, label = open_checked_image(args.image)
    index = load_index()
    order = sorted(index)
    pos = {a: i for i, a in enumerate(order)}

    def ui_id(a: int):
        if index[a] != 20:
            return None
        b = img.read(a, 20)
        if not (b[0] == 0x68 and b[5] == 0xE8 and b[10:13] == b"\x83\xC4\x04" and b[13:15] == b"\x66\xA3" and b[19] == 0xC3):
            return None
        if (a + 10 + struct.unpack_from("<i", b, 6)[0]) & 0xFFFFFFFF != REGISTER:
            return None
        s = img.read(struct.unpack_from("<I", b, 1)[0], 96)
        return s[:s.index(0)].decode("latin1") if 0 in s else None

    runs, cur = [], []
    for a in order:
        n = ui_id(a)
        if n is None:
            if cur:
                runs.append(cur)
            cur = []
        else:
            cur.append((a, n))
    if cur:
        runs.append(cur)
    # a name can be registered once per file: split runs where one repeats
    split = []
    for run in runs:
        part, seen = [], set()
        for a, n in run:
            if n in seen:
                split.append(part)
                part, seen = [], set()
            part.append((a, n))
            seen.add(n)
        split.append(part)

    # owners: files whose last initialiser comes right before a run
    owner_of_last = {}
    for f in ("tu_ranges.json", "rtti_ranges.json"):
        if (BUILD / f).exists():
            for src, (lo, hi) in load_json(BUILD / f).items():
                hi = int(hi, 16)
                prev = max((a for a in order if int(lo, 16) <= a < hi), default=None)
                if prev is not None:
                    owner_of_last[prev] = src
    units = {f.address: u.source for u in load_units() for f in u.functions}
    files: dict[str, list] = {}
    for run in split:
        prev = order[pos[run[0][0]] - 1]
        src = owner_of_last.get(prev) or (units.get(prev) if units.get(prev, "").startswith("src/tu/") else None)
        src = src or f"src/tu/tu_{run[0][0]:08x}.cpp"
        files.setdefault(src, []).extend(run)
    n_ids = sum(len(r) for r in split)
    print(f"image: {label}")
    print(f"{n_ids} UI ID registrations in {len(split)} runs -> {len(files)} files "
          f"({sum(1 for s in files if (ROOT / s).exists())} existing, {sum(1 for s in files if not (ROOT / s).exists())} new)")
    if not args.write:
        for s, items in list(files.items())[:6]:
            print(f"  {s}: {len(items)} ids, first {items[0][1]!r}")
        return

    HEADER.write_text("""// Morrowind UI element IDs. Each menu source file registers the names of its
// elements at start-up and keeps the returned id in a file-local variable.
#ifndef GAME_UI_ID_H
#define GAME_UI_ID_H

typedef short UI_ID;
UI_ID UI_RegisterID(const char* pcName);   // 0x0058df10 (MWSE: TES3_ui_registerID)

#define UI_DECLARE_ID(name) static UI_ID s_id##name = UI_RegisterID(#name);
#define UI_DECLARE_ID_STR(var, string) static UI_ID s_id##var = UI_RegisterID(string);

#endif // GAME_UI_ID_H
""")
    ranges = {}
    for src, items in files.items():
        path = ROOT / src
        lines = []
        for _, n in items:
            lines.append(f"UI_DECLARE_ID({n})" if re.fullmatch(r"[A-Za-z_]\w*", n)
                         else f'UI_DECLARE_ID_STR({ident(n)}, "{n}")')
        if path.exists():
            text = path.read_text()
            if "#include <game/ui_id.h>" not in text:
                head_end = text.index("\n\n") + 1 if "\n\n" in text else len(text)
                # put the include after the existing includes
                last_inc = max(text.rfind("#include <ni/NiRegisterLoaders.h>"), text.rfind("#include <ni/NiRTTI.h>"),
                               text.rfind("#include <ni/NiClasses.h>"))
                if last_inc >= 0:
                    eol = text.index("\n", last_inc) + 1
                    text = text[:eol] + "#include <game/ui_id.h>\n" + text[eol:]
                else:
                    text = "#include <game/ui_id.h>\n" + text
            path.write_text(text.rstrip("\n") + "\n" + "\n".join(lines) + "\n")
        else:
            path.write_text(f"// A menu source file (real name unknown) whose static initialisers register\n"
                            f"// {len(items)} UI element ids, starting with {items[0][1]!r}. The code just before\n"
                            f"// {fmt_addr(items[0][0])} most likely belongs here.\n"
                            "#include <game/ui_id.h>\n\n" + "\n".join(lines) + "\n")
        ranges[src] = [fmt_addr(items[0][0]), fmt_addr(items[-1][0] + 20)]
    (BUILD / "ui_ranges.json").write_text(json.dumps(ranges, indent=1) + "\n")
    print(f"wrote {len(files)} sources, include/game/ui_id.h, build/ui_ranges.json")


if __name__ == "__main__":
    main()
