"""Tests for tools/check_call_mismatches.py: calls that do not fit the function they call."""

from __future__ import annotations

import contextlib
import io
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

_ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(_ROOT / "tools"))

import check_call_mismatches as ccm  # noqa: E402
import baseline_renames as renames  # noqa: E402

TWO = "int two(int a, int b) {\n    return a + b;\n}\n"
NOTHING = "void nothing(void) {\n}\n"


class TestCallMismatches(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        for folder in ("src/main", "src/usa/main", "src/jpn/main", "libs", "docs/ledger"):
            (self.root / folder).mkdir(parents=True)
        self._write("src/main/two.c", TWO)
        self._write("src/main/nothing.c", NOTHING)

    def _write(self, name: str, text: str) -> None:
        (self.root / name).write_text(text, encoding="utf-8")

    def _body(self, body: str, before: str = "") -> list[tuple[str, str]]:
        self._write("src/main/caller.c", f"{before}int caller(int x) {{\n{body}\n}}\n")
        found = ccm.mismatches(ccm.read_sources(self.root, "eur"))
        return [(item.kind, item.function) for item in found]

    def _run(self, *args: str) -> tuple[int, str]:
        out = io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(out):
            code = ccm.main(list(args), self.root)
        return code, out.getvalue()

    def _ledger(self) -> list[str]:
        return (self.root / ccm.LEDGER).read_text(encoding="utf-8").splitlines()[1:]

    def test_a_call_that_fits_is_not_reported(self):
        self.assertEqual(self._body("nothing(); return two(x, two(1, x));"), [])

    def test_number_of_arguments(self):
        self.assertEqual(self._body("return two(x);"), [("too few", "two")])
        self.assertEqual(self._body("nothing(x); return 0;"), [("too many", "nothing")])
        self.assertEqual(self._body("return two((x, 1), \",(\"[0]);"), [])

    def test_a_macro_of_a_header_can_stand_for_several_arguments(self):
        self._write("libs/places.h", "#define PLACE 1, 2 /* left, top */\n#define ONE (1, 2)\n#define AB 1, 2, 3\n")
        self.assertEqual(self._body("return two(PLACE);"), [])
        self.assertEqual(self._body("return two(PLACE, x);"), [("too many", "two")])
        self.assertEqual(self._body("return two(ONE);"), [("too few", "two")])
        # as many commas do not fit into this short name: read as one argument
        self.assertEqual(self._body("return two(AB);"), [("too few", "two")])
        self._write("libs/others.h", "#define PLACE 1, 2, 3\n")
        self.assertEqual(self._body("return two(PLACE);"), [("too few", "two")])

    def test_open_parameter_list_takes_any_number(self):
        self._write("src/main/open.c", "int open(int a, ...) {\n    return a;\n}\n")
        self.assertEqual(self._body("return open(1, 2, 3);"), [])

    def test_result_of_void(self):
        for body in ("x = nothing(); return x;", "if (nothing()) return 1; return 0;", "return two(x, nothing());",
                     "x = (int)nothing(); return x;", "while (nothing() == 0) x++; return x;"):
            self.assertEqual(self._body(body), [("result", "nothing")], body)
        self.assertEqual(self._body("return nothing();"), [("returned", "nothing")])

    def test_result_not_used(self):
        for body in ("if (x) nothing(); return 0;", "if (x) return 1; else nothing(); return 0;",
                     "switch (x) { case 1: nothing(); break; default: nothing(); } return 0;",
                     "(void)nothing(); return 0;", "for (;;) nothing();",
                     "CLOSE(1)\n nothing(); return 0;", "if (x) FAIL nothing(); return 0;",
                     "switch (x) { case 1:\n next: nothing(); goto next; } return 0;",
                     "switch (x) { case 1 | 2:\n case (4 + 1): nothing(); } return 0;",
                     "again: nothing(); goto again;"):
            self.assertEqual(self._body(body), [], body)

    def test_declarations_comments_and_macros_are_no_calls(self):
        declared = [("parameters", "two"), ("parameters", "nothing")]
        before = "extern int two(int a);\n/* two(1) */\n#define TWICE(a) \\\n    two(a)\n"
        self.assertEqual(self._body("extern void nothing(int a);\n// two(1)\nreturn 0;", before), declared)
        self._write("src/main/list.cpp", 'extern "C" {\nint two(int a);\nvoid nothing(int a);\n}\n')
        self.assertEqual(self._body("return 0;"), declared)

    def test_declaration_against_the_definition(self):
        for line, kinds in (("extern int two(int a);", ["parameters"]), ("int two(int, int, int);", ["parameters"]),
                            ("extern int two();", ["open list"]), ("extern void two(int a, int b);", ["no result"]),
                            ("extern void two(void);", ["no result", "parameters"]),
                            ("extern int two(int (*f)(int, int), int b);", ["pointer"]), ("extern int two(int a, ...);", []),
                            ("extern void *two(int a, int b);", ["pointer"]), ("static int two(int a);", [])):
            self.assertEqual(self._body("return 0;", line + "\n"), [(kind, "two") for kind in kinds], line)

    def test_one_line_that_declares_several(self):
        line = "extern int other(int (*f)(void)), *nothing(void),\n    two(int a);\n"
        self.assertEqual(self._body("return 0;", line), [("declared", "nothing"), ("parameters", "two")])
        self.assertEqual(self._body("other(1), two(x);\nreturn 0;"), [("too few", "two")])

    def test_extern_c_on_one_line(self):
        self._write("src/main/list.cpp", 'extern "C" int two(int a);\nextern "C" void none(int a) {\n}\n')
        self.assertEqual(self._body("none(x); return 0;"), [("parameters", "two")])
        self.assertEqual(self._body("return none(x);", "extern int none(int a);\n"),
                         [("declared", "none"), ("returned", "none"), ("parameters", "two")])

    def test_attribute(self):
        line = "extern int two(int a) __attribute__((aligned(4)));\n"
        self.assertEqual(self._body("return 0;", line), [("parameters", "two")])

    def test_types(self):
        self._write("src/main/types.c", "typedef struct { int x; } Pair;\ntypedef unsigned short u16;\n"
                    "typedef enum { A } Kind;\ntypedef void (*Call)(int);\n"
                    "double wide(long long a, Pair b, float c) {\n    return 0;\n}\n"
                    "u16 *mixed(int *a, u16 b, Kind c, Call d) {\n    return 0;\n}\n")
        types = "typedef int s32, *P;\ntypedef struct Pair Pair;\ntypedef struct Pair Other;\ntypedef unsigned long long u64;\n"
        for line, kinds in (("double wide(u64 a, struct Pair b, float);", []),
                            ("double wide(long long, Other, const float c);", []),
                            ("int wide(long long a, Pair b, float c);", ["type"]),
                            ("double wide(s32 a, Pair b, float c);", ["type"]),
                            ("double wide(long long a, Pair *b, float c);", ["type"]),
                            ("double wide(long long a, Pair b, double c);", ["type"]),
                            ("void *mixed(char a[], int b, s32 c, void (*d)(int));", []),
                            ("P mixed(P a, unsigned char b, int c, void *d);", []),
                            ("void *mixed(int a, int b, int c, void *d);", ["pointer"]),
                            ("s32 mixed(void *a, int b, int c, void *d);", ["pointer"]),
                            ("Unknown mixed(Unknown a, int b, int c, void *d);", [])):
            name = "wide" if "wide" in line else "mixed"
            self.assertEqual(self._body("return 0;", types + line + "\n"), [(kind, name) for kind in kinds], line)

    def test_type_names_from_a_header(self):
        (self.root / "include").mkdir()
        self._write("include/all.h", "typedef int *Address;\n")
        self.assertEqual(self._body("return 0;", "extern int two(Address a, int b);\n"), [("pointer", "two")])

    def test_ledger_keeps_lines_about_results_that_are_not_proved(self):
        line = "unproved\ttwo\tsrc/main/two.c\tsrc/main/two.c\tno caller uses it"
        self._write(str(ccm.LEDGER), ccm.HEADER + "\n" + line + "\n")
        self._run("--version", "eur", "--write")
        self.assertEqual(self._ledger(), [line])

    def test_ledger_leaves_out_declarations_without_a_wrong_result(self):
        self._body("return two(x);", "extern int two(int a);\n")
        self.assertIn("parameters 1 (1)", self._run("--version", "eur", "--write")[1])
        self.assertEqual([line.split("\t")[0] for line in self._ledger()], ["too few"])

    def test_declaration_of_a_result_that_does_not_exist(self):
        for line in ("extern int nothing(void);", "void *nothing(void);", "extern unsigned int nothing();"):
            self.assertEqual(self._body("nothing(); return 0;", line + "\n"), [("declared", "nothing")], line)
        self.assertEqual(self._body("extern int nothing(void); nothing(); return 0;"), [("declared", "nothing")])
        for line in ("extern void nothing(void);", "typedef int nothing(void);", "/* int nothing(void); */"):
            self.assertEqual(self._body("nothing(); return 0;", line + "\n"), [], line)
        self._body("return 0;")
        (self.root / "include").mkdir()
        self._write("include/all.h", "int nothing(void);\nint two(int a, int b);\n")
        self.assertIn("include/all.h:1: declared: nothing", self._run("--version", "eur", "--list")[1])
        self.assertNotIn("all.h", self._run("--version", "usa", "--list")[1])

    def test_names_that_are_not_clear_are_left_out(self):
        self.assertEqual(self._body("return two(x);", "static int two(int a) {\n    return a;\n}\n"), [])
        self._write("src/main/again.c", "int two(int a) {\n    return a;\n}\n")
        self.assertEqual(self._body("return two(x, x, x);"), [])

    def test_regions_are_apart(self):
        self._write("src/usa/main/two.c", "int two(int a) {\n    return a;\n}\n")
        self._write("src/usa/main/caller.c", "int caller(int x) {\n    return two(x);\n}\n")
        self._write("src/jpn/main/two.c", TWO)
        self._write("src/jpn/main/caller.c", "int caller(int x) {\n    return two(x);\n}\n")
        self.assertIn("usa: calls and declarations (functions): too few 0 (0)", self._run("--version", "usa")[1])
        code, out = self._run("--list")
        self.assertEqual(code, 0)
        self.assertIn("src/jpn/main/caller.c:2: too few: two (src/jpn/main/two.c)", out)

    def test_write_keeps_reasons_and_other_regions(self):
        usa = "result\tf\tsrc/usa/main/f.c\tsrc/usa/main/g.c\toriginal: so"
        gone = "too few\tgone\tsrc/main/gone.c\tsrc/main/caller.c\told"
        kept = "too few\ttwo\tsrc/main/moved.c\tsrc/main/caller.c\toriginal: a reason"
        self._write(str(ccm.LEDGER), "\n".join((ccm.HEADER, usa, gone, kept)) + "\n")
        self._body("nothing(1); return two(x) + two(x);")
        code, out = self._run("--version", "eur")
        self.assertEqual((code, self._ledger()), (0, [usa, gone, kept]))
        self.assertIn("2 ledger lines: 1 no fault, 1 not read yet", out)
        self._run("--version", "eur", "--write")
        self.assertEqual(self._ledger(), [
            usa,
            "too few\ttwo\tsrc/main/two.c\tsrc/main/caller.c\toriginal: a reason",
            "too many\tnothing\tsrc/main/nothing.c\tsrc/main/caller.c\tnot read yet"])

    def test_unreadable_input(self):
        self._write(str(ccm.LEDGER), "something else\n")
        self.assertEqual(self._run("--version", "eur")[0], 2)
        (self.root / ccm.LEDGER).unlink()
        (self.root / "src/usa/main").rmdir()
        (self.root / "src/usa").rmdir()
        self.assertEqual(self._run("--version", "usa")[0], 2)

    def test_check_reports_both_sides_of_a_swap_without_writing(self):
        self._body("return two(x);")
        self._run("--version", "eur", "--write")
        saved = self._ledger()
        self._body("nothing(x); return 0;")
        code, out = self._run("--check", "--version", "eur")
        self.assertEqual(code, 1, out)
        self.assertIn("NEW: too many\tnothing", out)
        self.assertIn("STALE: too few\ttwo", out)
        self.assertEqual(saved, self._ledger())
        self._body("return two(x) + two(x);", "extern int two(int a);\n")
        self.assertEqual(self._run("--check", "--version", "eur")[0], 0)

    def test_manual_row_needs_the_definition_in_the_recorded_file(self):
        row = "unproved\ttwo\tsrc/main/two.c\tsrc/main/two.c\tno caller uses it\n"
        self._write(str(ccm.LEDGER), ccm.HEADER + "\n" + row)
        self._write("src/main/two.c", "")
        self._write("src/main/moved.c", TWO)
        self.assertEqual(self._run("--check", "--version", "eur")[0], 1)
        self._write("src/main/moved.c", "")
        self._write("src/main/two.c", TWO)
        self.assertEqual(self._run("--check", "--version", "eur")[0], 0)

    def test_bad_ledger_is_no_verdict(self):
        row = "unproved\ttwo\tsrc/main/two.c\tsrc/main/two.c\treason\n"
        for body in (row * 2, row.replace("unproved", "unknown"), row.replace("reason", " ")):
            self._write(str(ccm.LEDGER), ccm.HEADER + "\n" + body)
            self.assertEqual(self._run("--check", "--version", "eur")[0], 2)
        (self.root / ccm.LEDGER).unlink()
        self.assertEqual(self._run("--check", "--version", "eur")[0], 2)

    def test_growth_including_manual_rows_and_renames(self):
        self._body("return two(x);")
        self._run("--version", "eur", "--write")
        old = "too few\told\tsrc/main/old.c\tsrc/main/before.c\told reason\n"
        trees = []
        for symbol, caller in (("old", "before"), ("two", "caller")):
            tree = {r: renames.Region() for r in ccm.REGIONS}
            tree["eur"].add_symbols("arm9", f"{symbol} kind:function(arm,size=0x4) addr:0x02000000", "test")
            tree["eur"].add_units("arm9", f"src/main/{symbol}.c:\n    .text start:0x02000000 end:0x02000004\n"
                                  f"src/main/{caller}.c:\n    .text start:0x02000004 end:0x02000008", "test")
            trees.append(tree)
        args = ("--base", "target", "--version", "eur")
        with patch.object(ccm, "git", side_effect=[b"ancestor\n", (ccm.HEADER + "\n" + old).encode()] * 3) as git, \
                patch.object(renames, "from_commit", return_value=trees[0]), \
                patch.object(renames, "from_disk", return_value=trees[1]):
            saved = (self.root / ccm.LEDGER).read_text()
            self._write(str(ccm.LEDGER), saved + "unproved\ttwo\tsrc/main/two.c\tsrc/main/two.c\twhy\n")
            code, out = self._run(*args)
            self.assertEqual(code, 1, out)
            self.assertIn("ADDED: unproved", out)
            self.assertEqual(git.call_args_list[0].args[1:], ("merge-base", "target", "HEAD"))
            self.assertEqual(git.call_args_list[1].args[2], "ancestor:" + ccm.LEDGER.as_posix())
            self._write(str(ccm.LEDGER), saved)
            self.assertEqual(self._run(*args)[0], 0)
            trees[1]["eur"].add_symbols("arm9", "other kind:function(arm,size=0x4) addr:0x02000000", "test")
            self.assertEqual(self._run(*args)[0], 1)  # ambiguous

    def test_git_failure_is_not_an_empty_base(self):
        self._write(str(ccm.LEDGER), ccm.HEADER + "\n")
        with patch.object(subprocess, "run", side_effect=subprocess.CalledProcessError(1, "git")):
            self.assertEqual(self._run("--base", "missing", "--version", "eur")[0], 2)
            self.assertEqual(self._run("--base", "", "--version", "eur")[0], 2)

    def test_list_includes_shared_headers_against_port_definitions(self):
        self._write("libs/shared.h", "int nothing(void);\n")
        self._write("src/usa/main/nothing.c", NOTHING)
        self.assertIn("libs/shared.h:1: declared: nothing", self._run("--version", "usa", "--list")[1])

    def test_ports_cannot_trade_one_finding_for_another_or_pad_the_ledger(self):
        self._body("return two(x);")
        for region in ("usa", "jpn"):
            self._write(f"src/{region}/main/two.c", TWO)
            self._write(f"src/{region}/main/caller.c", "int caller(int x) { return two(x); }\n")
        self._run("--write")
        self.assertEqual(len(self._ledger()), 1)
        tree = {r: renames.Region() for r in ccm.REGIONS}
        with patch.object(ccm, "git", return_value=b"ancestor\n"), \
                patch.object(renames, "from_commit", return_value=tree), \
                patch.object(renames, "from_disk", return_value=tree):
            for region in ("usa", "jpn"):
                before = ccm.read_sources(self.root, region)
                path = f"src/{region}/main/caller.c"
                with patch.object(ccm, "port_sources_at", return_value=before):
                    self._write(path, "int caller(int x) { return two(x,x,x); }\n")
                    args = ("--check", "--version", region)
                    code, out = self._run(*args)
                    self.assertEqual(code, 1, out)
                    self.assertIn("NEW: too many\ttwo", out)
                    self._write(path, before[path])
                    self.assertEqual(self._run(*args)[0], 0)
                    self._write(path, "int caller(int x) { return two(x,x); }\n")
                    self.assertEqual(self._run(*args)[0], 0)

    def test_port_base_restores_old_headers_and_omits_new_files(self):
        files = {"src/usa/main/new.c": b"new", "libs/args.h": b"#define ARGS 1\n"}
        header = b"#define ARGS 1, 2\n"
        source = b"two(ARGS);\n"
        tree = b"100644 blob aa\tlibs/args.h\0" + b"100644 blob bb\tsrc/usa/main/old.c\0"
        blobs = b"".join(f"{oid} blob {len(raw)}\n".encode() + raw + b"\n"
                         for oid, raw in (("aa", header), ("bb", source)))
        with patch.object(ccm, "git", side_effect=[tree, blobs, tree, blobs[:-2]]):
            before = ccm.port_sources_at(self.root, "usa", "base", files)
            self.assertNotIn("src/usa/main/new.c", before)
            self.assertIn("0,0", before["src/usa/main/old.c"])
            with self.assertRaises(ValueError):
                ccm.port_sources_at(self.root, "usa", "base", files)


if __name__ == "__main__":
    unittest.main()
