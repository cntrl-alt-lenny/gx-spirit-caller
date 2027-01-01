"""Tests for tools/region_sync.py: packed file names, link constants, start-up functions, addresses in
names, headers and comments. Each works on a small tree or region that is made up here."""

from __future__ import annotations

import contextlib
import io
import struct
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "tools"))
sys.path.insert(0, str(Path(__file__).resolve().parent))

import check_references  # noqa: E402
import file_name_blocks  # noqa: E402
import region_sync as rs  # noqa: E402
from region_sync_objects import BASE, code, region, small_elf, start_up_elf  # noqa: E402


class SmallTree(unittest.TestCase):
    """A project on disk with a main module only."""

    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        for name in ("reference", "fake_match"):
            self.write(f"tools/{name}_baseline.txt", "")

    def write(self, path: str, text: str) -> None:
        (self.root / path).parent.mkdir(parents=True, exist_ok=True)
        (self.root / path).write_text(text, encoding="utf-8", newline="\n")

    def read(self, path: str) -> str:
        return (self.root / path).read_text(encoding="utf-8")

    def has(self, path: str) -> bool:
        return (self.root / path).is_file()


class TestNameBlocks(SmallTree):
    """Read loads gTable and gPath_a. The table points at the second of two packed names."""
    NAMES = b"/a.bin\0/bc.bin\0\0"
    LIST = "config/usa/file_name_blocks.txt"

    def setUp(self):
        super().setUp()
        self.write("include/game/a_file_names.h", '#define FILE_NAME(member, text) char member[sizeof(text)];\n'
                   'typedef struct {\n#include "game/a_names.inc"\n} FileNames;\n#undef FILE_NAME\n'
                   "extern FileNames gPath_a;\n")
        self.write("include/game/a_names.inc", 'FILE_NAME(a, "/a.bin")\nFILE_NAME(bc, "/bc.bin")\n')
        self.write("src/main/data/aFileNames.c", '#include "game/a_file_names.h"\nFileNames gPath_a = { NAMES };\n')
        self.write("src/main/data/gTable.c", '#include "game/a_file_names.h"\nItem gTable = { 5, gPath_a.bc };\n')
        self.region("eur", 0, {"src/main/data/aFileNames.c": (8, 24), "src/main/data/gTable.c": (24, 32)})
        self.write("config/eur/file_name_blocks.txt",
                   "# Blocks of names.\n\n# a_file_names.h: gTable\n0x02100008\t0x02100017\n")
        self.usa()

    def usa(self, names: bytes = NAMES, extra: dict | None = None) -> None:
        units = {"src/usa/main/data/gPath_a.c": (24, 31), "src/usa/main/data/gPath_bc.c": (31, 40),
                 "src/usa/main/data/gTable.c": (40, 48)}
        for path in units:
            self.write(path, f"int {Path(path).stem};\n")
        self.region("usa", 16, units | (extra or {}), names)

    def region(self, name: str, shift: int, units: dict, names: bytes = NAMES) -> None:
        read, first, table = BASE + shift, BASE + shift + 8, BASE + shift + 24
        config = f"config/{name}/arm9"
        self.write(f"{config}/symbols.txt", (f"Extra kind:function(arm,size=0x10) addr:0x{BASE:08x}\n" if shift else "")
                   + f"Read kind:function(arm,size=0x8) addr:0x{read:08x}\n"
                   f"gPath_a kind:data(any) addr:0x{first:08x}\ngPath_bc kind:data(any) addr:0x{first + 7:08x}\n"
                   f"gTable kind:data(any) addr:0x{table:08x}\n")
        self.write(f"{config}/relocs.txt", "".join(
            f"from:0x{at:08x} kind:load to:0x{to:08x} module:main\n"
            for at, to in ((read, table), (read + 4, first), (table + 4, first + 7))))
        self.write(f"{config}/delinks.txt",
                   f"    .text       start:0x{BASE:08x} end:0x{first:08x} kind:code align:32\n"
                   f"    .data       start:0x{first:08x} end:0x{table + 8:08x} kind:data align:32\n\n"
                   + "".join(f"{path}:\n    complete\n    {'.text' if b <= shift + 8 else '.data'}"
                             f" start:0x{BASE + a:08x} end:0x{BASE + b:08x}\n\n" for path, (a, b) in units.items()))
        self.write(f"extract/{name}/arm9_overlays/overlays.yaml", "")
        self.write(f"extract/{name}/arm9/arm9.yaml", f"base_address: {BASE}\n")
        (self.root / f"extract/{name}/arm9/arm9.bin").write_bytes(
            code(1, shift // 4) + struct.pack("<2I", table, first) + names + struct.pack("<2I", 5, first + 7))

    def plan(self, offset: int = 7, private: bool = False, second: tuple | None = None, **kw) -> dict:
        def compile_unit(root, shadow, version, path, text):
            built = shadow / (path + ".o")
            built.parent.mkdir(parents=True, exist_ok=True)
            built.write_bytes(
                small_elf(self.NAMES, "gPath_a", None, ".data", second, private) if "NAMES }" in text else
                small_elf(struct.pack("<2I", 5, 0), "gTable", ("gPath_a", offset), ".data") if "gPath_a.bc" in text
                else small_elf(bytes(4), "old", None, ".data"))
            return built

        with mock.patch.object(rs, "compile_unit", compile_unit):
            return rs.make_plan(self.root, "usa", set(), 1, **kw)

    def problems(self, plan: dict) -> dict[str, str]:
        return {p.source.rsplit("/", 1)[1]: p.problems[0] for p in plan["ports"] if p.problems}

    def test_the_names_and_their_table_go_over_with_a_list_of_the_regions_own(self):
        plan = self.plan()
        self.assertEqual(self.problems(plan), {})
        self.assertEqual({p.target for p in plan["good"]},
                         {"src/usa/main/data/aFileNames.c", "src/usa/main/data/gTable.c"})
        self.assertFalse(self.has(self.LIST))
        rs.write_plan(self.root, "usa", set(), plan)
        self.assertEqual(self.read(self.LIST), "# Blocks of names.\n\n# a_file_names.h: gTable\n0x02100018\t0x02100027\n")
        [block] = file_name_blocks.load(self.root, "usa").blocks
        self.assertEqual(block.owner, "src/usa/main/data/aFileNames.c")
        self.assertFalse(self.has("src/usa/main/data/gPath_a.c") or self.has("src/usa/main/data/gPath_bc.c"))
        # The header names a symbol, so the region gets it. The list of names does not: one copy serves all.
        self.assertIn('#include "game/a_names.inc"', self.read("src/usa/game/a_file_names.h"))
        self.assertFalse(self.has("src/usa/game/a_names.inc"))
        self.assertIn('#include "../../game/a_file_names.h"', self.read("src/usa/main/data/aFileNames.c"))

    def test_the_next_run_changes_nothing(self):
        rs.write_plan(self.root, "usa", set(), self.plan())
        before = {p: p.read_bytes() for p in self.root.rglob("*") if p.is_file()}
        plan = self.plan()
        self.assertEqual((self.problems(plan), len(plan["good"])), ({}, 2))
        rs.write_plan(self.root, "usa", set(), plan)
        self.assertEqual({p: p.read_bytes() for p in self.root.rglob("*") if p.is_file()}, before)

    def test_without_the_list_of_eur_a_table_needs_a_proven_object(self):
        (self.root / "config/eur/file_name_blocks.txt").unlink()
        plan = self.plan()
        self.assertIn("object gPath_a+0x7 is gPath_bc", self.problems(plan)["gTable.c"])
        self.assertEqual(plan["good"], [])
        self.assertIsNone(plan["name_blocks"])

    def test_other_names_in_the_region_refuse_both(self):
        self.usa(b"/a.bin\0/bd.bin\0\0")
        plan = self.plan()
        self.assertIn("words differ", self.problems(plan)["aFileNames.c"])
        self.assertIn("file names", self.problems(plan)["gTable.c"])
        self.assertEqual((plan["good"], plan["name_blocks"]), ([], None))

    def test_the_strict_reader_has_the_last_word(self):
        self.usa(b"/a.bin\0/b .bin\0\0")          # a space is in no file name
        with mock.patch.object(self, "NAMES", b"/a.bin\0/b .bin\0\0"):
            plan = self.plan()
        self.assertIn("which is no file name", self.problems(plan)["gTable.c"])
        self.assertEqual((plan["good"], plan["name_blocks"]), ([], None))

    def test_only_the_start_of_a_name_is_accepted(self):
        for offset in (6, 8, 0):
            self.assertIn("gTable.c", self.problems(self.plan(offset)), offset)

    def test_two_objects_are_no_block(self):
        plan = self.plan(second=("gPath_bc", 7))
        self.assertIn("does not define all of it as one object", self.problems(plan)["gTable.c"])
        self.assertIsNone(plan["name_blocks"])

    def test_a_private_struct_is_no_block(self):
        plan = self.plan(private=True)
        self.assertEqual(plan["good"], [])
        self.assertIsNone(plan["name_blocks"])

    def test_code_may_not_use_a_block(self):
        port = rs.Port("a.c", "main", 8, "b.c", {".text": (BASE, BASE + 8)})
        usa = region("usa", [("Use", 0, code(1))], [(BASE + 4, "load", BASE + 15)],
                     [("gPath_a", BASE + 8), ("gPath_bc", BASE + 15)])
        built = self.root / "use.o"
        built.write_bytes(small_elf(code(1), "Use", ("gPath_a", 7)))
        problems = rs.differences(usa, [], "main", port.ranges, built, [(BASE + 8, BASE + 23)])
        self.assertIn("object gPath_a+0x7 is gPath_bc", problems)

    def test_a_reader_that_stays_keeps_the_old_files(self):
        self.write("src/usa/main/extra.s", "    .word gPath_bc\n")
        self.usa(extra={"src/usa/main/extra.s": (0, 16)})
        plan = self.plan()
        self.assertIn("nobody would define gPath_bc", self.problems(plan)["aFileNames.c"])
        self.assertIn("file names", self.problems(plan)["gTable.c"])
        self.assertEqual((plan["good"], plan["name_blocks"]), ([], None))

    def test_a_list_that_the_region_has_keeps_its_lines(self):
        rs.write_plan(self.root, "usa", set(), self.plan())
        own = "# our own words\n0x02100018\t0x02100027\n"
        self.write(self.LIST, own)
        plan = self.plan()
        self.assertEqual(self.problems(plan), {})
        rs.write_plan(self.root, "usa", set(), plan)
        self.assertEqual(self.read(self.LIST), own)


class TestGapBeforeTheNextFile(SmallTree):
    """A file of 6 bytes in an entry of 16: the next file starts on a border of 16."""
    RANGES = {".data": (BASE + 32, BASE + 48)}

    def problems(self, last: bytes = bytes(10), labels=()) -> list[str]:
        usa = region("usa", [("gNames", 32, b"/a.bin" + last)], extra=labels)
        built = self.root / "names.o"
        built.write_bytes(small_elf(b"/a.bin", "gNames", None, ".data"))
        return rs.differences(usa, [], "main", self.RANGES, built)

    def test_only_zeroes_without_a_label_can_be_the_gap(self):
        self.assertEqual(self.problems(), [])
        self.assertEqual(self.problems(bytes(9) + b"\1"), [".data: 1 words differ"])
        self.assertEqual(self.problems(labels=[("gNext", BASE + 40)]), [".data has 0x6 bytes, the original 0x10"])

    def test_the_next_file_must_start_on_the_border(self):
        def after(start: int, aligned: int) -> list[str]:
            names = rs.Port("a.c", "main", 0, "a.c", self.RANGES, ends={".data": BASE + 38})
            rs.check_gaps([names, rs.Port("b.c", "main", 0, "b.c", {".data": (start, start + 4)}, aligned={".data": aligned})])
            return names.problems

        self.assertEqual(after(BASE + 48, 16), [])
        for start, aligned in ((BASE + 48, 4), (BASE + 48, 32), (BASE + 64, 16)):
            self.assertIn("does not start", after(start, aligned)[0])


class TestLinkConstants(SmallTree):
    def problems(self, word: int, target="GAME_IRQ_STACK_SIZE", name="Use") -> list[str]:
        usa = region("usa", [(name, 0, struct.pack("<2I", 1, word))])
        built = self.root / "use.o"
        built.write_bytes(small_elf(struct.pack("<2I", 1, 0), name, target))
        with mock.patch.object(check_references, "LINK_CONSTANT_SITES",
                               frozenset({("Use", 4, "GAME_IRQ_STACK_SIZE")})):
            return rs.differences(usa, [], "main", {".text": (BASE, BASE + 8)}, built)

    def test_a_listed_word_with_the_value_of_the_constant_is_accepted(self):
        self.assertEqual(self.problems(0x400), [])

    def test_another_value_name_offset_or_function_is_refused(self):
        for args in ((0x404,), (0x400, "GAME_MAIN_STACK_SIZE"), (0x400, ("GAME_IRQ_STACK_SIZE", 4)),
                     (0x400, "GAME_IRQ_STACK_SIZE", "Other")):
            with self.subTest(args):
                self.assertIn(".text+0x4: extra reference to", " ".join(self.problems(*args)))


class TestStartUpFunction(SmallTree):
    """EUR has Draw and the start-up function in one C++ file, the region only Draw, in C."""

    def region(self, name: str, shift: int, sinit: str, unit: str) -> None:
        draw, init, ctor = (BASE + shift + i for i in (0, 8, 16))
        config = f"config/{name}/arm9"
        self.write(unit, "void Draw() {}\n")
        self.write(f"{config}/symbols.txt", (f"Extra kind:function(arm,size=0x10) addr:0x{BASE:08x}\n" if shift else "")
                   + f"Draw kind:function(arm,size=0x8) addr:0x{draw:08x}\n"
                   f"__sinit_{sinit} kind:function(arm,size=0x8) addr:0x{init:08x}{'' if shift else ' local'}\n"
                   f".p__sinit_{sinit} kind:data(word) addr:0x{ctor:08x}{'' if shift else ' local'}\n")
        self.write(f"{config}/relocs.txt", f"from:0x{ctor:08x} kind:load to:0x{init:08x} module:main\n")
        sections = [(".text", BASE, init, "code"), (".init", init, ctor, "code"), (".ctor", ctor, ctor + 4, "rodata")]
        self.write(f"{config}/delinks.txt", "".join(
            f"    {s} start:0x{a:08x} end:0x{b:08x} kind:{kind} align:4\n" for s, a, b, kind in sections)
            + f"\n{unit}:\n    complete\n    .text start:0x{draw:08x} end:0x{init:08x}\n"
            + ("" if shift else "".join(f"    {s} start:0x{a:08x} end:0x{b:08x}\n" for s, a, b, _ in sections[1:])))
        self.write(f"extract/{name}/arm9_overlays/overlays.yaml", "")
        self.write(f"extract/{name}/arm9/arm9.yaml", f"base_address: {BASE}\n")
        (self.root / f"extract/{name}/arm9/arm9.bin").write_bytes(
            code(1, shift // 4) + code(40) + code(50) + struct.pack("<I", init))

    def plan(self, sinit: str = "02100018", **elf) -> dict:
        self.region("eur", 0, "grid.cpp", "src/main/grid.cpp")
        self.region("usa", 16, sinit, "src/usa/main/Draw.c")

        def compile_unit(root, shadow, version, path, text):
            built = shadow / "a.o"
            shadow.mkdir(exist_ok=True)
            built.write_bytes(start_up_elf(**({"file": "grid.cpp", "draw": code(40), "init": code(50)} | elf)))
            return built

        with mock.patch.object(rs, "compile_unit", compile_unit):
            return rs.make_plan(self.root, "usa", set(), 1)

    def test_a_file_without_the_names_of_the_compiler_is_refused(self):
        for elf in ({"file": "wrong.cpp"}, {"pointer": "wrong.cpp"}, {"info": (1, 1)}, {"info": (2, 2)},
                    {"info": (0x12, 1)}, {"at": 4}):
            with self.subTest(elf):
                plan = self.plan(**elf)
                self.assertEqual((plan["good"], plan["started"]), ([], {}))
                self.assertRegex(plan["ports"][0].problems[0], "no start-up name|defines __sinit_grid.cpp")

    def two_modules(self) -> tuple[dict, str, str]:
        """main and ov001 each have a start-up function with the same local name; only main's file is ported."""
        usa = region("usa", [("__sinit_old.cpp", 0, code(1))], extra=[(".p__sinit_old.cpp", BASE + 8)])
        usa.symbol_at |= {("ov001", 0x021A0000): "__sinit_old.cpp", ("ov001", 0x021A0008): ".p__sinit_old.cpp"}
        text = ("__sinit_old.cpp kind:function(arm,size=0x8) addr:0x{:08x} local\n"
                ".p__sinit_old.cpp kind:data(word) addr:0x{:08x} local\n")
        main, other = text.format(BASE, BASE + 8), text.format(0x021A0000, 0x021A0008)
        self.write("config/usa/arm9/symbols.txt", main)
        self.write("config/usa/arm9/overlays/ov001/symbols.txt", other)
        ranges = {".init": (BASE, BASE + 8), ".ctor": (BASE + 8, BASE + 12)}
        started = rs.start_up_names([rs.Port("a", "main", 8, "src/usa/main/new.cpp", ranges)], usa)
        return ({"good": [], "stays": [], "headers": {}, "renames": {}, "names": None, "dropped": [], "started": started},
                main, other)

    def test_a_name_changes_only_in_the_module_of_its_file(self):
        plan, main, other = self.two_modules()
        rs.write_plan(self.root, "usa", {"main"}, plan)
        self.assertEqual(self.read("config/usa/arm9/symbols.txt"), main.replace("old", "new"))
        self.assertEqual(self.read("config/usa/arm9/overlays/ov001/symbols.txt"), other)

    def test_a_name_that_is_not_where_it_should_be_stops_the_run(self):
        plan, main, _other = self.two_modules()
        self.write("config/usa/arm9/symbols.txt", main.replace(f"{BASE:08x}", f"{BASE + 4:08x}"))
        before = self.read("config/usa/arm9/symbols.txt")
        with self.assertRaisesRegex(ValueError, "__sinit_old.cpp"):
            rs.write_plan(self.root, "usa", set(), plan)
        self.assertEqual(self.read("config/usa/arm9/symbols.txt"), before)

    def test_the_evidence_follows_the_whole_name_of_its_module(self):
        objects = "config/usa/proven_objects.txt"
        text = ("# {} registers one.\nmain\tgrid\t0x1\t0x2\tthe pointer .p{} leads to {}.\n"
                "overlay(1)\tlist\t0x1\t0x2\t{} registers it\n")
        old, new = "__sinit_old.cpp", "__sinit_new.cpp"
        plan, _main, _other = self.two_modules()
        self.write(objects, text.format(old, old, old, old))
        rs.write_plan(self.root, "usa", set(), plan)
        self.assertEqual(self.read(objects), text.format(old, new, new, old))       # the first could mean either
        plan, _main, other = self.two_modules()
        self.write("config/usa/arm9/overlays/ov001/symbols.txt", other.replace("old", "own"))
        self.write(objects, text.format(old, old, old, old))
        rs.write_plan(self.root, "usa", set(), plan)
        self.assertEqual(self.read(objects), text.format(new, new, new, new))

    def test_a_right_name_becomes_local_too(self):
        plan = self.plan(sinit="grid.cpp")
        self.assertEqual(len(plan["good"]), 1)
        rs.write_plan(self.root, "usa", set(), plan)
        symbols = self.read("config/usa/arm9/symbols.txt")
        self.assertIn("\n__sinit_grid.cpp kind:function(arm,size=0x8) addr:0x02100018 local\n", symbols)
        self.assertIn("\n.p__sinit_grid.cpp kind:data(word) addr:0x02100020 local\n", symbols)

    def test_a_module_without_its_symbols_stops_the_run(self):
        plan, _main, _other = self.two_modules()
        (self.root / "config/usa/arm9/symbols.txt").unlink()
        with self.assertRaisesRegex(ValueError, "main"):
            rs.write_plan(self.root, "usa", set(), plan)

    def test_only_a_whole_name_with_one_meaning_changes_in_the_evidence(self):
        def evidence(old: str, *new: str) -> str:
            started = {("main", BASE + i, old): name for i, name in enumerate(new)}
            return rs.renamed_evidence(f"main\t{old} runs legacy\n", {"legacy": "Draw"}, started,
                                       {"main": f"{old} kind:x\n" * len(new)})

        for old, new, right in (("__sinit_old.cpp", ("__sinit_new.cpp", "__sinit_list.cpp"), "__sinit_old.cpp"),
                                ("__sinit_old.legacy.cpp", ("__sinit_new.cpp",), "__sinit_new.cpp"),
                                ("__sinit_old-file.cpp", ("__sinit_new.cpp",), "__sinit_new.cpp")):
            with self.subTest(old):
                self.assertEqual(evidence(old, *new), f"main\t{right} runs Draw\n")

    def test_the_region_calls_it_after_its_file_as_the_compiler_does(self):
        plan = self.plan()
        self.assertEqual([p.problems for p in plan["ports"]], [[]])
        self.assertEqual([p.target for p in plan["good"]], ["src/usa/main/grid.cpp"])
        self.write("config/usa/proven_objects.txt", "main\tgrid\t0x1\t0x2\t__sinit_02100018 registers it\n")
        rs.write_plan(self.root, "usa", set(), plan)
        symbols = self.read("config/usa/arm9/symbols.txt")
        self.assertIn("\n__sinit_grid.cpp kind:function(arm,size=0x8) addr:0x02100018 local\n", symbols)
        self.assertIn("\n.p__sinit_grid.cpp kind:data(word) addr:0x02100020 local\n", symbols)
        self.assertIn("\t__sinit_grid.cpp registers it", self.read("config/usa/proven_objects.txt"))
        self.assertIn("src/usa/main/grid.cpp:\n    complete\n    .text start:0x02100010 end:0x02100018\n"
                      "    .init start:0x02100018 end:0x02100020\n    .ctor start:0x02100020 end:0x02100024\n",
                      self.read("config/usa/arm9/delinks.txt"))

    def test_only_a_c_plus_plus_file_with_both_sections_names_them(self):
        usa = region("usa", [("__sinit_02100000", 0, code(1))], extra=[(".p__sinit_02100000", BASE + 8)])
        both = {".init": (BASE, BASE + 8), ".ctor": (BASE + 8, BASE + 12)}
        for target, ranges, count in (("src/usa/main/a.cpp", both, 2), ("src/usa/main/a.c", both, 0),
                                      ("src/usa/main/a.cpp", {".init": (BASE, BASE + 8)}, 0)):
            found = rs.start_up_names([rs.Port("a", "main", 8, target, ranges)], usa)
            self.assertEqual(len(found), count, (target, ranges))


def two_regions() -> rs.Names:
    """The first function lies 0x10 further on in the region, the second is not there."""
    names = rs.Names(region("eur", [("Read", 0, code(1)), ("Lost", 0, code(9))]),
                     region("usa", [("Read", 16, code(1))]), {("main", BASE): ("main", BASE + 16)})
    names.eur.sections["main"] = {".text": (BASE, BASE + 0x1000)}
    return names


class TestAddresses(SmallTree):
    def text(self, source: str, near=(), **kw) -> tuple[str, list[str]]:
        return rs.translate(source, two_regions(), "main", set(), near=near, **kw)

    def test_words_that_are_no_symbols_get_the_address_of_the_region(self):
        for word in ("Handler_{}", "key_{}_t", "Data{}", "ReadA{}"):
            for header in (True, False):
                line = f"typedef int {word}; extern {word} a;\n"
                self.assertEqual(self.text(line.format("02100000", "02100000"), header=header),
                                 (line.format("02100010", "02100010"), []))

    def test_every_address_in_a_name_needs_a_place(self):
        self.assertEqual(self.text("static int Data02100000_02100000;\n"), ("static int Data02100010_02100010;\n", []))
        for word in ("Data02100000_02100008", "Data02100008_02100000", "Data02100008data_02100000", "Data_0210000C"):
            with self.subTest(word):
                self.assertEqual(self.text(f"static int {word};\n")[1], [word])
        self.assertEqual(rs.translate_comment("/* See Data02100000_02100008. */", two_regions(), "main"),
                         "/* See Data02100000_02100008 (in EUR). */")

    def test_an_overlay_in_a_name_is_the_only_place_to_look(self):
        """Overlays share addresses: here ov002, ov003 and ov004 all lie at 021a0000."""
        names = rs.Names(region("eur", []), region("usa", []), {("ov002", 0x021A0004): ("ov002", 0x021A4004)})
        names.eur.sections = {"main": {}} | {f"ov00{i}": {".data": (0x021A0000, 0x021A0010)} for i in (2, 3, 4)}
        names.other.symbol_at |= {("ov002", 0x021A4004): "gRight", ("ov003", 0x021A4004): "gWrong"}
        near = [(0x021A0000, 0x021A0010, 0x021A1000)]
        for word, module, ranges, new in (
                ("field_ov002_021a0004", "ov003", near, "field_ov002_021a4004"),
                ("field_OV002_021a0004", "ov003", near, "field_OV002_021a4004"),
                ("field_ov002_021a0004", "ov003", (), "field_ov002_021a4004"),
                ("field_ov003_021a0004", "ov003", near, "field_ov003_021a1004"),
                ("field_021a0004", "ov003", near, "field_021a1004"),
                ("data_ov002_021a0004", "ov003", near, "gRight"),
                ("field_ov004_021a0004", "ov003", near, None), ("field_ov003_021a0004", "ov003", (), None),
                ("field_021a0004", "ov003", (), None),              # its own overlay has no twin for it
                ("field_021a0004", "main", (), None)):              # any of the three
            with self.subTest(word, module=module, near=bool(ranges)):
                text, unknown = rs.translate(f"static int {word};\n", names, module, set(), near=ranges)
                self.assertEqual((text, unknown) if new else unknown, (f"static int {new};\n", []) if new else [word])

    def test_a_comparison_is_no_include(self):
        self.assertEqual(self.text("int f(void) { return to_include < Lost() && end > 0; }\n")[1], ["Lost"])
        self.assertEqual(self.text("int f() { return include<Lost>(); }\n")[1], ["Lost"])

    def test_a_field_behind_a_constant_pointer_is_that_of_its_record(self):
        old = "typedef struct { int count; } T;\ntypedef struct { int count, size; } U;\n"
        source = "int f(T *p) { return p->count; }\nint g(U *const p) { return p->count; }\n"
        self.assertEqual(rs.follow_members(source, old, old.replace("count; } T", "size; } T")), source)

    def test_a_field_behind_the_second_name_of_a_declaration_is_left_alone(self):
        old = "typedef struct { int count; } T;\ntypedef struct { int count, size; } U;\ntypedef U *UPtr;\n"
        new = old.replace("count; } T", "size; } T")
        for first in ("U *a = q, *p = a;", "U *a = h(q, 1), *p = a;", "U a = {1, 2}, *p = &a;", "U a = (U){1, 2}, *p = &a;", "UPtr p = q;",
                      "U a[2] = {{1, 2}, {3, 4}}, *p = a;"):
            source = f"int f(T *const p) {{ return p->count; }}\nint g(U *q) {{ {first} return p->count; }}\n"
            self.assertEqual(rs.follow_members(source, old, new), source)
        source = "int f(U *q, T *p) { return p->count + q->count; }\n"      # a parameter has a type of its own
        self.assertEqual(rs.follow_members(source, old, new), source.replace("p->count", "p->size"))

    def test_the_path_of_an_include_keeps_its_name(self):
        for line in ("#include <game/HUD.h>", "#  include\t<game//HUD.h>", "#\tinclude<game/HUD.h>"):
            self.assertEqual(rs.substitute(line + "\nHUD(); // HUD\n", {"HUD": "Draw"}), line + "\nDraw(); // Draw\n")
            self.assertEqual(rs.european_includes({"a.c": line + "\n"}, {"game/HUD.h"}), ["a.c: game/HUD.h"])

    def test_a_character_of_four_parts_keeps_its_bytes(self):
        for tag in (r"'ID \0'", r"'ID \x00'", r"'ID \000'", r"'ID\t\n'"):
            self.assertEqual(rs.substitute(f"int tag = {tag}; ID();", {"ID": "Draw"}), f"int tag = {tag}; Draw();")

    def test_a_place_inside_the_file_counts_from_its_start(self):
        near = [(BASE + 0x100, BASE + 0x140, BASE + 0x200)]
        self.assertEqual(self.text("int data_02100108[2] = { 1 };\n", near), ("int data_02100208[2] = { 1 };\n", []))
        self.assertEqual(self.text("int data_02100140[2];\n", near)[1], ["data_02100140"])

    def test_the_label_that_the_region_has_there_is_taken(self):
        names = two_regions()
        names.other.symbol_at["main", BASE + 0x208] = "gTable"
        near = [(BASE + 0x100, BASE + 0x140, BASE + 0x200)]
        self.assertEqual(rs.translate("int data_02100108; T02100108 b;", names, "main", set(), near=near)[0],
                         "int gTable; T02100208 b;")

    def test_an_address_without_a_twin_is_told_and_a_plain_number_is_none(self):
        for header in (True, False):
            line = "typedef int Handler_02100008;\nextern Handler_02100008 a;\n"
            self.assertEqual(self.text(line, header=header), (line, ["Handler_02100008"]))
        same = 'int mode_01234567, m02ffffff, x_021000; char *s = "data_02100008";\n'
        self.assertEqual(self.text(same), (same, []))
        # A declaration that nobody uses goes, as before.
        self.assertEqual(self.text("extern int func_02100008(void);\nint f;\n"), ("int f;\n", []))

    def test_a_file_name_never_keeps_the_european_address(self):
        names = two_regions()
        place = {".data": (BASE + 0x200, BASE + 0x208)}
        for stem, new in (("Data_02100000", "Data_02100010"), ("data_02100104", "data_02100204"), ("table", "table")):
            source = f"src/main/{stem}.c"
            names.eur.units[source] = ("main", {".data": (BASE + 0x100, BASE + 0x108)})
            self.assertEqual(rs.target_path(source, names.other, names, "main", {}, None, place), f"src/usa/main/{new}.c")
        source = "src/main/data_02100300.c"
        names.eur.units[source] = ("main", {".data": (BASE, BASE + 8)})
        names.other.sections["main"][".data"] = (BASE, BASE + 0x1000)
        self.write(source, "int a;\n")
        port = rs.plan_unit(self.root, source, names, {}, {}, {}, {}, set())
        self.assertEqual(port.problems, ["unknown names data_02100300 (the file's own)"])

    def test_a_file_that_stays_follows_the_new_name_of_a_type(self):
        old, new = "typedef int T02100000;\n", "typedef int T02100010;\n"
        text = "T02100000 a; T02100008 b;\n"
        self.assertEqual(rs.follow_types(text, old + "typedef int T02100008;\n", new, two_regions(), "main"),
                         "T02100010 a; T02100008 b;\n")
        for before, after in (("", new), (old, old + new), (old, "")):      # its own word, still there, nowhere
            self.assertEqual(rs.follow_types(text, before, after, two_regions(), "main"), text)


class TestRenamedFields(unittest.TestCase):
    OLD = "typedef struct List {\n    int first, unk4; /* a copy */\n} List;\nextern List gList;\n"

    def test_a_file_that_stays_takes_the_new_field_of_the_same_record(self):
        text = "int f(List *p, Item *q) { p->unk4 = gList.unk4 + q->unk4; /* p->unk4 */ return p->first; }\n"
        self.assertEqual(rs.follow_members(text, self.OLD, self.OLD.replace("unk4", "last")),
                         "int f(List *p, Item *q) { p->last = gList.last + q->unk4; /* p->unk4 */ return p->first; }\n")

    def test_another_layout_or_name_changes_nothing(self):
        text = "int f(List *p) { return p->unk4; }\n"
        for new in (self.OLD, self.OLD.replace("unk4", "a, last"), self.OLD.replace("unk4", "last[2]"),
                    self.OLD.replace("List", "Other").replace("unk4", "last")):
            self.assertEqual(rs.follow_members(text, self.OLD, new), text)

    def test_a_variable_that_has_two_types_is_left_alone(self):
        old = "typedef struct {\n    int count;\n} T;\ntypedef struct {\n    int size, %s;\n} U;\n"
        text = "int f(T a) { return a.count; }\nint g(U a) { return a.%s; }\n"
        for field, renamed in (("count", False), ("other", True)):
            before = text % field
            self.assertEqual(rs.follow_members(before, old % field, (old % field).replace("int count;\n} T", "int size;\n} T")),
                             before.replace("a.count", "a.size") if renamed else before)
        # Also if the file itself has the other record.
        first, second = (old % "count").split("typedef")[1:]
        source = "typedef" + second + text % "count"
        self.assertEqual(rs.follow_members(source, "typedef" + first, "typedef" + first.replace("count", "size")), source)


class TestOwnHeaders(SmallTree):
    MARK = "/* region_sync: this region's own header */\n"

    def setUp(self):
        super().setUp()
        self.names = two_regions()

    def headers(self) -> tuple[set[str], dict[str, str]]:
        self.names.elsewhere = rs.own_headers_elsewhere(self.root, "usa")
        own = rs.own_game_headers(self.root, self.names.eur, "usa")
        self.write("config/eur/proven_objects.txt", "")
        with mock.patch.object(rs.proven_objects, "load", return_value=[]):
            return own, rs.region_headers(self.root, self.names, own)[0]

    def test_a_header_that_the_region_has_is_reached_even_if_it_names_no_symbol(self):
        self.write("include/game/user.h", "struct User { int id; };\n")
        self.write("include/game/save.h", '#include "user.h"\n#include "game/types.h"\n')
        self.write("include/game/types.h", "typedef int s32;\n")
        self.write("src/usa/game/user.h", "struct User;\n")
        own, headers = self.headers()
        self.assertEqual(own, {"game/user.h", "game/save.h"})
        self.assertEqual(headers["src/usa/game/user.h"], "struct User { int id; };\n")
        self.assertEqual(headers["src/usa/game/save.h"], '#include "user.h"\n#include "game/types.h"\n')
        source = '#include "game/user.h"\n#include "game/types.h"\nint a;\n'
        right = source.replace('"game/user', '"../game/user')
        self.assertEqual(rs.translate(source, self.names, "main", own)[0], right)
        self.assertEqual(rs.translate(source.replace('"game/user.h"', "<game/user.h>"), self.names, "main", own)[0], right)

    def test_an_own_header_in_another_folder_gets_no_second_copy(self):
        self.write("include/game/task.h", '#include "node.h"\nextern int Read(void);\n')
        self.write("include/game/node.h", "extern int *Read(int);\n")
        self.write("src/overlay004/task.h", '#include "game/task.h"\n')
        self.write("src/usa/overlay004/task.h", self.MARK)
        own, headers = self.headers()
        self.assertNotIn("src/usa/game/task.h", headers)
        # Never written, but this is what the region's file is compared with.
        self.assertEqual(headers["src/usa/overlay004/task.h"], '#include "../game/node.h"\nextern int Read(void);\n')
        self.assertEqual(rs.translate('#include "game/task.h"\nint a;\n', self.names, "main", own)[0],
                         '#include "../overlay004/task.h"\nint a;\n')

    def test_a_path_from_the_same_folder_leads_to_the_other_folder_too(self):
        self.write("include/game/user.h", "struct User { int id; };\n")
        self.write("include/game/save.h", '#include "./user.h"\n')
        self.write("src/usa/overlay004/user.h", self.MARK)
        self.assertEqual(self.headers()[1]["src/usa/game/save.h"], '#include "../overlay004/user.h"\n')

    def test_the_folder_says_whose_header_it_is(self):
        self.names.map["ov002", 0x021A0004] = ("ov002", 0x021A4004)
        self.names.map["ov003", 0x021A0004] = ("ov003", 0x021A1004)
        self.names.eur.sections |= {f"ov00{i}": {".data": (0x021A0000, 0x021A0010)} for i in (2, 3)}
        self.write("src/overlay002/item.h", "typedef int Data_021a0004;\n")
        self.assertEqual(self.headers()[1]["src/usa/overlay002/item.h"], "typedef int Data_021a4004;\n")

    def test_a_header_with_capitals_is_found(self):
        own, text = {"game/Hud.h"}, '#include "game/Hud.h"\n'
        self.assertEqual(rs.european_includes({"src/usa/main/a.c": text}, own), ["src/usa/main/a.c: game/Hud.h"])
        self.assertEqual(rs.reach_own(text, own, self.names, 1), '#include "../game/Hud.h"\n')

    def test_only_the_marked_header_of_another_folder_counts(self):
        self.write("include/game/task.h", "extern int Read(void);\n")
        self.write("src/usa/overlay004/task.h", '#include "../game/task.h"\n')
        self.assertIn("src/usa/game/task.h", self.headers()[1])

    def test_an_include_that_still_reaches_europe_is_found(self):
        files = {"src/usa/main/a.c": '#include "game/user.h"\n', "src/usa/main/b.c": '#include "../game/user.h"\n',
                 "src/usa/main/c.c": '/* #include "game/user.h" */\n#include <game/types.h>\n',
                 "src/usa/main/d.c": "#include <game/user.h>\n"}
        self.assertEqual(rs.european_includes(files, {"game/user.h"}),
                         ["src/usa/main/a.c: game/user.h", "src/usa/main/d.c: game/user.h"])

    SPELLINGS = ("<game/./user.h>", '"game//user.h"', '"./game/user.h"', '"game/../game/user.h"', '"game\\user.h"',
                 '"Game/User.h"', '"../../../include/game/user.h"', '"../game/../../../include/game/user.h"')

    def test_another_spelling_of_the_path_is_the_same_header(self):
        for name in self.SPELLINGS:
            with self.subTest(name):
                text = f"#include {name}\nint a;\n"
                self.assertEqual(len(rs.european_includes({"src/usa/main/a.c": text}, {"game/user.h"})), 1)
                self.assertEqual(rs.reach_own(text, {"game/user.h"}, self.names, 1), '#include "../game/user.h"\nint a;\n')
        for name in ('"../game/user.h"', '"../../usa/game/user.h"', '"game/user.hpp"', '"user.h"'):
            text = f"#include {name}\n"
            self.assertEqual(rs.european_includes({"src/usa/main/a.c": text}, {"game/user.h"}), [])
            self.assertEqual(rs.reach_own(text, {"game/user.h"}, self.names, 1), text)

    def test_an_include_through_a_macro_is_refused(self):
        for text, count in (("#define USER <game/user.h>\n#include USER\n", 1), ("/*\n#include USER\n*/\n", 0),
                            ("#define USER <game/user.h>\n/* local */ #include USER\n", 1),
                            ('#include /* own */ "../game/user.h"\n#include \\\n"../game/user.h"\n', 0)):
            self.assertEqual(len(rs.european_includes({"src/usa/main/a.c": text}, {"game/user.h"})), count, text)

    def test_a_header_that_includes_an_own_one_in_another_spelling_is_own_too(self):
        self.write("include/game/user.h", "struct User { int id; };\n")
        self.write("src/usa/game/user.h", "struct User;\n")
        names = ('"./user.h"', '"../game/user.h"', '"game/./user.h"', "<game//user.h>")
        for i, name in enumerate(names):
            self.write(f"include/game/save{i}.h", f"#include {name}\n")
        self.assertEqual(self.headers()[0], {"game/user.h", *(f"game/save{i}.h" for i in range(len(names)))})


class TestHeadersOfAWholeRun(SmallTree):
    """EUR and the region have one function each. The region keeps its own source and an own header."""

    def setUp(self):
        super().setUp()
        self.write("include/game/user.h", "struct User { int id; };\n")
        self.write("src/usa/game/user.h", "struct User;\n")
        self.write("src/usa/game/session.h", TestOwnHeaders.MARK + '#include "game/user.h"\n#include "game/types.h"\n')
        self.write("include/game/types.h", "typedef int s32;\n")
        self.write("src/main/Read.c", '#include "game/user.h"\nint Read(void) { return 1; }\n')
        self.write("src/usa/main/Keep.c", '#include "game/user.h"\n#include "../game/session.h"\nint Keep;\n')
        for name, function, unit, seed in (("eur", "Read", "src/main/Read.c", 1), ("usa", "Keep", "src/usa/main/Keep.c", 77)):
            config = f"config/{name}/arm9"
            self.write(f"{config}/symbols.txt", f"{function} kind:function(arm,size=0x8) addr:0x{BASE:08x}\n")
            self.write(f"{config}/relocs.txt", "")
            self.write(f"{config}/delinks.txt", f"    .text start:0x{BASE:08x} end:0x{BASE + 8:08x} kind:code align:4\n\n"
                       f"{unit}:\n    complete\n    .text start:0x{BASE:08x} end:0x{BASE + 8:08x}\n")
            self.write(f"extract/{name}/arm9_overlays/overlays.yaml", "")
            self.write(f"extract/{name}/arm9/arm9.yaml", f"base_address: {BASE}\n")
            (self.root / f"extract/{name}/arm9/arm9.bin").write_bytes(code(seed))

    def plan(self) -> dict:
        def compile_unit(root, shadow, version, path, text):
            built = shadow / (path + ".o")
            built.parent.mkdir(parents=True, exist_ok=True)
            built.write_bytes(small_elf(code(77), "Keep", None))
            return built

        with mock.patch.object(rs, "compile_unit", compile_unit):
            return rs.make_plan(self.root, "usa", set(), 1)

    def test_only_the_include_line_of_what_stays_is_mended(self):
        plan = self.plan()
        self.assertEqual([p.problems for p in plan["stays"]], [[]])
        self.assertEqual(plan["european"], [])
        self.assertIn("src/usa/game/user.h", plan["copies"])
        rs.write_plan(self.root, "usa", set(), plan)
        self.assertEqual(self.read("src/usa/main/Keep.c"),
                         '#include "../game/user.h"\n#include "../game/session.h"\nint Keep;\n')
        self.assertEqual(self.read("src/usa/game/session.h"),
                         TestOwnHeaders.MARK + '#include "../game/user.h"\n#include "game/types.h"\n')
        self.assertEqual(self.read("src/usa/game/user.h"), "struct User { int id; };\n")

    def refused(self) -> str:
        """The run with --write writes nothing and returns 1; what it prints."""
        plan = self.plan()
        with mock.patch.object(rs, "make_plan", return_value=plan), mock.patch.object(rs, "write_plan") as write:
            with contextlib.redirect_stdout(io.StringIO()) as output:
                self.assertEqual(rs.main(["--version", "usa", "--write"]), 1)
        write.assert_not_called()
        return output.getvalue()

    def test_another_spelling_is_mended_too(self):
        self.write("src/usa/main/Keep.c", "#include <game/./user.h>\nint Keep;\n")
        plan = self.plan()
        self.assertEqual(plan["european"], [])
        rs.write_plan(self.root, "usa", set(), plan)
        self.assertEqual(self.read("src/usa/main/Keep.c"), '#include "../game/user.h"\nint Keep;\n')

    def test_a_header_of_the_region_that_cannot_be_mended_stops_the_run(self):
        self.write("src/usa/game/session.h", TestOwnHeaders.MARK + '#include \\\n"game/user.h"\n')
        self.assertIn("src/usa/game/session.h: game/user.h still reaches the European header", self.refused())

    def test_an_unknown_name_in_a_header_stops_the_run(self):
        self.write("include/game/user.h", "struct User { int id; };\ntypedef int Handler_02100004;\n")
        output = self.refused()
        self.assertIn("unknown name in src/usa/game/user.h: Handler_02100004", output)
        self.assertIn("nothing written", output)

    def test_a_shared_header_is_looked_at_too(self):
        for text, why in (('#include \\\n"game/user.h"\n', "src/usa/game/types.h: game/user.h still reaches"),
                          ('#define USER "game/user.h"\n#include USER\n', "include/game/types.h: an include through a macro"),
                          ("typedef int Handler_02100004;\n", "unknown name in src/usa/game/types.h: Handler_02100004")):
            with self.subTest(text):
                self.write("include/game/types.h", text)
                self.assertIn(why, self.refused())

    def test_one_that_cannot_be_mended_stops_the_run(self):
        self.write("src/usa/main/Keep.c", '#include \\\n"game/user.h"\nint Keep;\n')
        self.write("src/usa/main/old.c", "int old;\n")
        plan = self.plan()
        self.assertEqual(plan["orphans"], ["src/usa/main/old.c"])
        self.assertEqual(plan["european"], ["src/usa/main/Keep.c: game/user.h"])
        with mock.patch.object(rs, "make_plan", return_value=plan), mock.patch.object(rs, "write_plan") as write:
            with contextlib.redirect_stdout(io.StringIO()) as output:
                self.assertEqual(rs.main(["--version", "usa", "--write"]), 1)
        write.assert_not_called()
        self.assertIn("src/usa/main/Keep.c: game/user.h still reaches the European header", output.getvalue())


class TestWhoKeepsAnOldName(SmallTree):
    """A run for main, which calls data_02100010 of the region cellBase as EUR does. Each file here is in ov001."""
    OLD = "data_02100010"
    C = '#include "cells.h"\nint *Get(void) { return &CELL; }\n'

    def sync(self, unit: str, text: str, name: str = OLD) -> tuple[int, str, list[str]]:
        """The run with --write: its status, what it prints and the files that it compiles."""
        self.write("include/cells.h", f"#define CELL {name}\nextern int CELL;\n")
        self.write(unit, text)
        eur, usa = [region(version, [("Read", 0, code(1)), ("Get", 0, code(5))],
                           [(BASE + 4, "load", BASE + 16), (BASE + 12, "load", BASE + 16)], [(cell, BASE + 16)])
                    for version, cell in (("eur", "cellBase"), ("usa", name))]
        usa.units = {unit: ("ov001", {".text": (BASE + 8, BASE + 16)})}
        compiled = []

        def compile_unit(root, shadow, version, path, text):
            compiled.append(path)
            text = self.read(path) if text is None else text
            cell = name if "CELL" in text else "cellBase" if "cellBase" in text else self.OLD
            built = shadow / "unit.o"
            shadow.mkdir(exist_ok=True)
            built.write_bytes(small_elf(code(5), "Get", cell) if "Get" in text else small_elf(bytes(4), cell, None, ".data"))
            return built

        with mock.patch.object(rs, "ROOT", self.root), mock.patch.object(rs, "load_region", side_effect=[eur, usa]), \
                mock.patch.object(rs.proven_objects, "load", return_value=[]), \
                mock.patch.object(rs, "compile_unit", compile_unit), contextlib.redirect_stdout(io.StringIO()) as output:
            status = rs.main(["--version", "usa", "--module", "main", "--jobs", "1", "--write"])
        return status, output.getvalue(), compiled

    def refused(self, unit: str, text: str) -> None:
        with self.subTest(unit, text=text):
            status, output, _ = self.sync(unit, text)
            self.assertEqual(status, 1, output)
            self.assertIn(f"{unit} stays, but: nobody would define {self.OLD}\n", output)
            self.assertIn("nothing written", output)
            self.assertEqual(self.read(unit), text)

    def test_a_file_of_another_module_that_gets_it_from_a_shared_header_stops_the_run(self):
        for unit in ("src/usa/overlay001/GetCell.legacy.c", "src/usa/overlay001/GetCell.cpp"):
            self.refused(unit, self.C)

    def test_a_file_that_defines_it_through_a_shared_header_stops_the_run_too(self):
        for unit in ("src/usa/overlay001/cell.c", "libs/nitro/cell.c"):
            self.refused(unit, '#include "cells.h"\nint CELL;\n')

    def test_a_listing_that_the_run_does_not_change_stops_it(self):
        for unit in ("libs/nitro/GetCell.s", "src/usa/overlay001/GetCell.S"):
            for text in ("Get:\n    .word {}\n", "{}:\n    .word 0\n", '    .ascii ";" \n    .word {} ; the cell\n'):
                self.refused(unit, text.format(self.OLD))

    def test_what_gets_the_new_name_or_only_speaks_of_the_old_one_does_not(self):
        listing = "Get:\n    .word {}\n"
        reader = "extern int {0};\nint *Get(void) {{ return &{0}; }}\n"
        text = '    .asciz "{0}" ; isn\'t {0}\n    /* {0},\n     * {0} */\n'
        for unit, old, new in (("src/usa/overlay001/GetCell.s", listing, "cellBase"),
                               ("src/usa/overlay001/Get.c", reader, "cellBase"), ("libs/nitro/name.s", text, self.OLD)):
            with self.subTest(unit):
                status, output, _ = self.sync(unit, old.format(self.OLD))
                self.assertEqual(status, 0, output)
                self.assertEqual(self.read(unit), old.format(new))

    def test_a_string_of_the_region_keeps_the_old_name_and_the_run_goes_on(self):
        status, output, _ = self.sync("src/usa/overlay001/name.s", f'{self.OLD}:\n    .asciz "{self.OLD}"\n')
        self.assertEqual(status, 0, output)
        self.assertEqual(self.read("src/usa/overlay001/name.s"), f'cellBase:\n    .asciz "{self.OLD}"\n')

    def test_without_a_new_name_nothing_more_is_compiled(self):
        for unit in ("src/usa/overlay001/GetCell.c", "libs/nitro/GetCell.c"):
            status, output, compiled = self.sync(unit, self.C, "cellBase")
            self.assertEqual((status, compiled), (0, []), output)


class TestWholeComments(SmallTree):
    def comment(self, text: str) -> str:
        return rs.translate_comment(text, two_regions(), "main")

    def test_a_comment_stays_whole(self):
        for text in ("/* Adds one. No EUR link uses it. Then stops. */", "// Only in USA.",
                     "/* Text is centred;\n * Japanese also from top to bottom. */", "/* Brief 123, C-41. */"):
            self.assertEqual(self.comment(text), text)
        source = "int a;  /* The Japanese one. */\nint/* EUR */x;\n"
        self.assertEqual(rs.translate(source, two_regions(), "main", set()), (source, []))

    def test_what_the_region_lacks_is_said_to_be_european(self):
        self.assertEqual(self.comment("/* Read at 0x02100000 calls Lost, see 02100008. Then stops. */"),
                         "/* Read at 0x02100010 calls Lost (in EUR), see 02100008 (in EUR). Then stops. */")
        names = two_regions()
        names.other.address_of["Lost"] = ("main", BASE + 64)        # its code differs, but it has the name
        self.assertEqual(rs.translate_comment("/* Calls Lost. */", names, "main"), "/* Calls Lost. */")

    def test_a_path_leads_to_the_file_of_the_region(self):
        moved = {"src/main/Read_02100000.legacy.c": "src/usa/main/Read_02100010.legacy.c"}
        there = {"src/usa/main/Read_02100010.legacy.c", "src/usa/overlay004/a.h"}
        text = ('/* See src/main/Read_02100000.legacy.c, src/overlay004/a.h.\n * And src/main/Lost.s */\n'
                'char *s = "src/overlay004/a.h";\n')
        translated = rs.translate(text, two_regions(), "main", set())[0]
        self.assertEqual(translated, text)
        self.assertEqual(rs.comment_paths(translated, "usa", moved, there.__contains__),
                         text.replace("src/main/Read_02100000", "src/usa/main/Read_02100010", 1)
                         .replace("src/overlay004", "src/usa/overlay004", 1))

    def test_the_report_names_regions_and_missing_paths_once(self):
        there = {"src/usa/main/a.c"}
        for text, why in (("/* The European one. */", "names a region"), ("// see src/main/Lost.s", "names src/main/Lost.s"),
                          ("/* like src/usa/main/a.c */", ""), ("/* plain */ char *s = \"EUR\";", "")):
            found = rs.comment_notes(text, "", there.__contains__)
            self.assertEqual(found, [why] if why else [], text)
            self.assertEqual(rs.comment_notes(text, "int a;\n" + text, there.__contains__), [])


if __name__ == "__main__":
    unittest.main()
