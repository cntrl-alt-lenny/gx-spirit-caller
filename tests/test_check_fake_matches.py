"""Tests for tools/check_fake_matches.py: every rule fails on a known-bad
input, honest asm-C and ordinary C stay clean, and the baseline ratchets."""

from __future__ import annotations

import contextlib
import io
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

_TOOLS = Path(__file__).resolve().parent.parent / "tools"
sys.path.insert(0, str(_TOOLS))

import check_fake_matches as cfm  # noqa: E402

BAD = {
    "raw-data-directive": (
        "asm void func_02000000(void) {\n"
        "    nofralloc\n"
        "    dcd 0xe92d4010\n"
        "    .word 0xe8bd8010\n"
        "}\n"
    ),
    "section-override": (
        "__declspec(section \".text\") const unsigned int func_02000000[] = {0xe12fff1e};\n"
    ),
    "data-in-pragma-section": (
        "#pragma define_section INIT \".init\" abs32 RX\n"
        "#pragma section INIT begin\n"
        "const unsigned int fake_words[2] = { 0xe92d4010, 0xe8bd8010 };\n"
        "#pragma section INIT end\n"
    ),
    "register-pin": (
        "int f(int a) {\n"
        "    register int x asm(\"r4\") = a;\n"
        "    return x;\n"
        "}\n"
    ),
    "do-while-zero": (
        "void f(int *p) {\n"
        "    do { p[0] = 1; p[1] = 2; } while (0);\n"
        "}\n"
    ),
    "volatile-local": (
        "void f(int *p) {\n"
        "    volatile int spill;\n"
        "    spill = *p;\n"
        "}\n"
    ),
}

CLEAN = (
    "/* A comment may say dcd 0x1234 or asm void fake() or do {} while (0). */\n"
    "#define SAFE(x) do { (x) = 0; } while (0)\n"
    "typedef struct { volatile unsigned short ctrl; } Hw;\n"
    "extern void g(void);\n"
    "asm void func_02000000(register unsigned int a) {\n"
    "    nofralloc\n"
    "    stmdb sp!, {r4, lr}\n"
    "    ldmia sp!, {r4, pc}\n"
    "}\n"
    "#pragma define_section INIT \".init\" abs32 RX\n"
    "#pragma section INIT begin\n"
    "void __sinit_x(void) { g(); }\n"
    "#pragma section INIT end\n"
    "int f(volatile int *reg, int n) {\n"
    "    struct { volatile int raw; } u;\n"
    "    volatile unsigned short *hw = (volatile unsigned short *)0x04000000;\n"
    "    const char *s = \".word 1\";\n"
    "    u.raw = n;\n"
    "    SAFE(n);\n"
    "    *hw = (unsigned short)*reg;\n"
    "    return s[0] + u.raw;\n"
    "}\n"
    "struct P { int word; } q = { .word = 1 };\n"
)


class TestRules(unittest.TestCase):
    def test_each_rule_fails_its_known_bad_input(self):
        for rule, source in BAD.items():
            with self.subTest(rule=rule):
                rules = {f.rule for f in cfm.scan_source("x.c", source)}
                self.assertIn(rule, rules)

    def test_honest_asm_c_and_ordinary_c_are_clean(self):
        self.assertEqual(cfm.scan_source("x.c", CLEAN), [])

    def test_findings_carry_the_source_line(self):
        [finding] = [f for f in cfm.scan_source("x.c", BAD["volatile-local"])]
        self.assertEqual((finding.line, finding.text), (2, "volatile int spill;"))


class _TreeCase(unittest.TestCase):
    def _tree(self, files: dict[str, str]) -> Path:
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        root = Path(tmp.name)
        for rel, text in files.items():
            path = root / rel
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(text, encoding="utf-8")
        return root

    def _main(self, *args: str) -> tuple[int, str]:
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            code = cfm.main(list(args))
        return code, out.getvalue()


class TestTree(_TreeCase):
    def setUp(self):
        # These trees have none of the files the owner's exception names.
        patch = mock.patch.object(cfm, "ALLOWED_VOLATILE_LOCALS", frozenset())
        patch.start()
        self.addCleanup(patch.stop)

    def test_text_unit_without_function_fails(self):
        root = self._tree({
            "src/main/func_02000000.c": "const unsigned int words[] = { 0xe12fff1e };\n",
            "config/eur/arm9/delinks.txt": (
                ".text start:0x02000000 end:0x02100000 kind:code align:32\n\n"
                "src/main/func_02000000.c:\n"
                "    complete\n"
                "    .text start:0x02000000 end:0x02000004\n"
            ),
        })
        rules = {f.rule for f in cfm.scan_tree(root)}
        self.assertEqual(rules, {"text-unit-without-function"})

    def test_baseline_tolerates_then_ratchets(self):
        root = self._tree({"src/a.c": BAD["do-while-zero"], "src/b.c": CLEAN})
        code, out = self._main("--root", str(root))
        self.assertEqual(code, 1)
        self.assertIn("NEW: do-while-zero src/a.c", out)

        code, _ = self._main("--root", str(root), "--write-baseline")
        self.assertEqual(code, 0)
        code, out = self._main("--root", str(root))
        self.assertEqual(code, 0, out)

        (root / "src/b.c").write_text(BAD["volatile-local"], encoding="utf-8")
        code, out = self._main("--root", str(root))
        self.assertEqual(code, 1)
        self.assertIn("NEW: volatile-local src/b.c", out)

        (root / "src/b.c").write_text(CLEAN, encoding="utf-8")
        (root / "src/a.c").write_text(CLEAN, encoding="utf-8")
        code, out = self._main("--root", str(root))
        self.assertEqual(code, 1)
        self.assertIn("STALE: do-while-zero src/a.c", out)

    def test_missing_tree_is_an_input_error(self):
        root = self._tree({"README": "x"})
        with contextlib.redirect_stderr(io.StringIO()):
            code, _ = self._main("--root", str(root))
        self.assertEqual(code, 2)


class TestAllowedVolatileLocals(_TreeCase):
    """The owner's exception: four declarations in three functions, nothing else."""

    CARD = "src/main/CARDi_CheckPulledOutCore.legacy.c"
    TICK = "src/main/OS_GetTick.legacy.c"
    SLEEP = "src/main/PM_GoSleepMode.legacy.c"
    EXPECTED = ("volatile unsigned int expected =\n"
                "        *(unsigned int *)(IDENTITY_IS_COPIED == 0 ? 0x027ff800 : 0x027ffc00);")
    FILES = {
        CARD: "void CARDi_CheckPulledOutCore(unsigned int value) {\n    " + EXPECTED + "\n}\n",
        TICK: ("OSTick OS_GetTick(void) {\n    volatile u16 low;\n"
               "    volatile u64 overflows;\n    low = 1;\n}\n"),
        SLEEP: "void PM_GoSleepMode(unsigned int flags) {\n    volatile u32 frame;\n    frame = 1;\n}\n",
    }

    def _check(self, changes=None, *args):
        files = {**self.FILES, **(changes or {})}
        root = self._tree({rel: text for rel, text in files.items() if text is not None})
        return self._main("--root", str(root), *args)

    def _refused(self, changes, path, text):
        code, out = self._check(changes)
        self.assertEqual(code, 1, out)
        self.assertIn(f"NEW: volatile-local {path}: {text}", out)

    def test_the_list_is_what_the_owner_allowed(self):
        self.assertEqual(cfm.ALLOWED_VOLATILE_LOCALS, {
            (self.CARD, "CARDi_CheckPulledOutCore", " ".join(self.EXPECTED.split())),
            (self.TICK, "OS_GetTick", "volatile u16 low;"),
            (self.TICK, "OS_GetTick", "volatile u64 overflows;"),
            (self.SLEEP, "PM_GoSleepMode", "volatile u32 frame;"),
        })

    def test_the_three_functions_are_accepted(self):
        code, out = self._check(None, "--list")
        self.assertEqual(code, 0, out)
        self.assertIn("allowed volatile locals: 4 accepted", out)
        self.assertIn(f"ACCEPTED {self.SLEEP}:2: volatile-local in PM_GoSleepMode: "
                      "volatile u32 frame;", out)

    def test_a_fourth_file_is_refused(self):
        text = self.FILES[self.SLEEP]
        for path in ("src/main/func_02000000.legacy.c", "src/usa/main/PM_GoSleepMode.legacy.c"):
            for allowed in (text, None):  # next to the allowed file, and in place of it
                with self.subTest(path=path, allowed=allowed):
                    self._refused({path: text, self.SLEEP: allowed}, path, "volatile u32 frame;")

    def test_another_declaration_in_an_allowed_file_is_refused(self):
        for text in ("volatile u32 other;", "volatile u16 frame;", "volatile u32 frame, other;",
                     "volatile u32 frame = 1;", "volatile u32 frame[2];"):
            with self.subTest(text=text):
                changed = self.FILES[self.SLEEP].replace("volatile u32 frame;", text)
                self._refused({self.SLEEP: changed}, self.SLEEP, text)

    def test_another_value_is_refused(self):
        changed = self.FILES[self.CARD].replace("0x027ffc00", "0x027ffc04")
        self._refused({self.CARD: changed}, self.CARD, "volatile unsigned int expected =")

    def test_another_function_in_an_allowed_file_is_refused(self):
        changed = self.FILES[self.SLEEP].replace("PM_GoSleepMode", "func_02000000")
        self._refused({self.SLEEP: changed}, self.SLEEP, "volatile u32 frame;")

    def test_an_entry_accepts_only_one_declaration(self):
        changed = self.FILES[self.SLEEP].replace(
            "    frame = 1;\n", "    {\n        volatile u32 frame;\n    }\n")
        self._refused({self.SLEEP: changed}, self.SLEEP, "volatile u32 frame;")

    def test_an_entry_that_nothing_needs_fails(self):
        plain = self.FILES[self.SLEEP].replace("volatile ", "")
        for text in (plain, None):
            with self.subTest(text=text):
                code, out = self._check({self.SLEEP: text})
                self.assertEqual(code, 1, out)
                self.assertNotIn("NEW:", out)
                self.assertIn(f"UNUSED: {self.SLEEP}: PM_GoSleepMode: volatile u32 frame;", out)
                self.assertEqual(self._check({self.SLEEP: text}, "--prune-baseline")[0], 1)

    def test_an_accepted_declaration_never_enters_the_baseline(self):
        root = self._tree(self.FILES)
        self.assertEqual(self._main("--root", str(root), "--write-baseline")[0], 0)
        baseline = (root / "tools/fake_match_baseline.txt").read_text(encoding="utf-8")
        self.assertNotIn("volatile-local\t", baseline)


if __name__ == "__main__":
    unittest.main()
