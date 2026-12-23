from __future__ import annotations

import csv
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))

import park_one  # noqa: E402
import record_shipped  # noqa: E402


class TestRecordShipped(unittest.TestCase):
    def test_record_shipped_writes_explicit_attempts(self) -> None:
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            c_rel = "src/main/func_02000020.c"
            delinks = root / "config/eur/arm9/delinks.txt"
            ledger = root / "docs/ledger/attempts.tsv"
            (root / c_rel).parent.mkdir(parents=True)
            delinks.parent.mkdir(parents=True)
            ledger.parent.mkdir(parents=True)
            (root / c_rel).write_text("shipped source\n", encoding="utf-8")
            delinks.write_text(
                f"{c_rel}:\n"
                "    complete\n"
                "    .text start:0x02000020 end:0x02000038\n",
                encoding="utf-8",
            )
            ledger.write_text(
                "addr\tmodule\ttext_size\ttier\tshape\tresult\tmatch_pct\t"
                "park_class\tpark_family\tbrief\tattempts\n",
                encoding="utf-8",
            )

            with patch.object(record_shipped, "ROOT", root), patch.object(
                record_shipped, "_is_already_applied", return_value=delinks
            ), patch.object(park_one, "ROOT", root):
                result = record_shipped.record_shipped(
                    c_rel, "eur", brief="brief-ship", attempts=3,
                )

            self.assertEqual(result, 0)
            with ledger.open(newline="", encoding="utf-8") as stream:
                row = list(csv.DictReader(stream, delimiter="\t"))[0]
            self.assertEqual(row["result"], "shipped")
            self.assertEqual(row["attempts"], "3")

    def test_cpp_file_is_recorded_in_the_default_tier(self) -> None:
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            c_rel = "src/overlay002/func_ov002_02000020.cpp"
            delinks = root / "config/eur/arm9/overlays/ov002/delinks.txt"
            ledger = root / "docs/ledger/attempts.tsv"
            delinks.parent.mkdir(parents=True)
            ledger.parent.mkdir(parents=True)
            delinks.write_text(
                f"{c_rel}:\n    complete\n    .text start:0x02000020 end:0x02000038\n",
                encoding="utf-8",
            )
            ledger.write_text(
                "addr\tmodule\ttext_size\ttier\tshape\tresult\tmatch_pct\t"
                "park_class\tpark_family\tbrief\tattempts\n",
                encoding="utf-8",
            )

            with patch.object(record_shipped, "ROOT", root), patch.object(
                record_shipped, "_is_already_applied", return_value=delinks
            ), patch.object(park_one, "ROOT", root):
                result = record_shipped.record_shipped(c_rel, "eur", brief="brief-ship")
                refused = record_shipped.record_shipped(c_rel, "eur", tier="legacy")

            self.assertEqual((result, refused), (0, 1))
            with ledger.open(newline="", encoding="utf-8") as stream:
                rows = list(csv.DictReader(stream, delimiter="\t"))
            self.assertEqual(
                [(r["addr"], r["module"], r["text_size"], r["tier"]) for r in rows],
                [("0x02000020", "ov002", "24", "default")],
            )

    def test_multi_function_file_gets_one_row_per_function(self) -> None:
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            c_rel = "src/main/func_02000020.c"
            delinks = root / "config/eur/arm9/delinks.txt"
            ledger = root / "docs/ledger/attempts.tsv"
            delinks.parent.mkdir(parents=True)
            ledger.parent.mkdir(parents=True)
            delinks.write_text(
                "    .text start:0x02000000 end:0x02000100 kind:code align:32\n"
                "\n"
                f"{c_rel}:\n"
                "    complete\n"
                "    .text start:0x02000020 end:0x02000060\n"
                "    .bss start:0x02000200 end:0x02000208\n",
                encoding="utf-8",
            )
            delinks.with_name("symbols.txt").write_text(
                "func_02000020 kind:function(arm,size=0x18) addr:0x02000020\n"
                "func_02000038 kind:function(arm,size=0x20) addr:0x02000038\n"
                "func_02000058 kind:function(arm,size=0x8) addr:0x02000058\n"
                "func_02000060 kind:function(arm,size=0x4) addr:0x02000060\n",
                encoding="utf-8",
            )
            ledger.write_text(
                "addr\tmodule\ttext_size\ttier\tshape\tresult\tmatch_pct\t"
                "park_class\tpark_family\tbrief\tattempts\n",
                encoding="utf-8",
            )

            with patch.object(record_shipped, "ROOT", root), patch.object(
                record_shipped, "_is_already_applied", return_value=delinks
            ), patch.object(park_one, "ROOT", root):
                result = record_shipped.record_shipped(
                    c_rel, "eur", brief="brief-ship",
                )

            self.assertEqual(result, 0)
            with ledger.open(newline="", encoding="utf-8") as stream:
                rows = list(csv.DictReader(stream, delimiter="\t"))
            self.assertEqual(
                [(r["addr"], r["text_size"], r["result"]) for r in rows],
                [
                    ("0x02000020", "24", "shipped"),
                    ("0x02000038", "32", "shipped"),
                    ("0x02000058", "8", "shipped"),
                ],
            )

    def _ship(self, c_name: str, *arguments: str) -> tuple[int, list[dict[str, str]]]:
        """Run the command line on one shipped file; return its exit code and
        the ledger rows."""
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            c_rel = f"src/main/{c_name}"
            delinks = root / "config/eur/arm9/delinks.txt"
            ledger = root / "docs/ledger/attempts.tsv"
            delinks.parent.mkdir(parents=True)
            ledger.parent.mkdir(parents=True)
            delinks.write_text(
                f"{c_rel}:\n"
                "    complete\n"
                "    .text start:0x02000020 end:0x02000038\n",
                encoding="utf-8",
            )
            ledger.write_text(
                "addr\tmodule\ttext_size\ttier\tshape\tresult\tmatch_pct\t"
                "park_class\tpark_family\tbrief\tattempts\n",
                encoding="utf-8",
            )
            with patch.object(record_shipped, "ROOT", root), patch.object(
                record_shipped, "_is_already_applied", return_value=delinks
            ), patch.object(park_one, "ROOT", root):
                result = record_shipped.main([c_rel, *arguments])
            with ledger.open(newline="", encoding="utf-8") as stream:
                return result, list(csv.DictReader(stream, delimiter="\t"))

    def test_tier_comes_from_the_file_suffix(self) -> None:
        for c_name, tier in (
            ("func_02000020.c", "default"),
            ("func_02000020.legacy.c", "legacy"),
            ("func_02000020.legacy_sp3.c", "legacy_sp3"),
            ("func_02000020.sp1p2.c", "sp1p2"),
            ("func_02000020.thumb.c", "thumb"),
        ):
            for arguments in ((), ("--tier", tier)):
                with self.subTest(c_name=c_name, arguments=arguments):
                    result, rows = self._ship(c_name, *arguments)
                    self.assertEqual(result, 0)
                    self.assertEqual([row["tier"] for row in rows], [tier])

    def test_contradicting_tier_is_refused(self) -> None:
        for c_name, tier in (
            ("func_02000020.legacy.c", "default"),
            ("func_02000020.legacy_sp3.c", "legacy"),
            ("func_02000020.c", "legacy_sp3"),
            ("func_02000020.sp1p2.c", "default"),
        ):
            with self.subTest(c_name=c_name, tier=tier):
                result, rows = self._ship(c_name, "--tier", tier)
                self.assertEqual(result, 1)
                self.assertEqual(rows, [])
