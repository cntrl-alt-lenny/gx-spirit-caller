"""Tests for tools/check_relocs_kept.py: a relocation of the original may not disappear.

Each test commits a small config/ in a throwaway git repository, changes the
working tree and runs the check the way CI does."""

from __future__ import annotations

import contextlib
import io
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

_ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(_ROOT / "tools"))

import check_relocs_kept as crk  # noqa: E402

MAIN = "config/eur/arm9/relocs.txt"
OVERLAY = "config/eur/arm9/overlays/ov001/relocs.txt"
YAML = "config/eur/arm9/config.yaml"
CALL = "from:0x02000010 kind:arm_call to:0x02000100 module:main"
OPEN = "from:0x02000014 kind:arm_call to:0x021b0000 module:none"
EITHER = "from:0x02000018 kind:load to:0x021b0000 module:overlays(1,2)"
CONST = "from:0x0200001c kind:link_time_const(ARM9_CTOR_START)"
LINES = (CALL, OPEN, EITHER, CONST)


class TestRelocsKept(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self._write(MAIN, *LINES)
        self._write(OVERLAY, CALL)
        self._write(YAML, "main_module:", "  hash: 0123456789abcdef", "  relocations: relocs.txt")
        for n in (1, 2, 3):
            self._write(f"config/eur/arm9/overlays/ov{n:03}/symbols.txt",
                        "func_x kind:function(arm,size=0x4) addr:0x021b0000" if n < 3 else "")
        self._git("init", "-q")
        self._git("config", "core.autocrlf", "false")
        self._commit()

    def _git(self, *args: str) -> None:
        subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@example.invalid", *args],
                       cwd=self.root, check=True, capture_output=True)

    def _commit(self) -> None:
        self._git("add", "-A")
        self._git("commit", "-q", "-m", "state")

    def _write(self, name: str, *lines: str) -> None:
        path = self.root / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes("".join(f"{line}\n" for line in lines).encode())

    def _check(self, code: int, base: str = "HEAD") -> str:
        out = io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(out):
            got = crk.main(["--base", base, "--root", str(self.root)])
        self.assertEqual(got, code, out.getvalue())
        return out.getvalue()

    def _except(self, old: str, new: str, reason: str = "a table of numbers", name: str = MAIN) -> None:
        self._write(crk.EXCEPTIONS, "# comment", "\t".join((name, old, new, reason)))

    def test_nothing_changed_or_only_new_lines(self):
        self._check(0)
        self._write(MAIN, "from:0x02000008 kind:load to:0x02000200 module:main", *reversed(LINES))
        self.assertIn("5 kept", self._check(0))

    def test_every_deleted_line_is_red(self):
        for line in LINES:
            with self.subTest(line=line):
                self._write(MAIN, *(other for other in LINES if other != line))
                self.assertIn(f"LOST: {MAIN}: {line} -> gone", self._check(1))

    def test_the_same_line_in_another_file_does_not_replace_it(self):
        self._write(OVERLAY)
        self.assertIn(f"LOST: {OVERLAY}: {CALL}", self._check(1))

    def test_a_deleted_file_is_red(self):
        (self.root / OVERLAY).unlink()
        self._check(1)

    def test_a_changed_line_is_red(self):
        for old, new in ((CALL, CALL.replace("0x02000100", "0x02000104")),
                         (CALL, CALL.replace("arm_call", "load")),
                         (CALL, CALL.replace("module:main", "module:none")),
                         (CALL, CALL.replace("from:0x02000010", "from:0x02000020")),
                         (OPEN, OPEN.replace("none", "main")),
                         (OPEN, OPEN.replace("none", "overlays(1,2)")),
                         (EITHER, EITHER.replace("overlays(1,2)", "none")),
                         (CONST, "from:0x0200001c kind:load to:0x02000100 module:main")):
            with self.subTest(new=new):
                self._write(MAIN, *(new if line == old else line for line in LINES))
                self.assertIn("1 lost", self._check(1))

    def test_an_open_overlay_may_be_named(self):
        self._write(MAIN, CALL, OPEN.replace("none", "overlay(2)"),
                    EITHER.replace("overlays(1,2)", "overlay(1)"), CONST)
        out = self._check(0)
        self.assertIn("2 overlay named", out)
        self.assertIn(f"  NAMED: {MAIN}: {OPEN} -> {OPEN.replace('none', 'overlay(2)')}\n", out)
        self.assertIn(f"  NAMED: {MAIN}: {EITHER} -> {EITHER.replace('overlays(1,2)', 'overlay(1)')}\n", out)

    def test_an_overlay_that_does_not_fit_may_not_be_named(self):
        for old, new in ((OPEN, OPEN.replace("none", "overlay(3)")),       # no symbol there
                         (OPEN, OPEN.replace("none", "overlay(9)")),       # no such overlay
                         (OPEN, OPEN.replace("none", "overlay(1)").replace("021b0000", "021b0004")),
                         (EITHER, EITHER.replace("overlays(1,2)", "overlay(3)"))):
            with self.subTest(new=new):
                self._write(MAIN, *(new if line == old else line for line in LINES))
                self._check(1)
        self._write("config/eur/arm9/overlays/ov003/symbols.txt", "x kind:bss addr:0x021b0000")
        self._write(MAIN, *(line.replace("overlays(1,2)", "overlay(3)") for line in LINES))
        self._check(1)                                                     # not one of the list

    def test_an_exception_needs_its_exact_lines_and_a_reason(self):
        self._write(MAIN, *LINES[1:])
        self._except(CALL, "-")
        self.assertIn("EXPLAINED", self._check(0))
        self._except(CALL, "-", name=OVERLAY)
        self._check(1)
        self._except(OPEN, "-")
        self._check(1)
        self._except(CALL, CALL.replace("main", "none"))
        self._check(1)
        self._except(CALL, "-", reason=" ")
        self.assertIn("reason", self._check(2))
        new = CALL.replace("module:main", "overlay(1)").replace(" overlay", " module:overlay")
        self._write(MAIN, new, *LINES[1:])
        self._except(CALL, "-")
        self._check(1)
        self._except(CALL, new)
        self._check(0)

    def test_an_offset_belongs_to_the_target(self):
        moved = EITHER.replace(" module:", " add:-0x11 module:")
        named = "from:0x02000018 kind:load to:0x021b0000 add:-0x11 module:overlay(1)"
        for new in (moved, named, moved.replace("-0x11", "0x4")):       # an open overlay does not hide it
            self._write(MAIN, CALL, OPEN, new, CONST)
            self.assertIn("add:", self._check(1))
        self._write(MAIN, CALL, OPEN, moved, CONST)
        self._commit()
        self._check(0)
        for new in (EITHER, moved.replace("-0x11", "0x11"), moved.replace("-0x11", "-0x12")):
            self._write(MAIN, CALL, OPEN, new, CONST)
            self._check(1)
        self._write(MAIN, CALL, OPEN, moved.replace("overlays(1,2)", "overlay(1)"), CONST)
        self.assertIn("NAMED", self._check(0))
        for bad in ("add:0x0", "add:17", "add:-0x", "add:0x1 add:0x2", "add: 0x1"):
            self._write(MAIN, CALL, OPEN, moved.replace("add:-0x11", bad), CONST)
            self._check(2)

    def test_an_exception_with_an_offset_keeps_the_address(self):
        old = "from:0x02000018 kind:load to:0x021b0000 module:overlay(1)"
        self._write(MAIN, CALL, OPEN, old, CONST)
        self._commit()
        line = "from:0x02000018 kind:load to:0x{} module:overlay(1)"
        same = line.format("021b0011 add:-0x11")
        for new, code in ((same, 0), (line.format("021afff0 add:0x10"), 0),
                          (line.format("021b0011 add:0x11"), 1), (line.format("021b0011 add:-0x12"), 1),
                          (line.format("021b0000 add:0x4"), 1),
                          (line.format("021b0011 add:0xffffffef"), 1),          # dsd cannot read it
                          (line.format("021b0010"), 0)):                        # no offset: as before
            with self.subTest(new=new):
                self._write(MAIN, CALL, OPEN, new, CONST)
                self._except(old, new)
                out = self._check(code)
                self.assertEqual("is another address" in out, code == 1)
        self._write(MAIN, CALL, OPEN, same, CONST)
        self._commit()                                      # the old line may have an offset, too
        for new, code in ((line.format("021b0008 add:-0x8"), 0), (line.format("021b0011 add:-0x10"), 1)):
            self._write(MAIN, CALL, OPEN, new, CONST)
            self._except(same, new)
            self._check(code)

    def test_an_unknown_form_gives_no_verdict(self):
        for new in (f"// {CALL}", f"{CALL} ", f"{CALL} // x", CALL.replace("0x02000010", "0x0200001A"),
                    f"{CALL}\r", f"{CALL}\f{CONST}", CALL.replace(" to", "  to"), CALL.replace("main", "other"),
                    f"{CALL}\n{CALL.replace('main', 'none')}"):            # two lines for one place
            with self.subTest(new=new):
                self._write(MAIN, new, *LINES[1:])
                self.assertIn("Write it like the lines around it", self._check(2))

    def test_another_file_in_config_yaml_gives_no_verdict(self):
        self._write(YAML, "main_module:", "  hash: fedcba9876543210", "  relocations: relocs.txt")
        self._check(0)
        self._write(YAML, "main_module:", "  hash: 0123456789abcdef", "  relocations: real.txt")
        self.assertIn("config.yaml", self._check(2))

    def test_the_comparison_is_with_the_merge_base(self):
        self._git("branch", "feature")
        self._write(MAIN, *LINES, "from:0x02000020 kind:load to:0x02000200 module:main")
        self._commit()
        self._git("branch", "later")
        self._git("checkout", "-q", "feature")
        self._check(0, base="later")
        self._write(MAIN, *LINES[1:])
        self._commit()                                                     # committed is no way round it
        self._check(1, base="later")
        self._check(2, base="no-such-ref")


class TestRealFiles(unittest.TestCase):
    def test_every_committed_line_is_in_the_known_form(self):
        files = sorted((_ROOT / "config").rglob("relocs.txt"))
        self.assertEqual(len(files), 81)
        now = {p.relative_to(_ROOT).as_posix(): crk.parse(p.read_bytes().decode(), p.name) for p in files}
        for (name, old), (new, _reason) in crk.read_exceptions(_ROOT / crk.EXCEPTIONS).items():
            place = crk._LINE_RE.fullmatch(old)[1]
            self.assertEqual(now[name].get(place, "-"), new, f"{name}: {old}")


if __name__ == "__main__":
    unittest.main()
