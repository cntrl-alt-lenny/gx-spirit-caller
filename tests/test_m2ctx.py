"""Tests for tools/m2ctx.py's preprocessing step, without gcc.

The script calls `gcc` on a temporary file. Here a small Python program
stands in for gcc. It runs as a process of its own, because on Windows
another process cannot read a temporary file that is still open and is
deleted on closing.
"""
import contextlib
import io
import runpy
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

M2CTX = Path(__file__).resolve().parent.parent / "tools" / "m2ctx.py"

# Prints the file it was given, as `gcc -E` would for text without directives.
READ_INPUT = "import sys; sys.stdout.write('#define __STDC__ 1\\n' + open(sys.argv[-1]).read())"
FAIL = "import sys; open(sys.argv[-1]).close(); sys.exit(1)"

SOURCE = """\
#include <nitro/types.h>
/* #include "commented_out.h" */
// #include "also_out.h"
  #  include "game/card.h"
int not_an_include;
"""


class TestPreprocess(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.source = Path(folder.name) / "unit.cpp"
        self.source.write_text(SOURCE, encoding="utf-8")
        self.context = Path(folder.name) / "unit.ctx.cpp"
        self.given = None

    def run_m2ctx(self, stand_in):
        """Run the script with `stand_in` for gcc; returns what it printed as errors."""
        real_check_output = subprocess.check_output

        def check_output(command, **kwargs):
            self.assertEqual(command[0], "gcc")
            self.given = Path(command[-1])
            return real_check_output([sys.executable, "-c", stand_in, *command[1:]], **kwargs)

        errors = io.StringIO()
        with mock.patch.object(subprocess, "check_output", check_output), \
                mock.patch.object(sys, "argv", ["m2ctx.py", str(self.source), "-f", str(self.context)]), \
                contextlib.redirect_stderr(errors):
            runpy.run_path(str(M2CTX), run_name="__main__")
        return errors.getvalue()

    def test_gcc_can_read_the_list_of_includes(self):
        self.run_m2ctx(READ_INPUT)
        # Comments are gone, and so is the compiler's own macro.
        self.assertEqual(
            self.context.read_text(encoding="utf-8").split("\n"),
            ["#include <nitro/types.h>", '#include "game/card.h"', ""],
        )
        # The language follows from the suffix.
        self.assertEqual(self.given.suffix, ".cpp")

    def test_nothing_temporary_is_left(self):
        self.run_m2ctx(READ_INPUT)
        self.assertFalse(self.given.exists())
        if self.given.parent != Path(tempfile.gettempdir()):
            self.assertFalse(self.given.parent.exists())

    def test_failure_of_gcc_is_reported(self):
        with self.assertRaises(SystemExit) as stopped:
            self.run_m2ctx(FAIL)
        self.assertEqual(stopped.exception.code, 1)
        self.assertFalse(self.context.exists())
        self.assertFalse(self.given.exists())


if __name__ == "__main__":
    unittest.main()
