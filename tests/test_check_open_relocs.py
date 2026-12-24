"""Tests for tools/check_open_relocs.py: a name taken from an open relocation is a guess."""

from __future__ import annotations

import contextlib
import io
import sys
import tempfile
import unittest
from pathlib import Path

_ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(_ROOT / "tools"))

import baseline_file  # noqa: E402
import check_baseline_growth  # noqa: E402
import check_open_relocs as cor  # noqa: E402

UNIT = "src/overlay010/a.c"
OV10 = "config/eur/arm9/overlays/ov010/"
OPEN = "from:0x021b0004 kind:arm_call to:0x021a0000 module:overlays(0,5)"
SECOND = "from:0x021b0008 kind:load to:0x021a0100 module:overlays(0,5)"
KEY = ("eur", UNIT, "0x021b0004", "0x021a0000", "overlay 0")
NAME = "func_ov000_021a0000"


class TestOpenRelocs(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self._write("config/eur/arm9/relocs.txt", "from:0x02000000 kind:load to:0x02000010 module:main")
        self._write("config/eur/arm9/delinks.txt", "    .text start:0x02000000 end:0x02000100 kind:code align:32")
        for n in (0, 5):
            self._write(f"config/eur/arm9/overlays/ov{n:03}/symbols.txt",
                        f"func_ov{n:03}_021a0000 kind:function(arm,size=0x100) addr:0x021a0000",
                        f"data_ov{n:03}_021a0100 kind:data(any) addr:0x021a0100")
        self._write(OV10 + "symbols.txt", "func_ov010_021b0000 kind:function(arm,size=0x20) addr:0x021b0000")
        self._write(OV10 + "delinks.txt", "    .text start:0x021b0000 end:0x021b0100 kind:code align:32", "",
                    f"{UNIT}:", "    complete", "    .text start:0x021b0000 end:0x021b0020")
        self._write(OV10 + "relocs.txt", OPEN)
        self._write(UNIT, "extern int func_ov000_021a0000(void);",
                    "int func_ov010_021b0000(void) { return func_ov000_021a0000(); }")

    def _write(self, name: str, *lines: str) -> None:
        path = self.root / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes("".join(f"{line}\n" for line in lines).encode())

    def _check(self, code: int, *args: str) -> str:
        out = io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(out):
            got = cor.main(["--version", "eur", *args], root=self.root)
        self.assertEqual(got, code, out.getvalue())
        return out.getvalue()

    def _names(self) -> list[str]:
        return [names for _key, names in sorted(cor.scan(self.root, "eur")[1].items())]

    def test_prune_with_a_new_finding_still_fails(self):
        gone = ("eur", UNIT, "0x021b0010", *KEY[3:])
        baseline_file.write(self.root / cor.BASELINE, cor.HEADER, {gone})
        self._check(1, "--prune-baseline")
        self.assertEqual(baseline_file.load(self.root / cor.BASELINE), set())

    def test_a_new_finding_fails(self):
        out = self._check(1)
        self.assertIn("NEW: [eur] " + UNIT, out)
        self.assertIn("func_ov000_021a0000", out)

    def test_a_listed_finding_is_a_warning(self):
        self._check(0, "--write-baseline")
        self.assertEqual(baseline_file.load(self.root / cor.BASELINE), {KEY})
        self.assertIn("warning: [eur] " + UNIT, self._check(0))

    def test_every_overlay_of_the_list_counts_not_only_the_first(self):
        self._write(UNIT, "int func_ov005_021a0000(void); int f(void) { return func_ov005_021a0000(); }")
        self.assertEqual(self._names(), ["func_ov005_021a0000"])

    def test_another_name_for_a_listed_line_is_new(self):
        self._check(0, "--write-baseline")
        self._write(UNIT, "int func_ov005_021a0000(void); int f(void) { return func_ov005_021a0000(); }")
        out = self._check(1)
        self.assertIn("NEW:", out)
        self.assertIn("STALE:", out)

    def test_a_settled_line_is_stale_until_pruned(self):
        self._check(0, "--write-baseline")
        self._write(OV10 + "relocs.txt", OPEN.replace("overlays(0,5)", "overlay(5)"))
        self.assertIn("STALE:", self._check(1))
        self._check(0, "--prune-baseline")
        self.assertEqual(baseline_file.load(self.root / cor.BASELINE), set())
        self._check(0)

    def test_prune_adds_nothing(self):
        self._check(1, "--prune-baseline")
        self.assertFalse((self.root / cor.BASELINE).exists())

    def test_settling_one_line_leaves_the_other_entries(self):
        self._write(OV10 + "relocs.txt", OPEN, SECOND)
        self._write(UNIT, "f(func_ov000_021a0000, data_ov000_021a0100);")
        before = cor.scan(self.root, "eur")[1]
        self.assertEqual(len(before), 2)
        self._write(OV10 + "relocs.txt", OPEN, SECOND.replace("overlays(0,5)", "overlay(0)"))
        self.assertEqual(cor.scan(self.root, "eur")[1], {KEY: NAME})
        self.assertEqual(before[KEY], NAME)

    def test_base_plus_offset_is_seen(self):
        self._write(OV10 + "relocs.txt", OPEN.replace("021a0000", "021a0104"))
        self._write(UNIT, "int f(void) { return *(int *)(data_ov000_021a0100 + 4); }")
        self.assertEqual(self._names(), ["data_ov000_021a0100"])
        self.assertIn("a symbol of another address: data_ov000_021a0100", self._check(1))

    def test_a_name_of_a_settled_line_does_not_count_as_an_offset(self):
        self._write(OV10 + "relocs.txt", OPEN, SECOND.replace("overlays(0,5)", "overlay(0)"))
        self._write(UNIT, "int f(void) { data_ov000_021a0100 = 0x021a0000; }")
        self.assertEqual(self._names(), [])

    def test_a_settled_line_of_another_unit_explains_nothing(self):
        self._write(OV10 + "relocs.txt", OPEN, SECOND.replace("0x021b0008", "0x021b0080").replace(
            "overlays(0,5)", "overlay(0)"))
        self._write(UNIT, "int f(void) { return data_ov000_021a0100; }")
        self.assertEqual(self._names(), ["data_ov000_021a0100"])

    def test_comments_and_longer_names_do_not_count(self):
        self._write(UNIT, "/* func_ov000_021a0000 */ // func_ov000_021a0000", "int func_ov000_021a0000_x;")
        self.assertEqual(self._names(), [])

    def test_a_name_that_is_only_declared_does_not_count(self):
        self._write(UNIT, "extern int func_ov000_021a0000(int a,", "    int b);", "int f(void) { return 0; }")
        self.assertEqual(self._names(), [])
        self._write(UNIT, "extern int g(void);", "int (*p)(void) = func_ov000_021a0000;")
        self.assertEqual(self._names(), [NAME])
        self._write(UNIT, "extern int (*p)(void) = func_ov000_021a0000;")
        self.assertEqual(self._names(), [NAME])

    def test_a_rename_changes_no_entry(self):
        self._check(0, "--write-baseline")
        for name in ("config/eur/arm9/overlays/ov000/symbols.txt", UNIT):
            text = (self.root / name).read_text().replace(NAME, "Ov000_Start")
            self._write(name, *text.splitlines())
        self.assertIn("warning: ", self._check(0))
        self.assertEqual(self._names(), ["Ov000_Start"])

    def test_header_functions_and_variables_count_when_used(self):
        header = "include/game/x.h"
        for text, use in (
            ("static inline int Go(int a) { if (a) { a = 1; } return func_ov000_021a0000(); }", "Go(1)"),
            ("extern \"C\" { inline int Go(void) { return func_ov000_021a0000(); } }", "Go()"),
            ("struct S { int a; int Go() { return func_ov000_021a0000(); } };", "s.Go()"),
            ("static int (*const Go[])(void) = { 0, func_ov000_021a0000 };", "Go[1]()"),
            ("static int (*Go)(void) = func_ov000_021a0000;", "Go()"),
            ("typedef struct { int a; } T; static const T Go[2][1] = {{ (int)func_ov000_021a0000 }};", "Go[0]"),
        ):
            with self.subTest(text):
                self._write(header, "#ifndef X", "#define X", "extern int func_ov000_021a0000(void);",
                            "#define N(x) (x)", text, "#endif")
                self._write(UNIT, '#include "game/x.h"', f"int f(void) {{ return {use}; }}")
                self.assertEqual(self._names(), [NAME])
                self._write(UNIT, '#include "game/x.h"', "int f(int a) { return a; }")
                self.assertEqual(self._names(), [])

    def test_an_included_file_counts(self):
        table = "src/overlay010/table.inc"
        self._write(table, "func_ov000_021a0000, /* it's the start */")
        for include in ('#include "table.inc"', "#include <src/overlay010/table.inc>", '#include "x.h"'):
            with self.subTest(include):
                self._write("src/overlay010/x.h", '#include "table.inc"', '#include "x.h"')
                self._write(UNIT, "int (*t[])(void) = {", include, "};")
                self.assertEqual(self._names(), [NAME])
        self._write("src/overlay010/table.inc", "0,")
        self.assertEqual(self._names(), [])
        (self.root / table).unlink()
        self._check(2)

    def test_macros_count_from_the_source_and_from_a_header(self):
        self._write(UNIT, "#define A \\", "    func_ov000_021a0000", "int f(void) { return A(); }")
        self.assertEqual(self._names(), [NAME])
        self._write(UNIT, "int f(void) { return B(); }")
        self.assertEqual(self._names(), [])
        self._write("include/game/x.h", "#define B C", "#define C B \\", "    (func_ov000_021a0000)")
        self.assertEqual(self._names(), [NAME])

    def test_assembly(self):
        text = (self.root / OV10 / "delinks.txt").read_text().replace(UNIT, "src/overlay010/a.s")
        self._write(OV10 + "delinks.txt", *text.splitlines())
        self._write("src/overlay010/a.s", "; it's func_ov005_021a0000", "    .extern func_ov005_021a0000", "    bl func_ov000_021a0000 // x")
        self.assertEqual(self._names(), [NAME])

    def test_a_line_outside_the_unit_is_not_its_finding(self):
        self._write(OV10 + "relocs.txt", OPEN.replace("0x021b0004", "0x021b0020"))
        self.assertEqual(cor.scan(self.root, "eur"), (1, {}))

    def test_other_regions_keep_their_entries(self):
        other = ("usa", *KEY[1:])
        baseline_file.write(self.root / cor.BASELINE, cor.HEADER, {KEY, other})
        self._write(OV10 + "relocs.txt", OPEN.replace("overlays(0,5)", "overlay(0)"))
        self._check(0, "--prune-baseline")
        self.assertEqual(baseline_file.load(self.root / cor.BASELINE), {other})

    def test_bad_input_is_an_error_not_a_pass(self):
        self._write(OV10 + "relocs.txt", "from:0x021b0004 to:0x021a0000 module:overlays(0;5)")
        self._check(2)
        self._write(OV10 + "relocs.txt", OPEN)
        (self.root / UNIT).unlink()
        self._check(2)

    def test_a_region_without_relocs_is_an_error(self):
        with contextlib.redirect_stdout(io.StringIO()), contextlib.redirect_stderr(io.StringIO()):
            self.assertEqual(cor.main(["--version", "usa"], root=self.root), 2)

    def test_the_baseline_is_guarded_against_growth(self):
        self.assertIn(cor.BASELINE.as_posix(), check_baseline_growth.DEFAULT_FILES)

    def test_the_repository_is_clean_against_its_baseline(self):
        with contextlib.redirect_stdout(io.StringIO()) as out:
            code = cor.main([])
        self.assertEqual(code, 0, out.getvalue())


if __name__ == "__main__":
    unittest.main()
