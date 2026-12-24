"""Unit tests for tools/find_region_siblings.py.

Pins the v2 byte-level disambiguation logic. The integration path
(loading 3 regions' real symbol tables, running fingerprint match,
scoring HIGH/MEDIUM/LOW) is exercised by the brief 061 + brief 064
500-sample surveys; this test file pins the smaller pure-Python
units that the survey relies on so schema/algorithmic drift gets
caught at unittest time rather than after a survey re-run.

Run locally:
    python -m unittest tests.test_find_region_siblings
"""

from __future__ import annotations

import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

_TOOLS = Path(__file__).resolve().parent.parent / "tools"
sys.path.insert(0, str(_TOOLS))

import find_region_siblings  # noqa: E402
from find_region_siblings import (  # noqa: E402
    Function,
    _byte_similarity,
    _mask_relocs,
    _score,
    load_region,
    parse_relocs,
)

ROOT = _TOOLS.parent


class TestFindEurMatched(unittest.TestCase):
    def test_every_routing_tier_is_found(self):
        names = ("func_02000000.c", "func_02000004.legacy.c", "func_02000008.legacy_sp3.c",
                 "func_0200000c.sp1p2.c", "func_02000010.thumb.c")
        with tempfile.TemporaryDirectory() as tmp:
            main = Path(tmp) / "main"
            main.mkdir()
            for name in names:
                (main / name).write_text("", encoding="utf-8")
            with mock.patch.object(find_region_siblings, "SRC_DIR", Path(tmp)):
                found = find_region_siblings.find_eur_matched()
        self.assertEqual(sorted(found), [("main", 0x02000000 + 4 * i) for i in range(5)])


class TestByteSimilarity(unittest.TestCase):
    def test_empty_equal(self):
        self.assertEqual(_byte_similarity(b"", b""), 1.0)

    def test_identical(self):
        self.assertEqual(_byte_similarity(b"abc", b"abc"), 1.0)

    def test_disjoint(self):
        self.assertEqual(_byte_similarity(b"abc", b"xyz"), 0.0)

    def test_half_match(self):
        # 2 of 4 bytes equal → 0.5
        self.assertAlmostEqual(_byte_similarity(b"abcd", b"abef"), 0.5)

    def test_length_mismatch_returns_zero(self):
        self.assertEqual(_byte_similarity(b"abc", b"abcd"), 0.0)


class TestMaskRelocs(unittest.TestCase):
    def test_no_relocs_passthrough(self):
        self.assertEqual(
            _mask_relocs(b"\x01\x02\x03\x04", 0x100, []),
            b"\x01\x02\x03\x04",
        )

    def test_single_reloc_at_word_start(self):
        # Function starts at 0x100, reloc at 0x100 (offset 0).
        # The whole first 4-byte word should be zeroed.
        result = _mask_relocs(
            b"\xaa\xbb\xcc\xdd\xee\xff\x11\x22",
            0x100,
            [0x100],
        )
        self.assertEqual(result, b"\x00\x00\x00\x00\xee\xff\x11\x22")

    def test_reloc_at_two_aligned_offset(self):
        # Brief 079 D2 v2: mask 4 bytes from the actual reloc-
        # from offset (NOT 4-aligned-down). This correctly
        # handles Thumb-2 BL at 2-aligned offsets.
        # Function starts at 0x100, reloc at 0x106 → mask bytes
        # 6..9 (the 4-byte Thumb-2 BL pair).
        result = _mask_relocs(
            b"\xaa\xbb\xcc\xdd\xee\xff\x11\x22\x33\x44",
            0x100,
            [0x106],
        )
        # rel = 6; mask bytes 6..9
        self.assertEqual(
            result, b"\xaa\xbb\xcc\xdd\xee\xff\x00\x00\x00\x00",
        )

    def test_multiple_relocs(self):
        # Two relocs at start and end.
        result = _mask_relocs(
            b"\xaa\xbb\xcc\xdd\xee\xff\x11\x22",
            0x100,
            [0x100, 0x104],
        )
        self.assertEqual(result, b"\x00\x00\x00\x00\x00\x00\x00\x00")

    def test_out_of_range_reloc_ignored(self):
        # Reloc past the function end should not corrupt earlier bytes.
        result = _mask_relocs(
            b"\xaa\xbb\xcc\xdd",
            0x100,
            [0x108],  # 8 bytes past start; out of range for a 4-byte func
        )
        self.assertEqual(result, b"\xaa\xbb\xcc\xdd")


class TestScore(unittest.TestCase):
    """Cover the fingerprint scoring function's branches.

    These are the v1 fingerprint paths — v2 byte-disambiguation
    runs on top of these. Ensures we don't regress the v1 baseline.
    """

    def _func(self, addr=0x100, size=0x20, name="func_test",
              ish="arm", module="main", rank=0,
              reloc_sig=()):
        return Function(
            addr=addr, size=size, name=name, ish=ish,
            module=module, rank=rank, reloc_sig=reloc_sig,
        )

    def test_identical_relocs_high(self):
        sig = ((0, "arm_call", "main"), (12, "load", "main"))
        a = self._func(reloc_sig=sig)
        b = self._func(addr=0x200, reloc_sig=sig)
        score, _rationale, conf = _score(a, b)
        self.assertEqual(conf, "HIGH")
        self.assertEqual(score, 1.0)

    def test_no_relocs_low(self):
        a = self._func(reloc_sig=())
        b = self._func(addr=0x200, reloc_sig=())
        score, _rationale, conf = _score(a, b)
        # No relocs to compare; ish matches → LOW
        self.assertEqual(conf, "LOW")

    def test_ish_mismatch_demoted(self):
        sig = ((0, "arm_call", "main"),)
        a = self._func(ish="arm", reloc_sig=sig)
        b = self._func(addr=0x200, ish="thumb", reloc_sig=sig)
        score, _rationale, conf = _score(a, b)
        self.assertEqual(conf, "NONE")

    def test_reloc_bag_match_offsets_drift(self):
        # Same (kind, target_module) pair but different offset →
        # MEDIUM via bag-match
        a_sig = ((0, "arm_call", "main"),)
        b_sig = ((4, "arm_call", "main"),)
        a = self._func(reloc_sig=a_sig)
        b = self._func(addr=0x200, reloc_sig=b_sig)
        score, _rationale, conf = _score(a, b)
        self.assertEqual(conf, "MEDIUM")


class TestParseRelocs(unittest.TestCase):
    def test_a_line_with_an_offset_is_a_relocation(self):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "relocs.txt"
            path.write_text("from:0x02000010 kind:load to:0x02000100 add:-0x11 module:overlay(4)\n")
            self.assertEqual(parse_relocs(path), {0x02000010: [(0x02000010, "load", "overlay(4)")]})


class TestLoadRegionItcm(unittest.TestCase):
    """port-refusal-taxonomy.md Finding 5: load_region() never built an
    "itcm" module bucket, so any EUR reference to an ITCM function/data
    symbol had no candidate in ANY target region even though
    config/<region>/arm9/itcm/{symbols,relocs}.txt are committed for all
    three regions. Runs against the real repo config data (this loader
    is a filesystem reader, not a pure function — there's no fixture
    smaller than the real symbols.txt worth maintaining separately)."""

    @unittest.skipUnless(
        (ROOT / "config" / "eur" / "arm9" / "itcm" / "symbols.txt").is_file(),
        "config/eur/arm9/itcm/symbols.txt not present in this checkout",
    )
    def test_eur_itcm_module_loaded(self):
        eur = load_region("eur")
        self.assertIn("itcm", eur)
        self.assertGreater(len(eur["itcm"]), 0)

    @unittest.skipUnless(
        (ROOT / "config" / "eur" / "arm9" / "itcm" / "symbols.txt").is_file(),
        "config/eur/arm9/itcm/symbols.txt not present in this checkout",
    )
    def test_itcm_functions_have_correct_module_and_known_symbol(self):
        eur = load_region("eur")
        by_addr = {f.addr: f for f in eur["itcm"]}
        # func_01ff8180 is one of the two Finding-5 sole-blocked EUR
        # callees (referenced from src/main/func_0207c934.legacy.c and
        # Entry.c) — pin its presence and module tag directly.
        self.assertIn(0x01ff8180, by_addr)
        func = by_addr[0x01ff8180]
        self.assertEqual(func.module, "itcm")
        self.assertEqual(func.size, 0x58)

    @unittest.skipUnless(
        (ROOT / "config" / "usa" / "arm9" / "itcm" / "symbols.txt").is_file(),
        "config/usa/arm9/itcm/symbols.txt not present in this checkout",
    )
    def test_usa_itcm_module_loaded_too(self):
        # Finding 5 blocks USA and JPN identically — the target regions
        # need the same itcm coverage as the EUR source side.
        usa = load_region("usa")
        self.assertIn("itcm", usa)
        self.assertGreater(len(usa["itcm"]), 0)


if __name__ == "__main__":
    unittest.main()
