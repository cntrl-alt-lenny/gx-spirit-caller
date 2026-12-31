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
    "inline-asm": (
        "static inline unsigned int Shift(unsigned int x) {\n"
        "    asm { lsl x, x, #1 }\n"
        "    return x;\n"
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
        # These trees have none of the files the owner's exceptions name.
        for name in ("ALLOWED_VOLATILE_LOCALS", "ALLOWED_INLINE_ASM"):
            patch = mock.patch.object(cfm, name, frozenset())
            patch.start()
            self.addCleanup(patch.stop)

    def test_the_functions_in_a_header_follow_the_same_rules(self):
        for path in ("include/game/x.h", "src/usa/game/x.h", "libs/x/x.hpp", "src/main/x.inc"):
            for rule in ("volatile-local", "do-while-zero", "inline-asm"):
                with self.subTest(path=path, rule=rule):
                    root = self._tree({"src/a.c": CLEAN, path: "#ifndef X\n#define X\n" + BAD[rule] + "#endif\n"})
                    code, out = self._main("--root", str(root))
                    self.assertEqual(code, 1, out)
                    self.assertIn(f"NEW: {rule} {path}: ", out)
        root = self._tree({"src/a.c": CLEAN, "include/game/x.h": CLEAN})
        self.assertEqual(self._main("--root", str(root))[0], 0)

    def test_a_missing_source_of_any_region_is_an_input_error(self):
        unit = "{}:\n    complete\n    .text start:0x02000000 end:0x02000020\n"
        for region, path in (("eur", "src/main/missing.c"), ("jpn", "src/jpn/main/missing.s")):
            with self.subTest(region=region):
                root = self._tree({"src/a.c": CLEAN, f"config/{region}/arm9/delinks.txt":
                                   unit.format("src/a.c") + unit.format(path)})
                code, out = self._main("--root", str(root))
                self.assertEqual(code, 2, out)
                self.assertIn(f"INPUT: [{region}] {path}: no such source", out)

    def test_a_region_without_a_list_of_units_is_an_input_error(self):
        root = self._tree({"src/a.c": CLEAN})
        (root / "build/jpn/delinks").mkdir(parents=True)
        code, out = self._main("--root", str(root), "--version", "jpn")
        self.assertEqual(code, 2, out)
        self.assertIn("INPUT: [jpn] config/jpn registers no unit", out)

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


class TestAllowed(_TreeCase):
    """The owner's exceptions: four declarations in three functions and one instruction, nothing else."""

    CLZ = "include/game/object_size.h"
    CLZ_TEXT = ("#ifndef OBJECT_SIZE_H\n#define OBJECT_SIZE_H\n"
                "static inline unsigned int CountLeadingZeros(unsigned int x) {\n"
                "    asm { clz x, x }\n    return x;\n}\n#endif /* OBJECT_SIZE_H */\n")
    CARD = "src/main/CARDi_CheckPulledOutCore.legacy.c"
    TICK = "src/main/OS_GetTick.legacy.c"
    SLEEP = "src/main/PM_GoSleepMode.legacy.c"
    EXPECTED = ("volatile unsigned int expected =\n"
                "        *(unsigned int *)(CARD_ID_SELECTOR == 0 ? 0x027ff800 : 0x027ffc00);")
    FILES = {
        CARD: "void CARDi_CheckPulledOutCore(unsigned int value) {\n    " + EXPECTED + "\n}\n",
        TICK: ("OSTick OS_GetTick(void) {\n    volatile u16 low;\n"
               "    volatile u64 overflows;\n    low = 1;\n}\n"),
        SLEEP: "void PM_GoSleepMode(unsigned int flags) {\n    volatile u32 frame;\n    frame = 1;\n}\n",
        CLZ: CLZ_TEXT,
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
        self.assertEqual(cfm.ALLOWED_INLINE_ASM, {(self.CLZ, "CountLeadingZeros", "asm { clz x, x }")})

    def test_the_three_functions_are_accepted(self):
        code, out = self._check(None, "--list")
        self.assertEqual(code, 0, out)
        self.assertIn("allowed volatile locals: 4 accepted", out)
        self.assertIn("allowed inline assembly: 1 accepted", out)
        self.assertIn(f"ACCEPTED {self.CLZ}:4: inline-asm in CountLeadingZeros: asm {{ clz x, x }}", out)
        self.assertIn(f"ACCEPTED {self.SLEEP}:2: volatile-local in PM_GoSleepMode: "
                      "volatile u32 frame;", out)

    def test_a_fourth_file_is_refused(self):
        text = self.FILES[self.SLEEP]
        for path in ("src/main/func_02000000.legacy.c", "src/usa/main/func_02000000.legacy.c",
                     "src/usa/PM_GoSleepMode.legacy.c", "src/eur/main/PM_GoSleepMode.legacy.c"):
            for allowed in (text, None):  # next to the allowed file, and in place of it
                with self.subTest(path=path, allowed=allowed):
                    self._refused({path: text, self.SLEEP: allowed}, path, "volatile u32 frame;")

    def test_the_usa_and_jpn_copies_are_accepted_once_each(self):
        copies = {path.replace("src/", f"src/{region}/"): text
                  for region in ("usa", "jpn") for path, text in self.FILES.items()}
        code, out = self._check(copies)
        self.assertEqual(code, 0, out)
        self.assertIn("allowed volatile locals: 12 accepted", out)
        for region in ("usa", "jpn"):
            path = f"src/{region}/main/PM_GoSleepMode.legacy.c"
            with self.subTest(region=region):
                twice = self.FILES[self.SLEEP].replace("frame = 1;", "{ volatile u32 frame; }")
                self._refused({path: twice}, path, "{ volatile u32 frame; }")
                # A copy does not stand in for the EUR file.
                code, out = self._check({path: self.FILES[self.SLEEP], self.SLEEP: None})
                self.assertEqual(code, 1, out)
                self.assertIn(f"UNUSED: {self.SLEEP}", out)

    def test_a_file_with_a_conditional_directive_is_refused(self):
        text = self.FILES[self.SLEEP]
        line = "    volatile u32 frame;\n"
        for changed in (text.replace(line, f"#if 0\n{line}#else\n    u32 frame;\n#endif\n"),
                        "#if 1\nvoid Other(void)\n#else\n" + text.replace(" {", "\n#endif\n{", 1),
                        "  #  ifdef X\n#endif\n" + text, "/* */ #ifndef X\n#endif\n" + text, "#elif 1\n" + text):
            with self.subTest(changed=changed):
                self._refused({self.SLEEP: changed}, self.SLEEP, "volatile u32 frame;")

    def test_a_file_with_a_macro_for_a_word_of_it_is_refused(self):
        text = self.FILES[self.SLEEP]
        for macro in ("PM_GoSleepMode Other", "frame frame, spare", "u32 unsigned short", "volatile",
                      "frame(x) x", "\\\nframe other"):
            with self.subTest(macro=macro):
                self._refused({self.SLEEP: f"#define {macro}\n" + text}, self.SLEEP, "volatile u32 frame;")
        code, out = self._check({self.SLEEP: "#define FRAME_COUNT 1\n#include <x.h>\n" + text})
        self.assertEqual(code, 0, out)

    def test_a_header_with_a_macro_for_a_word_of_it_is_refused(self):
        tick, card = "volatile u16 low;", "volatile unsigned int expected ="
        for path in ("include/tick.h", "src/main/tick.h", "libs/nitro/tick.inc"):
            for macro, file, text in (("OS_GetTick Other", self.TICK, tick), ("low x,y", self.TICK, tick),
                                      ("u16 unsigned short", self.TICK, tick),
                                      ("CARD_ID_SELECTOR 0), spare = (0", self.CARD, card)):
                with self.subTest(path=path, macro=macro):
                    self._refused({path: f"#define {macro}\n"}, file, text)
        # The value reaches a header through a macro of the file itself.
        own = "#define CARD_ID_SELECTOR MORE\n" + self.FILES[self.CARD]
        self._refused({self.CARD: own, "include/x.h": "#define MORE 0), spare = (0\n"}, self.CARD, card)
        code, out = self._check({"include/tick.h": "#define TICKS 1\n#define LOW(low) (low)\n",
                                 "src/main/other.c": "#define low x,y\n"})
        self.assertEqual(code, 0, out)

    def test_only_the_one_instruction_is_accepted(self):
        text = "asm { clz x, x }"
        for path, changed in ((self.CLZ, self.CLZ_TEXT.replace("clz x, x", "lsl x, x, #1")),
                              (self.CLZ, self.CLZ_TEXT.replace(text, "asm { clz x, x; clz x, x }")),
                              (self.CLZ, self.CLZ_TEXT.replace(text, f"{text} {text}")),
                              (self.CLZ, self.CLZ_TEXT.replace("CountLeadingZeros", "Other")),
                              (self.CLZ, "#define clz lsl\n" + self.CLZ_TEXT),
                              (self.CLZ, self.CLZ_TEXT.replace(f"    {text}\n", f"#if 1\n    {text}\n#endif\n")),
                              ("include/game/other.h", self.CLZ_TEXT), ("src/usa/game/object_size.h", self.CLZ_TEXT),
                              ("src/main/a.c", self.CLZ_TEXT)):
            with self.subTest(path=path, changed=changed):
                code, out = self._check({path: changed})
                self.assertEqual(code, 1, out)
                self.assertIn(f"NEW: inline-asm {path}: ", out)
        code, out = self._check({self.CLZ: "int x;\n"})
        self.assertEqual(code, 1, out)
        self.assertIn(f"UNUSED: {self.CLZ}: CountLeadingZeros: {text}", out)

    def test_a_macro_in_the_value_may_not_end_it(self):
        text = self.FILES[self.CARD]
        code, out = self._check({self.CARD: "#define CARD_ID_SELECTOR (*(unsigned short *)0x027ffc10)\n" + text})
        self.assertEqual(code, 0, out)
        for body in ("0) ? 0 : 0), spare = (0", "0) ? 0 : 0); volatile int spare = (0", "MORE\n#define MORE 0), spare = (0"):
            with self.subTest(body=body):
                self._refused({self.CARD: f"#define CARD_ID_SELECTOR {body}\n" + text}, self.CARD,
                              "volatile unsigned int expected =")

    def test_another_declaration_in_an_allowed_file_is_refused(self):
        for text in ("volatile u32 other;", "volatile u16 frame;", "volatile u32 frame, other;",
                     "volatile u32 frame = 1;", "volatile u32 frame[2];", "volatile u32 *reg, frame;"):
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

    def test_an_entry_that_nothing_needs_stops_the_first_fill(self):
        root = self._tree({**self.FILES, self.SLEEP: "int x;\n"})
        code, out = self._main("--root", str(root), "--write-baseline")
        self.assertEqual(code, 1, out)
        self.assertIn(f"UNUSED: {self.SLEEP}", out)
        self.assertFalse((root / "tools/fake_match_baseline.txt").exists())

    def test_an_accepted_declaration_never_enters_the_baseline(self):
        root = self._tree(self.FILES)
        self.assertEqual(self._main("--root", str(root), "--write-baseline")[0], 0)
        baseline = (root / "tools/fake_match_baseline.txt").read_text(encoding="utf-8")
        self.assertNotIn("volatile-local\t", baseline)


if __name__ == "__main__":
    unittest.main()
