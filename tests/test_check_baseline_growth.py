"""Tests for tools/check_baseline_growth.py: a baseline may only shrink.

Each test builds a throwaway git repository, commits a base baseline, changes
the working-tree file, and runs the check the way CI does."""

from __future__ import annotations

import contextlib
import io
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

_TOOLS = Path(__file__).resolve().parent.parent / "tools"
sys.path.insert(0, str(_TOOLS))

import baseline_file  # noqa: E402
import baseline_renames  # noqa: E402
import check_baseline_growth as cbg  # noqa: E402

NAME = "tools/reference_baseline.txt"
V2 = "# format: 2\n"


def entry(unit: str, offset: int, region: str = "eur") -> str:
    return f"{region}\t{unit}\tmissing-reloc\t.data+0x{offset:x} original ABS32 sym built none\n"


class RepoCase(unittest.TestCase):
    def _repo(self, base_text: str) -> Path:
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        root = Path(tmp.name)
        (root / "tools").mkdir()
        (root / NAME).write_text(base_text, encoding="utf-8", newline="\n")
        for cmd in (["init", "-q"], ["add", "."],
                    ["-c", "user.name=t", "-c", "user.email=t@example.invalid",
                     "commit", "-q", "-m", "base"]):
            subprocess.run(["git", *cmd], cwd=root, check=True, capture_output=True)
        return root

    def _run(self, root: Path, new_text: str, base: str = "HEAD") -> tuple[int, str]:
        (root / NAME).write_text(new_text, encoding="utf-8", newline="\n")
        out = io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(out):
            code = cbg.main(["--base", base, "--root", str(root), "--file", NAME])
        return code, out.getvalue()


class TestGrowth(RepoCase):
    def test_unchanged_passes(self):
        base = V2 + entry("src/a.c", 4) + entry("src/a.c", 8)
        root = self._repo(base)
        self.assertEqual(self._run(root, base)[0], 0)

    def test_an_added_entry_fails(self):
        base = V2 + entry("src/a.c", 4)
        root = self._repo(base)
        code, out = self._run(root, base + entry("src/b.c", 4))
        self.assertEqual(code, 1)
        self.assertIn("ADDED: eur\tsrc/b.c", out)

    def test_a_swapped_entry_in_one_unit_fails(self):
        root = self._repo(V2 + entry("src/a.c", 4) + entry("src/a.c", 8))
        code, out = self._run(root, V2 + entry("src/a.c", 4) + entry("src/a.c", 12))
        self.assertEqual(code, 1)
        self.assertIn("ADDED: eur\tsrc/a.c\tmissing-reloc\t.data+0xc", out)

    def test_removing_an_entry_passes_and_records_nothing(self):
        root = self._repo(V2 + entry("src/a.c", 4) + entry("src/a.c", 8))
        code, out = self._run(root, V2 + entry("src/a.c", 4))
        self.assertEqual(code, 0, out)
        self.assertIn("0 added", out)

    def test_emptying_the_baseline_passes(self):
        root = self._repo(V2 + entry("src/a.c", 4))
        self.assertEqual(self._run(root, V2)[0], 0)

    def test_format_one_base_allows_the_same_counts_and_no_more(self):
        legacy = "eur\tsrc/a.c\tmissing-reloc\t2\nvolatile-local\tsrc/b.c\t1\n"
        root = self._repo(legacy)
        migrated = V2 + entry("src/a.c", 4) + entry("src/a.c", 8) \
            + "volatile-local\tsrc/b.c\t1\tvolatile int x;\n"
        self.assertEqual(self._run(root, migrated)[0], 0)
        code, out = self._run(root, migrated + entry("src/a.c", 12))
        self.assertEqual(code, 1)
        self.assertIn("ADDED", out)
        code, _ = self._run(root, migrated + entry("src/c.c", 4))
        self.assertEqual(code, 1)

    def test_a_format_one_new_file_is_refused(self):
        root = self._repo(V2)
        code, out = self._run(root, "eur\tsrc/a.c\tmissing-reloc\t1\n")
        self.assertEqual(code, 1)
        self.assertIn("not a format-2 baseline", out)

    def test_comparison_is_against_the_merge_base_not_the_tip(self):
        base = V2 + entry("src/a.c", 4)
        root = self._repo(base)
        git = ["git", "-c", "user.name=t", "-c", "user.email=t@example.invalid"]
        subprocess.run([*git, "checkout", "-q", "-b", "feature"], cwd=root, check=True)
        subprocess.run([*git, "checkout", "-q", "-b", "main2", "HEAD~0"], cwd=root, check=True)
        # main moves on and gains an entry; the feature branch, cut earlier, does not.
        (root / NAME).write_text(base + entry("src/m.c", 4), encoding="utf-8", newline="\n")
        subprocess.run([*git, "commit", "-qam", "main adds"], cwd=root, check=True)
        subprocess.run([*git, "checkout", "-q", "feature"], cwd=root, check=True)
        self.assertEqual(self._run(root, base, base="main2")[0], 0)
        code, _ = self._run(root, base + entry("src/f.c", 4), base="main2")
        self.assertEqual(code, 1)

    def test_a_file_absent_at_the_base_is_introduced_not_compared(self):
        root = self._repo(V2)
        subprocess.run(["git", "rm", "-q", "-f", NAME], cwd=root, check=True)
        subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@example.invalid",
                        "commit", "-qm", "drop"], cwd=root, check=True)
        subprocess.run(["git", "checkout", "-q", "-b", "later"], cwd=root, check=True)
        # HEAD no longer has the file: the introduction case.
        (root / "tools").mkdir(exist_ok=True)
        (root / NAME).write_text(V2 + entry("src/a.c", 4), encoding="utf-8", newline="\n")
        code, out = self._run(root, V2 + entry("src/a.c", 4), base="HEAD")
        self.assertEqual(code, 0, out)
        self.assertIn("introduced by this change", out)

    def test_a_missing_base_is_an_input_error(self):
        root = self._repo(V2)
        code, _ = self._run(root, V2, base="no-such-ref")
        self.assertEqual(code, 2)


def finding(unit: str, site: str, original: str, built: str = "none",
            kind: str = "missing-reloc", region: str = "eur") -> str:
    return f"{region}\t{unit}\t{kind}\t{site} original {original} built {built}\n"


SYMBOLS = {
    "func_02000000": ("function(arm,size=0x20)", 0x02000000),
    "func_02000020": ("function(arm,size=0x20)", 0x02000020),
    "func_02000040": ("function(arm,size=0x20)", 0x02000040),
    "data_02001000": ("data(any)", 0x02001000),
    "data_02001010": ("data(any)", 0x02001010),
    "data_02001020": ("bss", 0x02001020),
    "data_02001020_alias": ("bss", 0x02001020),
}
UNITS = {
    "src/main/func_02000000.c": {".text": (0x02000000, 0x02000020)},
    "src/main/func_02000020.c": {".text": (0x02000020, 0x02000040), ".data": (0x02001000, 0x02001010)},
    "src/main/func_02000040.s": {".text": (0x02000040, 0x02000060)},
}
A, B, S = UNITS                                       # the three files
D0, D1 = "ABS32 data_02001000+0x0", "ABS32 data_02001010+0x4"
LINES = {
    "a": finding(A, ".text+0x8", D0),
    "b": finding(B, ".text+0x8", D1, "ABS32 data_02001000+0x14", "wrong-target"),
    "own": finding(B, ".data+0x4", "ABS32 .text+0x10"),
    "s": finding(S, ".text+0x4", D0),
    "alias": finding(A, ".text+0xc", "ABS32 data_02001020+0x0", "ABS32 data_02001020_alias+0x0",
                     "wrong-target"),
}


class ConfigCase(RepoCase):
    """Three files and seven symbols in arm9, and the list LINES at the base."""

    def setUp(self):
        self.root = self._repo(V2)
        self.symbols = dict(SYMBOLS)
        self.units = {unit: dict(sections) for unit, sections in UNITS.items()}
        self._config()
        self._commit(V2 + "".join(LINES.values()))

    def _config(self, region: str = "eur", module: str = "arm9") -> None:
        """Write today's names as one module; the region's other modules start empty."""
        top = self.root / "config" / region / "arm9"
        for name in (".", "itcm", "dtcm", "overlays/ov000", "overlays/ov001"):
            if not (top / name / "symbols.txt").exists():
                (top / name).mkdir(parents=True, exist_ok=True)
                (top / name / "symbols.txt").write_text("")
                (top / name / "delinks.txt").write_text("")
        (top / "config.yaml").write_text(
            baseline_renames._config_yaml(region, 2).replace("*", "0123456789abcdef"), newline="\n")
        folder = self.root / "config" / region / module
        (folder / "symbols.txt").write_text("".join(
            f"{name} kind:{kind} addr:0x{address:08x}\n"
            for name, (kind, address) in self.symbols.items()), encoding="utf-8", newline="\n")
        (folder / "delinks.txt").write_text(
            "    .text       start:0x02000000 end:0x02000060 kind:code align:32\n" + "".join(
                f"\n{unit}:\n    complete\n" + "".join(
                    f"    {name} start:0x{start:08x} end:0x{end:08x}\n"
                    for name, (start, end) in sections.items())
                for unit, sections in self.units.items()), encoding="utf-8", newline="\n")

    def _commit(self, baseline: str, name: str = NAME) -> None:
        (self.root / name).write_text(baseline, encoding="utf-8", newline="\n")
        for cmd in (["add", "."], ["-c", "user.name=t", "-c", "user.email=t@example.invalid",
                                   "commit", "-q", "--allow-empty", "-m", "names"]):
            subprocess.run(["git", *cmd], cwd=self.root, check=True, capture_output=True)

    def _rename(self, **names: str) -> None:
        self.symbols = {names.get(n, n): where for n, where in self.symbols.items()}

    def _move(self, old: str, new: str) -> None:
        self.units = {new if u == old else u: where for u, where in self.units.items()}

    def _check(self, *lines: str) -> tuple[int, str]:
        self._config()
        return self._run(self.root, V2 + "".join(lines))

    def _passes(self, *lines: str) -> str:
        code, out = self._check(*lines)
        self.assertEqual(code, 0, out)
        return out

    def _fails(self, *lines: str, added: int = 1) -> None:
        code, out = self._check(*lines)
        self.assertEqual(code, 1, out)
        self.assertIn(f"{added} added", out)


class TestRenames(ConfigCase):
    """A line that only a rename changed is the same line; nothing else is."""

    # What a rename may change

    def test_a_renamed_target_is_the_same_finding(self):
        self._rename(data_02001000="Task_table")
        out = self._passes(LINES["a"].replace("data_02001000", "Task_table"),
                           LINES["b"].replace("data_02001000", "Task_table"), LINES["own"])
        self.assertIn("0 added", out)
        self.assertIn("2 renamed", out)
        self.assertIn("RENAMED: eur\tsrc/main/func_02000000.c", out)

    def test_a_better_type_in_the_same_change_is_allowed(self):
        self._rename(data_02001000="Task_table")
        self.symbols["Task_table"] = ("data(word[4])", 0x02001000)
        self._passes(LINES["a"].replace("data_02001000", "Task_table"))

    def test_a_renamed_file_is_the_same_place(self):
        self._rename(func_02000020="Task_Run")
        self._move(B, "src/main/Task_Run.c")
        self._passes(LINES["b"].replace(B, "src/main/Task_Run.c"),
                     LINES["own"].replace(B, "src/main/Task_Run.c"))

    def test_functions_collected_in_one_file(self):
        del self.units[A], self.units[B]
        self.units["src/main/task.c"] = {
            ".text": (0x02000000, 0x02000040), ".data": (0x02001000, 0x02001010)}
        at = {"a": finding("src/main/task.c", ".text+0x8", D0),
              "b": finding("src/main/task.c", ".text+0x28", D1, "ABS32 data_02001000+0x14",
                           "wrong-target"),
              "own": finding("src/main/task.c", ".data+0x4", "ABS32 .text+0x30")}
        self._passes(*at.values())
        self._fails(at["a"], at["b"].replace("0x28", "0x2c"))
        self._fails(at["own"].replace("0x30", "0x10"))         # the text that B had

    def test_two_symbols_that_swap_names(self):
        self._rename(data_02001000="data_02001010", data_02001010="data_02001000")
        swapped = LINES["a"].replace("data_02001000", "data_02001010")
        self._passes(swapped)
        self._fails(LINES["a"])                                # now the other object
        self._fails(LINES["a"], swapped)

    def test_two_files_that_swap_names(self):
        self.units[A], self.units[B] = self.units[B], self.units[A]
        self._passes(LINES["a"].replace(A, B))
        self._fails(LINES["a"])

    def test_one_of_two_names_at_an_address(self):
        self._rename(data_02001020="Task_state")
        new = LINES["alias"].replace("data_02001020+", "Task_state+")
        self._passes(new)
        self._fails(new.replace("data_02001020_alias", "Task_state"))

    def test_usa_and_jpn_have_their_own_names(self):
        for region in ("usa", "jpn"):
            with self.subTest(region=region):
                self._config(region)
                line = LINES["a"].replace("eur", region, 1)
                self._commit(V2 + LINES["a"] + line)
                self._rename(data_02001000="Task_table")
                new = line.replace("data_02001000", "Task_table")
                self._config(region)
                self.symbols = dict(SYMBOLS)                   # eur keeps the old name
                self._passes(LINES["a"], new)
                self._fails(LINES["a"].replace("data_02001000", "Task_table"), new)

    def test_the_same_address_in_two_overlays(self):
        self._config("eur", "arm9/overlays/ov001")             # the names now stand for two places
        self._commit(V2 + LINES["a"])
        self._rename(data_02001000="Task_table")
        self._config("eur", "arm9/overlays/ov001")
        self.symbols = dict(SYMBOLS)
        self._fails(LINES["a"].replace("data_02001000", "Task_table"))

    # What nobody can hide behind a rename

    def test_a_new_finding_beside_a_rename_fails(self):
        self._rename(data_02001000="Task_table")
        new = LINES["a"].replace("data_02001000", "Task_table")
        self._fails(new, finding(A, ".text+0x10", "ABS32 Task_table+0x0"))
        self._fails(new, finding(S, ".text+0x8", D1))

    def test_every_other_part_of_a_renamed_line_must_be_equal(self):
        self._rename(data_02001000="Task_table", func_02000020="Task_Run")
        self._move(B, "src/main/Task_Run.c")
        good = LINES["b"].replace("data_02001000", "Task_table").replace(B, "src/main/Task_Run.c")
        self._passes(good)
        for old, new in (
            (".text+0x8", ".text+0xc"), (".text+0x8", ".data+0x8"),         # the address
            ("data_02001010+0x4", "data_02001010+0x8"),                     # the targets
            ("data_02001010+0x4", "Task_table+0x14"), ("Task_table+0x14", "data_02001010+0x4"),
            ("Task_table+0x14", "Task_table+0x10"), ("built ABS32", "built PC24"),
            ("built ABS32 Task_table+0x14", "built none"),
            ("wrong-target", "missing-reloc"), ("eur", "usa"),              # the kind, the region
            ("Task_Run.c", "func_02000000.c"),                              # the file
        ):
            with self.subTest(old=old, new=new):
                self.assertIn(old, good)
                self._fails(good.replace(old, new, 1))          # the count is unchanged

    def test_the_old_name_used_again_for_something_else(self):
        self._rename(data_02001000="Task_table")
        self.symbols["data_02001000"] = ("data(any)", 0x02001030)
        new = LINES["a"].replace("data_02001000", "Task_table")
        self._passes(new)
        self._fails(LINES["a"])
        self._fails(new, LINES["a"])

    def test_the_line_with_the_old_name_does_not_stay_as_well(self):
        self._rename(data_02001000="Task_table")
        self._fails(LINES["a"], LINES["a"].replace("data_02001000", "Task_table"))

    def test_two_names_of_one_address_renamed_together_are_growth(self):
        one = finding(A, ".text+0x10", "ABS32 data_02001020+0x0")
        self._commit(V2 + LINES["alias"] + one)
        self._rename(data_02001020="Task_state", data_02001020_alias="Task_state_alias")
        self._fails(LINES["alias"].replace("data_02001020", "Task_state"))
        self._fails(one.replace("data_02001020", "Task_state"))

    def test_another_kind_of_symbol_is_not_a_rename(self):
        self._rename(data_02001000="Task_table")
        new = LINES["a"].replace("data_02001000", "Task_table")
        self._passes(new)
        self.symbols["Task_table"] = ("function(arm,size=0x10)", 0x02001000)
        self._fails(new)

    def test_the_same_address_in_another_overlay_is_another_place(self):
        # The same offset in a file of ov001 that covers the same addresses.
        there = "src/overlay001/func_ov001_02000000.c"
        text = f"\n{there}:\n    complete\n    .text start:0x02000000 end:0x02000020\n"
        folder = self.root / "config/eur/arm9/overlays/ov001"
        (folder / "delinks.txt").write_text(text, newline="\n")
        self._commit(V2 + LINES["a"])
        del self.units[A]
        self._fails(LINES["a"].replace(A, there))
        new = "src/main/Task_Run.c"                            # and it does not disturb a real rename
        self.units[new] = UNITS[A]
        self._passes(LINES["a"].replace(A, new))

    def test_a_place_that_two_files_claim_is_growth(self):
        new, other = "src/main/Task_Run.c", "src/main/Task_Stop.c"
        self._move(A, new)
        self._passes(LINES["a"].replace(A, new))
        self.units[other] = {".text": (0x02000000, 0x02000020)}
        for unit in (new, other):
            self._fails(LINES["a"].replace(A, unit))

    def test_an_offset_past_the_end_of_the_file_is_not_followed(self):
        past = finding(A, ".text+0x28", D0)                    # would be +0x8 of the next file
        self._commit(V2 + past)
        self._move(A, "src/main/Task_Run.c")
        self._fails(finding(B, ".text+0x8", D0))

    def test_a_file_name_that_two_modules_use_is_not_followed(self):
        text = f"\n{A}:\n    complete\n    .text start:0x021b0000 end:0x021b0020\n"
        folder = self.root / "config/eur/arm9/overlays/ov001"
        for order in ("arm9", "overlay"):
            with self.subTest(order=order):
                (folder / "delinks.txt").write_text(text, newline="\n")
                self.units = dict(UNITS)
                self._config()
                self._commit(V2 + LINES["a"])
                new = "src/main/Task_Run.c"
                if order == "arm9":
                    self._move(A, new)
                else:
                    (folder / "delinks.txt").write_text(text.replace(A, new), newline="\n")
                self._fails(LINES["a"].replace(A, new))

    def test_a_name_at_another_address_is_not_a_rename(self):
        del self.symbols["data_02001000"]
        self.symbols["Task_table"] = ("data(any)", 0x02001004)
        self._fails(LINES["a"].replace("data_02001000", "Task_table"))

    def test_a_new_name_that_two_objects_have_is_not_followed(self):
        self._rename(data_02001000="Task_table")
        (self.root / "config/eur/arm9/overlays/ov001/symbols.txt").write_text("Task_table kind:data(any) addr:0x021b0000\n", newline="\n")
        self._fails(LINES["a"].replace("data_02001000", "Task_table"))

    def test_an_old_line_does_not_cover_a_name_or_file_that_moved_away(self):
        self.symbols["data_02001000"] = ("data(any)", 0x02001030)
        self._fails(LINES["a"])
        self.symbols = dict(SYMBOLS)
        self.units[A] = {".text": (0x02000060, 0x02000080)}
        self._fails(LINES["a"])

    def test_new_c_does_not_inherit_the_finding_of_assembly(self):
        for unit in (S.replace(".s", ".c"), "src/main/Task_Run.c"):
            with self.subTest(unit=unit):
                self._move(S, unit)
                self._fails(LINES["s"].replace(S, unit))
                self._move(unit, S)

    # The fake-match list: a file, no address

    FAKES = "tools/fake_match_baseline.txt"

    def _fake(self, text: str) -> int:
        self._config()
        (self.root / self.FAKES).write_text(V2 + text, encoding="utf-8", newline="\n")
        with contextlib.redirect_stdout(io.StringIO()):
            return cbg.main(["--base", "HEAD", "--root", str(self.root), "--file", self.FAKES])

    def test_a_fake_match_follows_only_its_whole_file(self):
        line = f"volatile-local\t{A}\t1\tvolatile int x;\n"
        self._commit(V2 + line, self.FAKES)
        self.assertEqual(self._fake(line), 0)
        self.units[A], self.units[B] = self.units[B], self.units[A]
        self.assertEqual(self._fake(line), 1)                  # the name of another file now
        self.assertEqual(self._fake(line.replace(A, B)), 0)
        self.units = dict(UNITS)
        new = "src/main/Task_Run.c"
        self._move(A, new)
        good = line.replace(A, new)
        self.assertEqual(self._fake(good), 0)
        for bad in (good.replace("int x", "int y"), good.replace("\t1\t", "\t2\t"),
                    good.replace("volatile-local", "register-pin"), good + line,
                    line.replace(A, B)):
            self.assertEqual(self._fake(bad), 1, bad)
        self.units[new] = {".text": (0x02000000, 0x02000040)}
        self.assertEqual(self._fake(good), 1)
        self.units[A] = {".text": (0x02000060, 0x02000080)}
        self.assertEqual(self._fake(line), 1)

    def test_a_fake_match_does_not_go_from_assembly_to_c(self):
        line = f"volatile-local\t{S}\t1\tvolatile int x;\n"
        self._commit(V2 + line, self.FAKES)
        self._move(S, "src/main/Task_Run.s")
        self.assertEqual(self._fake(line.replace(S, "src/main/Task_Run.s")), 0)
        self._move("src/main/Task_Run.s", "src/main/Task_Run.c")
        self.assertEqual(self._fake(line.replace(S, "src/main/Task_Run.c")), 1)

    def test_a_fake_match_with_two_possible_files_is_growth(self):
        line = f"volatile-local\t{A}\t1\tvolatile int x;\n"
        self._commit(V2 + line, self.FAKES)
        new, other = "src/main/Task_Run.c", "src/main/Task_Stop.c"
        self._move(A, new)
        self.units[other] = self.units[new]
        for unit in (new, other):
            self.assertEqual(self._fake(line.replace(A, unit)), 1)

    def test_a_fake_match_does_not_go_to_another_module(self):
        line = f"volatile-local\t{A}\t1\tvolatile int x;\n"
        self._commit(V2 + line, self.FAKES)
        overlay = self.root / "config/eur/arm9/overlays/ov001/delinks.txt"
        for unit in ("src/overlay001/Task_Run.c", A):          # the same addresses in ov001
            with self.subTest(unit=unit):
                self.units = {u: where for u, where in UNITS.items() if u != A}
                overlay.write_text(
                    f"\n{unit}:\n    complete\n    .text start:0x02000000 end:0x02000020\n", newline="\n")
                self.assertEqual(self._fake(line.replace(A, unit)), 1)

    # The messages

    def test_the_messages_name_the_remedy(self):
        self._rename(data_02001000="Task_table")
        code, out = self._check(LINES["a"])
        self.assertEqual(code, 1)
        self.assertIn("OLD NAME: eur", out)
        self.assertIn("rename_symbol.py --cascade", out)
        self.assertNotIn("fix the finding", out)
        code, out = self._check(finding(A, ".text+0x10", D1))
        self.assertEqual(code, 1)
        self.assertIn("ADDED: eur", out)
        self.assertIn("fix the finding", out)
        self.assertNotIn("OLD NAME", out)


class TestConfigIsReadStrictly(ConfigCase):
    """What dsd reads and this check would not see is refused, never skipped."""

    def _refuses(self, path: str, old: str, new: str) -> None:
        self._config()
        file = self.root / "config/eur/arm9" / path
        text = file.read_bytes().decode()
        self.assertIn(old, text)
        file.write_bytes(text.replace(old, new, 1).encode())
        code, out = self._run(self.root, V2 + LINES["a"])
        self.assertEqual(code, 2, out)
        self.assertIn(f"config/eur/arm9/{path}", out)
        self.assertIn("What to do: write the line like the lines around it", out)
        if path != "config.yaml":
            self.assertRegex(out, rf"{path}:\d+: ")          # the line, also for an odd letter

    def test_the_comment_attack(self):
        """Hide the real extent of one file from the check and show it another one."""
        true_a = "    .text start:0x02000000 end:0x02000020\n"
        true_b = "    .text start:0x02000020 end:0x02000040\n"
        for new_a, new_b in (
            (true_a.replace("00020", "0002A").replace("0x02000000", "0x0200000A"), true_b),
            (true_a, true_b[:-1] + " // \f" + true_a),
        ):
            with self.subTest(a=new_a, b=new_b):
                self._config()
                file = self.root / "config/eur/arm9/delinks.txt"
                text = file.read_bytes().decode().replace(true_a, new_a).replace(true_b, new_b)
                file.write_bytes(text.encode())
                code, out = self._run(self.root, V2 + LINES["a"].replace(A, B))
                self.assertEqual(code, 2, out)
                self.assertIn("delinks.txt:", out)

    def test_the_config_yaml_attack(self):
        self._refuses("config.yaml", "  delinks: delinks.txt", "  delinks: real.txt")
        self._refuses("config.yaml", "overlays/ov001/symbols.txt", "overlays/ov000/symbols.txt")
        self._refuses("config.yaml", "overlays:", "overlays: # more")

    def test_unknown_forms_of_delinks(self):
        line = "    .text start:0x02000000 end:0x02000020"
        for new in (line + " ", line + "\r", "\t" + line, line.replace("    ", "  "),
                    line.replace(" end", "  end"), line.replace("0x02", "0X02"),
                    line.replace("20", "2A"), line + "\u2028", line + "\n" + line, line + " align:4",
                    line.replace(".text", ".other"), "# " + line, "// " + line):
            with self.subTest(new=new):
                self._refuses("delinks.txt", line, new)
        for new in (A + ": ", A + " :", "./" + A, A.replace("main/", "main/../main/"),
                    A.replace("main/", "main//"), A.replace("/", "\\"), A + ".txt", "/" + A,
                    A.replace("func", "f\u00fcnc")):
            with self.subTest(new=new):
                self._refuses("delinks.txt", A + ":", new if ":" in new or " " in new else new + ":")

    def test_unknown_forms_of_symbols(self):
        line = "data_02001000 kind:data(any) addr:0x02001000"
        for new in (line + " ", line + " // x", " " + line, line.replace(" kind", "  kind"),
                    line.replace("0x02001000", "0x0200100A"), line.replace("0x02001000", "33558528"),
                    line + "\f" + line, line + " addr:0x02001010", line.replace("(any)", "(what)"),
                    "// " + line, line.replace("data_", "d\u00e4ta_")):
            with self.subTest(new=new):
                self._refuses("symbols.txt", line, new)

    def test_unknown_missing_and_unlisted_files(self):
        self._config()
        for name in ("real.txt", "overlays/ov002/symbols.txt", "overlays/ov002/delinks.txt",
                     "Copy of symbols.txt"):
            with self.subTest(name=name):
                file = self.root / "config/eur/arm9" / name
                file.parent.mkdir(exist_ok=True)
                file.write_text("")
                self.assertEqual(self._run(self.root, V2)[0], 2)
                file.unlink()
        self.assertEqual(self._run(self.root, V2)[0], 0)
        lists = ("proven_objects.txt", "file_name_blocks.txt")  # known, but only at the top of a region
        for name, code in (*((name, 0) for name in lists), *((f"arm9/{name}", 2) for name in lists),
                           ("file_name_blocks.txt.bak", 2)):
            with self.subTest(name=name):
                file = self.root / "config/eur" / name
                file.write_text("")
                self.assertEqual(self._run(self.root, V2)[0], code)
                file.unlink()
        for name in ("config.yaml", "itcm/symbols.txt", "overlays/ov001/delinks.txt"):
            with self.subTest(name=name):
                file = self.root / "config/eur/arm9" / name
                text = file.read_bytes()
                file.unlink()
                for staged in (False, True):                   # gone from the disk, then from git
                    if staged:
                        subprocess.run(["git", "add", "-A"], cwd=self.root, check=True, capture_output=True)
                    code, out = self._run(self.root, V2)
                    self.assertEqual(code, 2, out)
                self.assertIn("missing or unexpected", out)
                file.write_bytes(text)


class TestRealBaselines(unittest.TestCase):
    def test_every_committed_line_has_a_known_place_and_target(self):
        root = Path(__file__).resolve().parent.parent
        now = baseline_renames.from_disk(root)
        for entry in baseline_file.load(root / NAME):
            region = now[entry[0]]
            self.assertIsNotNone(region.unit(entry[1]), entry)
            for reloc in baseline_renames._RELOC_RE.finditer(entry[3]):
                self.assertTrue(reloc[2] in region.unit(entry[1])[1]
                                or len(region.symbols.get(reloc[2], [])) == 1, entry)

    def test_the_committed_baselines_are_format_two(self):
        root = Path(__file__).resolve().parent.parent
        for name in cbg.DEFAULT_FILES:
            text = (root / name).read_text(encoding="utf-8")
            self.assertIn("# format: 2", text.splitlines(), name)


if __name__ == "__main__":
    unittest.main()
