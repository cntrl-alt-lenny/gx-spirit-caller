"""Unit tests for tools/check_link_layout.py."""

from __future__ import annotations

import contextlib
import io
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "tools"))

import check_link_layout  # noqa: E402

SYMBOLS = """\
Main_Init kind:function(arm,size=0x10) addr:0x02000000
gFirst kind:bss addr:0x02000100
gSecond kind:bss addr:0x02000104
gThird kind:bss addr:0x02000108
"""
OVERLAY = "gFirst kind:bss addr:0x021c0000\n"


def placed(address: int, name: str, section: str = ".bss") -> str:
    return f"  {address:08X} 00000004 {section}    {name}\t({name}.o)\n"


class TestCheckLinkLayout(unittest.TestCase):
    def run_check(self, link_map: str | None, *regions: str) -> tuple[int, str]:
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            for where, text in (("arm9", SYMBOLS), ("arm9/overlays/ov000", OVERLAY)):
                (root / "config/eur" / where).mkdir(parents=True)
                (root / "config/eur" / where / "symbols.txt").write_text(text, encoding="utf-8")
            if link_map is not None:
                (root / "build/eur").mkdir(parents=True)
                (root / "build/eur/arm9.o.xMAP").write_text(link_map, encoding="utf-8")
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                code = check_link_layout.main(["--root", folder, *(f"--version={r}" for r in regions or ("eur",))])
            return code, out.getvalue()

    def test_everything_in_its_place(self):
        code, out = self.run_check(placed(0x2000000, "Main_Init", ".text") + placed(0x2000100, "gFirst")
                                   + placed(0x2000104, "gSecond"))
        self.assertEqual(code, 0, out)
        self.assertIn("3 symbols compared, 0 misplaced", out)

    def test_two_bytes_too_early_is_found_once_for_all_behind_it(self):
        code, out = self.run_check(placed(0x2000100, "gFirst") + placed(0x2000102, "gSecond")
                                   + placed(0x2000106, "gThird"))
        self.assertEqual(code, 1)
        self.assertIn(".bss gSecond (gSecond.o): 0x02000104, linked at 0x02000102", out)
        self.assertNotIn("gThird", out)
        self.assertIn("and 1 more", out)
        self.assertIn("2 misplaced", out)

    def test_code_counts_too(self):
        self.assertEqual(self.run_check(placed(0x2000004, "Main_Init", ".text"))[0], 1)

    def test_a_name_that_an_overlay_has_too_may_be_at_either_place(self):
        self.assertEqual(self.run_check(placed(0x21C0000, "gFirst"))[0], 0)
        self.assertEqual(self.run_check(placed(0x21C0004, "gFirst"))[0], 1)

    def test_names_of_the_compiler_are_not_judged(self):
        self.assertEqual(self.run_check(placed(0x2000100, "gFirst") + placed(0x2000050, "slots$12"))[0], 0)

    def test_missing_inputs_are_no_verdict(self):
        self.assertEqual(self.run_check(None)[0], 2)
        self.assertEqual(self.run_check(placed(0x2000050, "slots$12"))[0], 2)
        self.assertEqual(self.run_check(placed(0x2000100, "gFirst"), "eur", "usa")[0], 2)


if __name__ == "__main__":
    unittest.main()
