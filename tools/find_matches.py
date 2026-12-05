#!/usr/bin/env python3
"""Locate compiled functions in Morrowind.exe, verify them, and add them to the recipe.

Made for library code whose original source is known (zlib, libjpeg) but
also useful for game code: compile, then let the tool find where each
function lives instead of looking up addresses by hand.

  python3 tools/find_matches.py src/zlib/*.c --module zlib            # report only
  python3 tools/find_matches.py src/zlib/*.c --module zlib --apply    # write the recipe
  python3 tools/find_matches.py src/x.c --flags /O1 /MD               # try other flags

Steps:
  1. compile each source (its units.json flags, the defaults, or --flags),
  2. find index functions with the same length whose bytes are identical
     everywhere except relocation sites,
  3. settle duplicates using the call targets of already-located functions,
  4. infer addresses of referenced data (kept only when every reference
     agrees and the address lies in a data section),
  5. verify every candidate with the same comparison build_and_match.py
     uses, dropping failures and repeating until nothing changes.

Only functions that verify as matches are written (with --apply).
"""
from __future__ import annotations

import argparse
import bisect
import json
import struct
import sys
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwtools.coff import REL_DIR32, SYM_CLASS_STATIC, CoffObject  # noqa: E402
from mwtools.compare import _is_static_code, _literal_matches, compare_function, function_bytes  # noqa: E402
from mwtools.msvc import COMPILER_ENV, Toolchain, ToolchainMissing, compile_unit, toolchains_for  # noqa: E402
from mwtools.project import (ROOT, SYMBOLS_JSON, UNITS_JSON, FunctionEntry, Resolver, Unit,  # noqa: E402
                             fmt_addr, load_index, load_json, load_units, open_checked_image,
                             parse_addr)

DATA_SECTIONS = (".data", ".rdata", ".data1")


def rel_source(path: str) -> str:
    p = Path(path).resolve()
    try:
        rel = p.relative_to(ROOT).as_posix()
    except ValueError:
        raise SystemExit(f"error: {path} is not inside the repository")
    if not rel.startswith("src/"):
        raise SystemExit(f"error: {rel}: sources must live under src/")
    return rel


def implied_target(img, blob, r, address: int) -> int:
    site = address + r.offset
    addend = struct.unpack_from("<i", blob.data, r.offset)[0]
    orig = img.u32(site)
    if r.type == REL_DIR32:
        return (orig - addend) & 0xFFFFFFFF
    return (orig + site + 4 - addend) & 0xFFFFFFFF


def masked_equal(orig: bytes, data: bytes, mask: set[int]) -> bool:
    return all(i in mask or orig[i] == data[i] for i in range(len(data)))


def main() -> None:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("sources", nargs="+")
    ap.add_argument("--image", help="path to your Morrowind.exe (or set MW_IMAGE)")
    ap.add_argument("--module", default="game", help="module name for new units (game, zlib, libjpeg...)")
    ap.add_argument("--flags", nargs=argparse.REMAINDER, help="compiler flags for these units (must be last)")
    ap.add_argument("--range", nargs=2, metavar=("START", "END"),
                    help="only consider addresses in [START, END): where this file's code lies in the exe "
                         "(needed when its functions also exist, byte-identical, in other files)")
    ap.add_argument("--ranges", metavar="JSON",
                    help="per-source ranges: {\"src/x.cpp\": [\"0xSTART\", \"0xEND\"]} (like --range, per file)")
    ap.add_argument("--apply", action="store_true", help="write verified matches to units.json and symbols.json")
    ap.add_argument("--compiler", default="vc6", choices=sorted(COMPILER_ENV),
                    help="compiler for sources without a units.json entry (default: vc6)")
    ap.add_argument("--jobs", "-j", type=int, default=4)
    ap.add_argument("-v", "--verbose", action="store_true", help="list functions that were not found")
    args = ap.parse_args()

    img, label = open_checked_image(args.image)
    index = load_index()
    by_size: dict[int, list[int]] = defaultdict(list)
    for a, n in index.items():
        by_size[n].append(a)
    units = load_units()
    units_by_src = {u.source: u for u in units}
    defaults = load_json(UNITS_JSON).get("defaults", {}).get("flags", [])
    claimed = {f.address: (u.source, f.name) for u in units for f in u.functions}
    symbols = {k: parse_addr(v) for k, v in load_json(SYMBOLS_JSON).get("symbols", {}).items()}

    # 1. compile -------------------------------------------------------------
    work: list[Unit] = []
    for s in dict.fromkeys(rel_source(s) for s in args.sources):
        base = units_by_src.get(s)
        flags = list(args.flags) if args.flags else (base.flags if base else list(defaults))
        compiler = base.compiler if base else args.compiler
        work.append(Unit(s, flags, base.module if base else args.module, [], compiler=compiler))

    try:
        tcs = toolchains_for(work)
    except ToolchainMissing as e:
        raise SystemExit(f"error: {e}")

    def build(u: Unit):
        ok, out = compile_unit(tcs[u.compiler], ROOT / u.source, u.obj_path, u.flags)
        return u, (CoffObject(str(u.obj_path)) if ok else None), out

    with ThreadPoolExecutor(max_workers=max(1, args.jobs)) as pool:
        built = list(pool.map(build, work))
    objs: dict[str, CoffObject] = {}
    for u, obj, out in built:
        if obj is None:
            print(f"{u.source}: build failed\n  " + out.replace("\n", "\n  "))
        else:
            objs[u.source] = obj
    print(f"image: {label}; compiled {len(objs)}/{len(work)} sources")

    # 2. candidates by size and masked bytes ---------------------------------
    ranges: dict[str, tuple[int, int]] = {}
    if args.ranges:
        ranges = {rel_source(s): (parse_addr(lo), parse_addr(hi)) for s, (lo, hi) in load_json(Path(args.ranges)).items()}
    for s in by_size.values():
        s.sort()
    base_resolver = Resolver(units, symbols, img.imports())

    def consistent(obj, blob, a: int) -> bool:
        """Cheap rejection: references whose target is already known (imports,
        named symbols, literal contents) must agree with the original."""
        for r in blob.relocs:
            sym = obj.symbols[r.symbol]
            if sym.is_defined and obj.section(sym.section).is_code:
                continue
            tgt = implied_target(img, blob, r, a)
            if sym.name.startswith("__imp_") or (not sym.is_defined and sym.storage_class != SYM_CLASS_STATIC):
                known = base_resolver.lookup(sym.name)
                if known is not None and known != tgt:
                    return False
            elif sym.is_defined and not obj.section(sym.section).is_bss:
                addend = struct.unpack_from("<i", blob.data, r.offset)[0]
                if not _literal_matches(img, obj, sym, addend, (tgt + addend) & 0xFFFFFFFF)[0]:
                    return False
        return True

    cands: dict[tuple[str, str], list[int]] = {}
    for u in work:
        obj = objs.get(u.source)
        if obj is None:
            continue
        lo, hi = ranges.get(u.source) or ((parse_addr(args.range[0]), parse_addr(args.range[1])) if args.range else (0, 1 << 32))
        for sym in obj.defined_functions():
            blob = obj.function(sym.name)
            data = function_bytes(blob)
            mask = {r.offset + k for r in blob.relocs for k in range(4)}
            pool = by_size.get(len(data), [])
            pool = pool[bisect.bisect_left(pool, lo):bisect.bisect_left(pool, hi)]
            hits = [a for a in pool
                    if masked_equal(img.read(a, len(data)), data, mask)
                    and claimed.get(a, (u.source, sym.name)) == (u.source, sym.name)
                    and consistent(obj, blob, a)]
            cands[(u.source, sym.name)] = hits

    # tentative placement: unique candidates first
    placed: dict[tuple[str, str], int] = {k: v[0] for k, v in cands.items() if len(v) == 1}
    # 3. settle duplicates through call targets of placed functions
    for _ in range(10):
        changed = False
        for (src, name), addr in list(placed.items()):
            obj = objs[src]
            blob = obj.function(name)
            for r in blob.relocs:
                sym = obj.symbols[r.symbol]
                if not sym.is_function and not (sym.section == 0 and r.type != REL_DIR32):
                    continue
                key = (src, sym.name) if _is_static_code(obj, sym) else None
                if key is None:     # external function: look for it in any compiled unit
                    key = next(((s, sym.name) for s in objs if (s, sym.name) in cands
                                and not _is_static_code(objs[s], objs[s].find_symbol(sym.name))), None)
                if key is None or key in placed:
                    continue
                tgt = implied_target(img, blob, r, addr)
                if tgt in cands.get(key, ()):
                    placed[key] = tgt
                    changed = True
        if not changed:
            break
    # an address can only hold one function
    owners: dict[int, list] = defaultdict(list)
    for k, a in placed.items():
        owners[a].append(k)
    for a, ks in owners.items():
        if len(ks) > 1:
            for k in ks:
                placed.pop(k, None)

    global_props: dict[str, int] = {}                 # -> symbols.json
    local_props: dict[str, dict[str, int]] = defaultdict(dict)   # -> units.json "data"

    def tentative_units() -> list[Unit]:
        per: dict[str, list[FunctionEntry]] = defaultdict(list)
        for (src, name), a in placed.items():
            per[src].append(FunctionEntry(a, name))
        out = []
        for u in work:
            existing = units_by_src.get(u.source)
            fns = {f.name: f for f in (existing.functions if existing else [])}
            for f in per.get(u.source, []):
                fns.setdefault(f.name, f)
            data = {**(existing.data if existing else {}), **local_props.get(u.source, {})}
            out.append(Unit(u.source, u.flags, u.module, sorted(fns.values(), key=lambda f: f.address), data))
        return out

    def state():
        new_units = tentative_units()
        others = [u for u in units if u.source not in objs]
        resolver = Resolver(others + new_units, {**symbols, **global_props}, img.imports())
        locals_ = {u.source: Resolver.unit_local(u) for u in new_units}
        return resolver, locals_

    def infer_names(resolver, locals_):
        """Addresses for names the placed functions reference but nobody has named yet."""
        g: dict[str, set[int]] = defaultdict(set)
        loc: dict[tuple[str, str], set[int]] = defaultdict(set)
        for (src, name), addr in placed.items():
            obj = objs[src]
            blob = obj.function(name)
            for r in blob.relocs:
                sym = obj.symbols[r.symbol]
                if sym.name.startswith((".", "$", "__real@", "__imp_")):
                    continue
                if sym.is_defined and obj.section(sym.section).is_code:
                    continue                      # our own functions are placed, not inferred
                if sym.is_defined and not obj.section(sym.section).is_bss:
                    continue                      # initialised data is checked by content
                known = resolver.lookup(sym.name, locals_[src])
                if known is not None and sym.name not in global_props and sym.name not in local_props.get(src, {}):
                    continue
                tgt = implied_target(img, blob, r, addr)
                sec = img.section_for_va(tgt)
                if sym.is_defined:                # static/external data defined here (.bss)
                    if sec and sec.name in DATA_SECTIONS:
                        if sym.storage_class == SYM_CLASS_STATIC:
                            loc[(src, sym.name)].add(tgt)
                        else:
                            g[sym.name].add(tgt)
                elif sec and sec.name in DATA_SECTIONS and r.type == REL_DIR32:
                    g[sym.name].add(tgt)          # external data
                elif tgt in index:
                    g[sym.name].add(tgt)          # external function not decompiled here (CRT etc.)
        new_g = {n: next(iter(a)) for n, a in g.items()
                 if len(a) == 1 and symbols.get(n, next(iter(a))) == next(iter(a))}
        new_l: dict[str, dict[str, int]] = defaultdict(dict)
        for (src, n), a in loc.items():
            if len(a) == 1:
                new_l[src][n] = next(iter(a))
        return new_g, new_l

    def place_ambiguous(resolver, locals_) -> bool:
        """Pick among byte-identical candidates: drop those whose references
        contradict known names, then prefer the single one next to the rest of
        its source file (a file's functions are laid out together)."""
        changed = False
        taken = {a: k for k, a in placed.items()}
        taken.update({a: k for a, k in claimed.items() if a not in taken})
        for key, cs in cands.items():
            if key in placed or len(cs) < 2:
                continue
            src, name = key
            viable = []
            for a in cs:
                if taken.get(a, key) != key:     # held by a different function
                    continue
                r = compare_function(img, objs[src], name, a, resolver, index, {**locals_[src], name: a})
                if r.status in ("match", "unresolved"):
                    viable.append((a, r.status))
            matches = [a for a, s in viable if s == "match"]
            pick = matches[0] if len(matches) == 1 else None
            if pick is None and len(viable) == 1:
                pick = viable[0][0]               # the only candidate the evidence allows
            if pick is None and viable:
                mine = [a for (s, _), a in placed.items() if s == src]
                if mine:
                    lo, hi = min(mine) - 0x400, max(mine) + index.get(max(mine), 0) + 0x400
                    near = [a for a, _ in viable if lo <= a <= hi]
                    if len(near) == 1:
                        pick = near[0]
            if pick is not None:
                placed[key] = pick
                taken[pick] = key
                changed = True
        return changed

    # 4 + 5. place, infer names, verify; repeat until stable -----------------
    results = {}
    for _ in range(30):
        resolver, locals_ = state()
        moved = place_ambiguous(resolver, locals_)
        resolver, locals_ = state()
        new_g, new_l = infer_names(resolver, locals_)
        learned = new_g != global_props or dict(new_l) != dict(local_props)
        global_props, local_props = new_g, defaultdict(dict, new_l)
        resolver, locals_ = state()
        results = {k: compare_function(img, objs[k[0]], k[1], a, resolver, index, locals_[k[0]])
                   for k, a in placed.items()}
        bad = [k for k, r in results.items() if r.status in ("mismatch", "error", "missing")]
        for k in bad:
            placed.pop(k, None)
        if not (moved or learned or bad):
            break

    verified = {k: placed[k] for k, r in results.items() if r.status == "match" and k in placed}
    used: dict[str, set[str]] = defaultdict(set)
    for (src, name) in verified:
        obj = objs[src]
        for r in obj.function(name).relocs:
            used[src].add(obj.symbols[r.symbol].name)
    all_used = set().union(*used.values()) if used else set()
    proposals = {n: a for n, a in global_props.items() if n in all_used and n not in symbols}
    local_new = {src: {n: a for n, a in d.items() if n in used[src]} for src, d in local_props.items()}

    # report -----------------------------------------------------------------
    total_m = total_b = 0
    for u in work:
        obj = objs.get(u.source)
        if obj is None:
            continue
        names = [s.name for s in obj.defined_functions()]
        m = [n for n in names if (u.source, n) in verified]
        b = sum(index[verified[(u.source, n)]] for n in m)
        total_m += len(m)
        total_b += b
        amb = [n for n in names if len(cands.get((u.source, n), [])) > 1 and (u.source, n) not in verified]
        print(f"  {u.source}: {len(m)}/{len(names)} functions verified ({b} bytes)"
              + (f", {len(amb)} ambiguous" if amb else ""))
        if args.verbose:
            for n in names:
                if (u.source, n) in verified:
                    continue
                r = results.get((u.source, n))
                why = r.message if r else ("ambiguous" if n in amb else "no function with these bytes")
                print(f"      - {n}: {why}")
    n_local = sum(len(d) for d in local_new.values())
    print(f"verified {total_m} functions, {total_b} bytes; {len(proposals)} new global names, {n_local} file-local")

    if not args.apply:
        print("(dry run: add --apply to write the recipe)")
        return

    # apply ------------------------------------------------------------------
    data = load_json(UNITS_JSON)
    entries = {u["source"]: u for u in data["units"]}
    for u in work:
        fns = sorted(((a, n) for (s, n), a in verified.items() if s == u.source), key=lambda x: x[0])
        if not fns and u.source not in entries:
            continue
        e = entries.get(u.source)
        if e is None:
            e = {"source": u.source, "module": u.module, "functions": []}
            if u.flags != defaults:
                e["flags"] = u.flags
            if u.compiler != data.get("defaults", {}).get("compiler", "vc6"):
                e["compiler"] = u.compiler
            data["units"].append(e)
            entries[u.source] = e
        elif u.compiler != data.get("defaults", {}).get("compiler", "vc6"):
            e["compiler"] = u.compiler
        have = {f["name"] for f in e["functions"]}
        e["functions"] += [{"address": fmt_addr(a), "name": n} for a, n in fns if n not in have]
        e["functions"].sort(key=lambda f: parse_addr(f["address"]))
        if local_new.get(u.source):
            e.setdefault("data", {}).update({n: fmt_addr(a) for n, a in local_new[u.source].items()})
            e["data"] = dict(sorted(e["data"].items(), key=lambda kv: parse_addr(kv[1])))
    data["units"].sort(key=lambda e: e["source"])
    UNITS_JSON.write_text(json.dumps(data, indent=2) + "\n")
    sd = load_json(SYMBOLS_JSON)
    sd["symbols"].update({n: fmt_addr(a) for n, a in sorted(proposals.items())})
    # a symbol that is now a matched function is defined by its unit instead
    defined = {f["name"] for e in data["units"] for f in e["functions"]}
    for n in [n for n in sd["symbols"] if n in defined]:
        del sd["symbols"][n]
    sd["symbols"] = dict(sorted(sd["symbols"].items(), key=lambda kv: parse_addr(kv[1])))
    SYMBOLS_JSON.write_text(json.dumps(sd, indent=2) + "\n")
    print("wrote build/units.json and build/symbols.json; confirm with tools/build_and_match.py")


if __name__ == "__main__":
    main()
