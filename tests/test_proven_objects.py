"""Checks on the extra object lines used while planning a regional port."""

import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "tools"))

import proven_objects as po  # noqa: E402


class TestPending(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        config = self.root / "config/usa/arm9"
        config.mkdir(parents=True)
        (config / "symbols.txt").write_text(
            "Read kind:function(arm,size=0x8) addr:0x02100000\n"
            "cards kind:data(any) addr:0x02100008\npart kind:data(any) addr:0x0210000c\n", encoding="utf-8")
        (config / "relocs.txt").write_text(
            "from:0x02100000 kind:load to:0x02100008 module:main\n", encoding="utf-8")
        (config / "delinks.txt").write_text(
            "    .data start:0x02100008 end:0x02100010\n"
            "a.c:\n    .data start:0x02100008 end:0x0210000c\n"
            "b.c:\n    .data start:0x0210000c end:0x02100010\n", encoding="utf-8")
        self.current = config.parent / po.FILE_NAME
        self.pending = self.root / "pending.tsv"
        self.row = "main\tcards\t0x02100008\t0x02100010\tRead uses 0x8 bytes\n"

    def test_bad_evidence_is_rejected_before_planning(self):
        for wrong, reason in (("Other", "no function that loads"), ("Read uses 0x4 bytes", "evidence says 0x4")):
            self.pending.write_text("# additions\n" + self.row.replace("Read uses 0x8 bytes", wrong), encoding="utf-8")
            with self.assertRaisesRegex(po.ProvenObjectsError, f"pending.tsv:2: .*{reason}"):
                po.load(self.root, "usa", pending=self.pending, deferred=[])

    def test_pending_and_current_lines_cannot_overlap(self):
        self.current.write_text("main\tcards\t0x02100008\t0x0210000c\tRead\n", encoding="utf-8")
        self.pending.write_text(self.row, encoding="utf-8")
        with self.assertRaisesRegex(po.ProvenObjectsError, "overlaps cards"):
            po.load(self.root, "usa", pending=self.pending, deferred=[])

    def test_the_existing_file_is_always_checked_strictly(self):
        self.current.write_text(self.row, encoding="utf-8")
        self.pending.write_text("", encoding="utf-8")
        with self.assertRaisesRegex(po.ProvenObjectsError, "proven_objects.txt:1: cards goes past"):
            po.load(self.root, "usa", pending=self.pending, deferred=[])

    def test_a_size_does_not_allow_a_pending_object_in_assembly_to_swallow_c_data(self):
        self.pending.write_text(self.row, encoding="utf-8")
        delinks = self.current.parent / "arm9/delinks.txt"
        delinks.write_text("a.s:\n    .data start:0x02100008 end:0x0210000c\n"
                           "b.c:\n    .data start:0x0210000c end:0x02100010\n", encoding="utf-8")
        deferred = []
        objects = po.load(self.root, "usa", pending=self.pending, deferred=deferred)
        self.assertEqual(deferred, objects)
        with self.assertRaisesRegex(po.ProvenObjectsError, "swallows data that b.c defines"):
            po.load(self.root, "usa", pending=self.pending, planned={})

    def test_an_inner_file_must_go_even_when_the_owner_reaches_the_end(self):
        self.pending.write_text(self.row.replace(" uses 0x8 bytes", ""), encoding="utf-8")
        delinks = self.current.parent / "arm9/delinks.txt"
        whole = "a.c:\n    .data start:0x02100008 end:0x02100010\n"
        both = whole + "b.c:\n    .data start:0x0210000c end:0x02100010\n"
        delinks.write_text(both, encoding="utf-8")
        deferred = []
        objects = po.load(self.root, "usa", pending=self.pending, deferred=deferred)
        self.assertEqual(deferred, objects)
        with self.assertRaisesRegex(po.ProvenObjectsError, "swallows data that b.c defines"):
            po.load(self.root, "usa", pending=self.pending, planned={delinks: both})
        self.assertEqual(po.load(self.root, "usa", pending=self.pending, planned={delinks: whole}), objects)
