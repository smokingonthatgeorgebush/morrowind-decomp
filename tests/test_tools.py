"""Tests for the COFF reader and the matcher.

Objects are assembled with clang (target i686-pc-windows-msvc), so the exact
bytes and relocations are under the test's control. The game is not needed:
a small fake image stands in for Morrowind.exe. If MW_IMAGE points at a real
Morrowind.exe 1.6.1820, an extra test runs against it (it reads the bytes at
run time; no game data is stored in this repository).

  python3 -m unittest discover -s tests -v
"""
from __future__ import annotations

import importlib.util
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

from mwtools.coff import CoffObject  # noqa: E402
from mwtools.compare import compare_function  # noqa: E402
from mwtools.project import Resolver, Unit, FunctionEntry  # noqa: E402

CLANG = shutil.which("clang")


def p32(v: int) -> bytes:
    return struct.pack("<I", v & 0xFFFFFFFF)


def func(name: str, body: str) -> str:
    return (f'.text\n.globl "{name}"\n.def "{name}"\n.scl 2\n.type 32\n.endef\n'
            f'"{name}":\n{body}\n')


class FakeImage:
    """Just enough of PEImage for compare_function."""

    def __init__(self, chunks: dict[int, bytes], imports: dict[int, tuple[str, str]] | None = None):
        self.chunks = chunks
        self._imports = imports or {}

    def _find(self, va):
        for base, data in self.chunks.items():
            if base <= va < base + len(data):
                return base, data
        return None

    def is_mapped(self, va: int) -> bool:
        return self._find(va) is not None

    def read(self, va: int, n: int) -> bytes:
        hit = self._find(va)
        if hit is None or va + n > hit[0] + len(hit[1]):
            raise ValueError(f"unmapped read at {va:#x}")
        return hit[1][va - hit[0]: va - hit[0] + n]

    def imports(self):
        return self._imports


@unittest.skipUnless(CLANG, "clang is needed to assemble test objects")
class MatcherTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()

    def tearDown(self):
        self.tmp.cleanup()

    def assemble(self, asm: str) -> CoffObject:
        src = Path(self.tmp.name) / "t.s"
        obj = Path(self.tmp.name) / "t.obj"
        src.write_text(".intel_syntax noprefix\n" + asm)
        subprocess.run([CLANG, "--target=i686-pc-windows-msvc", "-c", str(src), "-o", str(obj)],
                       check=True, capture_output=True)
        return CoffObject(str(obj))

    def resolver(self, functions=(), symbols=None, imports=None):
        unit = Unit("x.cpp", [], functions=[FunctionEntry(a, n) for n, a in functions])
        return Resolver([unit], symbols or {}, imports or {})

    # A constructor that stores a vtable pointer: mov eax,ecx; mov dword [eax], vtbl; ret
    CTOR = func("??0Foo@@QAE@XZ", ".byte 0x8b, 0xc1, 0xc7, 0x00\n.long \"??_7Foo@@6B@\"\n.byte 0xc3")
    CTOR_ORIG = b"\x8b\xc1\xc7\x00" + p32(0x00750010) + b"\xc3"

    def test_coff_reader(self):
        obj = self.assemble(self.CTOR)
        fn = obj.function("??0Foo@@QAE@XZ")
        self.assertEqual(len(fn.data), 9)
        self.assertEqual(len(fn.relocs), 1)
        self.assertEqual(fn.relocs[0].offset, 4)
        self.assertEqual(obj.symbols[fn.relocs[0].symbol].name, "??_7Foo@@6B@")

    def test_match_with_named_data(self):
        obj = self.assemble(self.CTOR)
        img = FakeImage({0x401000: self.CTOR_ORIG})
        r = compare_function(img, obj, "??0Foo@@QAE@XZ", 0x401000,
                             self.resolver(symbols={"??_7Foo@@6B@": 0x00750010}), {0x401000: 9})
        self.assertEqual(r.status, "match", r.message)

    def test_unnamed_data_is_unresolved_with_suggestion(self):
        obj = self.assemble(self.CTOR)
        img = FakeImage({0x401000: self.CTOR_ORIG, 0x750000: b"\0" * 64})
        r = compare_function(img, obj, "??0Foo@@QAE@XZ", 0x401000, self.resolver(), {0x401000: 9})
        self.assertEqual(r.status, "unresolved")
        self.assertEqual(r.relocs[0].implied_target, 0x00750010)

    def test_wrong_address_is_mismatch(self):
        obj = self.assemble(self.CTOR)
        img = FakeImage({0x401000: self.CTOR_ORIG})
        r = compare_function(img, obj, "??0Foo@@QAE@XZ", 0x401000,
                             self.resolver(symbols={"??_7Foo@@6B@": 0x00750020}))
        self.assertEqual(r.status, "mismatch")

    def test_byte_difference_is_mismatch(self):
        obj = self.assemble(self.CTOR)
        orig = bytearray(self.CTOR_ORIG)
        orig[0] = 0x89
        img = FakeImage({0x401000: bytes(orig)})
        r = compare_function(img, obj, "??0Foo@@QAE@XZ", 0x401000,
                             self.resolver(symbols={"??_7Foo@@6B@": 0x00750010}))
        self.assertEqual(r.status, "mismatch")
        self.assertEqual(r.first_diff, 0)

    def test_size_must_match_index(self):
        obj = self.assemble(self.CTOR)
        img = FakeImage({0x401000: self.CTOR_ORIG + b"\x90" * 7})
        r = compare_function(img, obj, "??0Foo@@QAE@XZ", 0x401000,
                             self.resolver(symbols={"??_7Foo@@6B@": 0x00750010}), {0x401000: 12})
        self.assertEqual(r.status, "mismatch")
        self.assertIn("size", r.message)

    def test_call_to_listed_function(self):
        obj = self.assemble(func("_caller", "call _callee\nret"))
        # original: call 0x401100 from 0x401000 -> rel32 = 0x401100 - 0x401005
        img = FakeImage({0x401000: b"\xe8" + p32(0x401100 - 0x401005) + b"\xc3"})
        ok = compare_function(img, obj, "_caller", 0x401000, self.resolver(functions=[("_callee", 0x401100)]))
        self.assertEqual(ok.status, "match", ok.message)
        bad = compare_function(img, obj, "_caller", 0x401000, self.resolver(functions=[("_callee", 0x401200)]))
        self.assertEqual(bad.status, "mismatch")

    def test_static_function_resolves_within_its_unit(self):
        # two units each have a static "_helper"; the caller's must win
        asm = func("_caller", "call _helper\nret") + \
            '.def "_helper"\n.scl 3\n.type 32\n.endef\n"_helper":\n.byte 0xc3\n'
        obj = self.assemble(asm)
        img = FakeImage({0x401000: b"\xe8" + p32(0x401100 - 0x401005) + b"\xc3", 0x401100: b"\xc3"})
        units = [Unit("a.c", [], functions=[FunctionEntry(0x401000, "_caller"), FunctionEntry(0x401100, "_helper")]),
                 Unit("b.c", [], functions=[FunctionEntry(0x402000, "_helper")])]
        resolver = Resolver(units, {}, {})
        local = Resolver.unit_local(units[0])
        r = compare_function(img, obj, "_caller", 0x401000, resolver, None, local)
        self.assertEqual(r.status, "match", r.message)
        # without the unit's own map the name is ambiguous: unresolved, never a wrong match
        r = compare_function(img, obj, "_caller", 0x401000, resolver, None, None)
        self.assertEqual(r.status, "unresolved")

    def test_placeholder_names_carry_their_address(self):
        r = Resolver([], {}, {})
        self.assertEqual(r.lookup("?FUN_0070c510@@YAHXZ"), 0x0070C510)
        self.assertEqual(r.lookup("_DAT_007c5f0c"), 0x007C5F0C)
        self.assertIsNone(r.lookup("?FUNNY_0070c510@@YAHXZ"))

    def test_except_list_and_eh_stub(self):
        # mov eax, fs:[__except_list]; push offset $Lstub; ret   +   a stub in .text$x
        asm = func("_f", '.byte 0x64, 0xa1\n.long __except_list\n.byte 0x68\n.long "$Lstub"\n.byte 0xc3') + \
            '.section .text$x,"xr"\n"$Lstub":\n.byte 0xb8, 0x11, 0x22, 0x33, 0x44\n'
        obj = self.assemble(asm)
        code = b"\x64\xa1" + p32(0) + b"\x68" + p32(0x727cf3) + b"\xc3"
        good = FakeImage({0x401000: code, 0x727cf3: b"\xb8\x11\x22\x33\x44"})
        self.assertEqual(compare_function(good, obj, "_f", 0x401000, self.resolver()).status, "match")
        bad = FakeImage({0x401000: code, 0x727cf3: b"\xb8\x11\x22\x33\x45"})
        self.assertEqual(compare_function(bad, obj, "_f", 0x401000, self.resolver()).status, "mismatch")

    def test_import_through_iat(self):
        obj = self.assemble(func("_nap", 'push 1\n.byte 0xff, 0x15\n.long "__imp__Sleep@4"\nret'))
        img = FakeImage({0x401000: b"\x6a\x01\xff\x15" + p32(0x746100) + b"\xc3"})
        r = compare_function(img, obj, "_nap", 0x401000,
                             self.resolver(imports={0x746100: ("KERNEL32.dll", "Sleep")}))
        self.assertEqual(r.status, "match", r.message)

    def test_string_literal_content(self):
        asm = func("_greet", '.byte 0x68\n.long "$SG100"\n.byte 0xc3') + \
            '.data\n"$SG100":\n.asciz "Vivec"\n'
        obj = self.assemble(asm)
        code = b"\x68" + p32(0x7700a0) + b"\xc3"
        good = FakeImage({0x401000: code, 0x770000: b"\0" * 0xA0 + b"Vivec\0" + b"\0" * 10})
        self.assertEqual(compare_function(good, obj, "_greet", 0x401000, self.resolver()).status, "match")
        bad = FakeImage({0x401000: code, 0x770000: b"\0" * 0xA0 + b"Almal\0" + b"\0" * 10})
        self.assertEqual(compare_function(bad, obj, "_greet", 0x401000, self.resolver()).status, "mismatch")

    def test_jump_table_inside_function(self):
        body = (".byte 0xff, 0x24, 0x85\n.long tbl\n"   # jmp [eax*4+tbl]
                "c0:\n.byte 0xc3\nc1:\n.byte 0xc3\n.p2align 2, 0x90\n"
                "tbl:\n.long c0\n.long c1")
        obj = self.assemble(func("_sw", body))
        base = 0x401000
        orig = b"\xff\x24\x85" + p32(base + 12) + b"\xc3\xc3\x90\x90\x90" + p32(base + 7) + p32(base + 8)
        r = compare_function(FakeImage({base: orig}), obj, "_sw", base, self.resolver())
        self.assertEqual(r.status, "match", r.message)




class NextTargetsTests(unittest.TestCase):
    """The --max-size / --has-header / --beginner target filters."""

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()

    def tearDown(self):
        self.tmp.cleanup()

    def _unmatched(self, count=3, limit=100):
        index = json.loads((ROOT / "build" / "function_index.json").read_text())["functions"]
        units = json.loads((ROOT / "build" / "units.json").read_text())["units"]
        matched = {int(f["address"], 16) for u in units for f in u["functions"]}
        rows = sorted((int(a, 16), size) for a, size in index
                      if int(a, 16) not in matched and 0x401000 <= int(a, 16) < 0x740000
                      and size <= limit)
        return rows[:count]

    def _run(self, *args, refs: dict | None = None):
        env = os.environ.copy()
        env.pop("MW_REF_NAMES", None)
        if refs is not None:
            path = Path(self.tmp.name) / "names.json"
            path.write_text(json.dumps(refs))
            env["MW_REF_NAMES"] = str(path)
        out = subprocess.run([sys.executable, str(ROOT / "tools" / "next_targets.py"), *args],
                             cwd=ROOT, env=env, capture_output=True, text=True, check=True)
        return json.loads(out.stdout)

    def test_max_size_filters_upper_bound(self):
        rows = self._run("--max-size", "32", "--count", "1000", "--json")
        self.assertTrue(rows)
        self.assertTrue(all(r["size"] <= 32 for r in rows))

    def test_has_header_keeps_only_named_header_classes(self):
        picked = self._unmatched(count=3, limit=100)
        refs = {f"0x{a:08x}": "TES3_Statistic_getBase" for a, _ in picked}
        rows = self._run("--has-header", "--count", "1000", "--json", refs=refs)
        self.assertEqual({int(r["address"], 16) for r in rows}, {a for a, _ in picked})
        self.assertTrue(all(r["header"].endswith(".h") for r in rows))

    def test_beginner_is_small_named_headed_and_sorted(self):
        picked = self._unmatched(count=4, limit=100)
        refs = {f"0x{a:08x}": "TES3_Statistic_getBase" for a, _ in picked}
        rows = self._run("--beginner", "--count", "1000", "--json", refs=refs)
        self.assertEqual({int(r["address"], 16) for r in rows}, {a for a, _ in picked})
        self.assertTrue(all(r["name"] and r["header"] and r["size"] <= 256 for r in rows))
        sizes = [r["size"] for r in rows]
        self.assertEqual(sizes, sorted(sizes))

    def test_header_aliases_and_unknowns(self):
        spec = importlib.util.spec_from_file_location("next_targets", ROOT / "tools" / "next_targets.py")
        nt = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(nt)
        self.assertEqual(nt.header_for_class("MobileObject"), "include/game/mobile.h")
        self.assertEqual(nt.header_for_class("Statistic"), "include/game/statistic.h")
        self.assertIsNone(nt.header_for_class("NoSuchClass"))


class RecipeCompilerTests(unittest.TestCase):
    """The per-unit compiler field used by the zlib units."""

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()

    def tearDown(self):
        self.tmp.cleanup()

    def test_compiler_defaults_and_overrides(self):
        from mwtools.project import load_units
        path = Path(self.tmp.name) / "units.json"
        path.write_text(json.dumps({
            "defaults": {"compiler": "vc6", "flags": ["/O2"]},
            "units": [
                {"source": "src/game/a.cpp", "functions": []},
                {"source": "src/zlib/z.c", "compiler": "vc71",
                 "flags": ["/O2", "/Os"], "functions": []},
            ],
        }))
        units = load_units(path)
        self.assertEqual([u.compiler for u in units], ["vc6", "vc71"])
        self.assertEqual(units[1].flags, ["/O2", "/Os"])

    def test_processor_pack_has_its_own_folder(self):
        from mwtools.msvc import Toolchain, ToolchainMissing
        root = Path(self.tmp.name) / "VC98"
        (root / "Bin").mkdir(parents=True)
        (root / "Bin" / "CL.EXE").touch()
        with mock.patch.dict(os.environ, {"MW_MSVC_ROOT_VC6PP": str(root)}):
            self.assertEqual(Toolchain.locate("vc6pp").vc98, root)
        with mock.patch.dict(os.environ, {"MW_MSVC_ROOT": str(root)}):
            os.environ.pop("MW_MSVC_ROOT_VC6PP", None)
            with self.assertRaisesRegex(ToolchainMissing, "MW_MSVC_ROOT_VC6PP"):
                Toolchain.locate("vc6pp")

    def test_unknown_compiler_is_rejected(self):
        from mwtools.msvc import Toolchain, ToolchainMissing
        with self.assertRaises(ToolchainMissing):
            Toolchain.locate("vc99")


class PrGuardTests(unittest.TestCase):
    def _module(self):
        spec = importlib.util.spec_from_file_location("pr_guard", ROOT / ".github" / "pr_guard.py")
        mod = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(mod)
        return mod

    def test_added_addresses_and_ok_lines(self):
        pg = self._module()
        patch = ('@@ -1,2 +1,6 @@\n'
                 '+        {\n'
                 '+          "address": "0x006896ae",\n'
                 '+          "name": "_FUN_006896ae"\n'
                 '+        },\n')
        added, seen = pg.added_unit_addresses([{"filename": "build/units.json", "patch": patch}])
        self.assertTrue(seen)
        self.assertEqual(added, {0x006896AE})
        self.assertEqual(pg.ok_addresses("  OK   0x006896ae _FUN_006896ae  (6 bytes)"),
                         {0x006896AE})
        self.assertEqual(pg.ok_addresses("  OK   0x006896af _FUN_006896af  (6 bytes)"),
                         {0x006896AF})

    def test_missing_patch_is_reported(self):
        pg = self._module()
        added, seen = pg.added_unit_addresses([{"filename": "build/units.json"}])
        self.assertEqual(added, set())
        self.assertFalse(seen)


class StatusTableTests(unittest.TestCase):
    """The README status table must not double-count third-party code."""

    def test_readable_name(self):
        from update_readme import readable_name
        for symbol, name in {
            "?Execute@Script@@QAEXPAVReference@@@Z": "Script::Execute",
            "?UI_OpenMapMenu@@YAXXZ": "UI_OpenMapMenu",
            "??0MeshHolder@@QAE@PBD@Z": "MeshHolder::MeshHolder",
            "??1Stream@TES3@@UAE@XZ": "TES3::Stream::~Stream",
            "??_GKeyframeSequence@@QAEPAXI@Z": "??_GKeyframeSequence@@QAEPAXI@Z",
        }.items():
            self.assertEqual(readable_name(symbol), name)

    def test_largest_hand_written_is_from_the_recipe(self):
        import update_readme
        name, size = update_readme.stats()["largest_hand_written"]
        self.assertIn(f"up to the {size:,}-byte `{name}`;", update_readme.render())

    CATEGORIES = (
        "Game code hand-written",
        "Generated C++ wrappers",
        "Asm-matched thunks/routines",
        "Vendor MMX routines",
        "Third-party libraries (public source)",
        "D3DX8 support code (generated/asm)",
        "Static initialisers",
        "Exception cleanup",
        "NetImmerse hand-written",
    )
    NUMBER = re.compile(r"\*\*([\d,]+) functions, ([\d,]+) bytes")

    def _rows(self):
        import update_readme
        rows = {}
        for line in update_readme.render().splitlines():
            parts = line.split("|")
            if len(parts) < 4:
                continue
            label = parts[1].strip()
            m = self.NUMBER.search(parts[2])
            if m and label:
                rows[label] = (int(m.group(1).replace(",", "")), int(m.group(2).replace(",", "")))
        return rows

    def test_category_rows_sum_to_matched_total(self):
        rows = self._rows()
        for label in self.CATEGORIES:
            self.assertIn(label, rows, f"missing status row: {label}")
        categories = [label for label in rows if label in self.CATEGORIES or label == "Other/unclassified"]
        total = rows["Matched in total"]
        self.assertEqual((sum(rows[c][0] for c in categories), sum(rows[c][1] for c in categories)),
                         total, "top-level category rows do not sum to 'Matched in total'")

    def test_library_sub_rows_are_included_in_third_party_row(self):
        rows = self._rows()
        third = rows["Third-party libraries (public source)"]
        zlib = rows["↳ zlib 1.1.3"]
        jpeg = rows["↳ IJG libjpeg 6a (C)"]
        parts = [zlib, jpeg]
        if "↳ libpng 1.0.5" in rows:
            parts.append(rows["↳ libpng 1.0.5"])
        self.assertEqual((sum(p[0] for p in parts), sum(p[1] for p in parts)), third)

    def test_third_party_sources_are_not_hand_written(self):
        from progress import source_kind
        self.assertEqual(source_kind(0x00401000, "src/game/actor.cpp"), "hand-written")
        self.assertEqual(source_kind(0x0072a790, "src/game/actor.cpp", "??1A@@QAE@XZ$eh$0"), "eh-cleanup")
        self.assertEqual(source_kind(0x0068f029, "src/zlib/infblock.c"), "zlib")
        self.assertEqual(source_kind(0x006772a2, "src/libjpeg/jdapimin.c"), "libjpeg")
        self.assertEqual(source_kind(0x00692417, "src/libjpeg/vendor/miint.c"), "vendor")
        self.assertEqual(source_kind(0x006675ed, "src/d3dx/folded_getters.cpp"), "d3dx-support")
        self.assertEqual(source_kind(0x006675ed, "src/game/folded_getters.cpp"), "d3dx-support")
        self.assertEqual(source_kind(0x00438820, "src/ni/ni_point3.cpp"), "netimmerse")

    def test_no_region_function_is_counted_as_game_code(self):
        from mwtools.project import in_third_party_region, load_units
        from progress import source_kind
        game_kinds = {"hand-written", "generated", "asm-matched", "initialisers", "netimmerse"}
        for unit in load_units():
            for f in unit.functions:
                if in_third_party_region(f.address):
                    self.assertNotIn(source_kind(f.address, unit.source), game_kinds,
                                     f"{f.address:#x} in {unit.source}")


class VerifiedRunLabelTests(unittest.TestCase):
    """A verified run may only be called "main" if its commit is on origin/main."""

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        base = Path(self.tmp.name)
        self.repo = base / "work"
        subprocess.run(["git", "init", "-q", "--bare", "-b", "main", str(base / "origin.git")], check=True)
        subprocess.run(["git", "init", "-q", "-b", "main", str(self.repo)], check=True)
        self.git("remote", "add", "origin", str(base / "origin.git"))
        self.first = self.commit("first")
        self.git("push", "-q", "origin", "main")

    def tearDown(self):
        self.tmp.cleanup()

    def git(self, *args: str) -> str:
        return subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@example.com",
                               "-c", "commit.gpgsign=false", *args],
                              cwd=self.repo, check=True, capture_output=True, text=True).stdout.strip()

    def commit(self, message: str) -> str:
        self.git("commit", "-q", "--allow-empty", "-m", message)
        return self.git("rev-parse", "HEAD")

    def label(self, commit: str) -> str:
        from publish_results import source_label
        return source_label(commit, self.repo)

    def test_commits_on_origin_main(self):
        self.assertEqual(self.label(self.first), "main")

    def test_branch_commit_uses_branch_name(self):
        self.git("checkout", "-q", "-b", "feature")
        self.assertEqual(self.label(self.commit("work")), "feature")

    def test_unpushed_main_commit_is_not_main(self):
        self.assertEqual(self.label(self.commit("local only")), "unpushed-main")

    def test_unreachable_origin_is_not_main(self):
        self.git("remote", "set-url", "origin", str(self.repo / "missing"))
        self.git("checkout", "-q", "--detach")
        self.assertEqual(self.label(self.first), "detached")


@unittest.skipUnless(CLANG and os.environ.get("MW_IMAGE"), "set MW_IMAGE to run against Morrowind.exe")
class RealImageTests(unittest.TestCase):
    def test_image_is_accepted_and_indexed(self):
        from mwtools.pe import PEImage
        from mwtools.project import check_image, load_index
        img = PEImage(os.environ["MW_IMAGE"])
        check_image(img)
        index = load_index()
        self.assertGreater(len(index), 25000)
        self.assertIn(0x00401000, index)

    def test_roundtrip_first_function(self):
        """Rebuild the first function's bytes as an object (taken from the
        image at run time) and check the whole pipeline reports a match."""
        from mwtools.pe import PEImage
        from mwtools.project import load_index
        img = PEImage(os.environ["MW_IMAGE"])
        index = load_index()
        addr = 0x00401000
        code = img.read(addr, index[addr])
        asm = ".intel_syntax noprefix\n" + func("_f", ".byte " + ", ".join(hex(b) for b in code))
        with tempfile.TemporaryDirectory() as t:
            (Path(t) / "f.s").write_text(asm)
            subprocess.run([CLANG, "--target=i686-pc-windows-msvc", "-c", f"{t}/f.s", "-o", f"{t}/f.obj"],
                           check=True, capture_output=True)
            obj = CoffObject(f"{t}/f.obj")
            r = compare_function(img, obj, "_f", addr, Resolver([], {}, img.imports()), index)
        self.assertEqual(r.status, "match", r.message)


if __name__ == "__main__":
    unittest.main()
