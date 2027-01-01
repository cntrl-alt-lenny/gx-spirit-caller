"""Tests for tools/region_sync.py: a name goes by the proven map only, what is ambiguous is refused,
and nothing is called proven that differs from the original."""

from __future__ import annotations

import contextlib
import io
import json
import os
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "tools"))
sys.path.insert(0, str(Path(__file__).resolve().parent))

import region_sync as rs  # noqa: E402
from region_sync_objects import BASE, code, mapped, region, small_elf  # noqa: E402


class TestMap(unittest.TestCase):
    def test_the_only_changed_callee_needs_two_other_proven_calls(self):
        def build(name, shift, second):
            words = (0xe5910030 - shift, 0xeb000000, 0xe5912034 - shift, 0xeb000000, 0xeb000000)
            refs = [(BASE, "arm_call", BASE + 8), (BASE + 12, "arm_call", BASE + 28),
                    (BASE + 20, "arm_call", BASE + second), (BASE + 24, "arm_call", BASE + 44)]
            return region(name, [("Root", 0, code(1)), ("Setup", 0, struct.pack("<5I", *words)),
                                 ("First", 0, code(8)), ("Next", 0, code(11)),
                                 ("Init", 0, code(33 + shift))], refs)
        for second, ok in ((36, True), (28, False)):
            names = mapped(build("eur", 0, 36), build("usa", 8, second))
            self.assertEqual(names.name("Init"), "Init" if ok else None)

    def test_one_extra_load_record_must_be_the_same_literal_in_the_original(self):
        def make(name, last, kind):
            words = (0xe59f0000, 0xe12fff1e, BASE + 64, last)
            refs = [(BASE, "arm_call", BASE + 8), (BASE + 16, "load", BASE + 64)]
            if kind:
                refs.append((BASE + 20, kind, BASE))
            return region(name, [("Root", 0, code(1)), ("Read", 0, struct.pack("<4I", *words))],
                          refs, [("buffer", BASE + 64)])
        for last, kind, ok in ((BASE, "load", True), (BASE + 8, "load", False), (BASE, "arm_call", False)):
            mapping, equal, _ = rs.map_addresses(make("eur", BASE, kind), make("usa", last, ""))
            self.assertEqual(("main", BASE + 64) in mapping, ok)
            self.assertNotIn(("main", BASE + 8), equal)

    def test_extra_load_cannot_hide_a_different_callee(self):
        def make(name, called, state, duplicate):
            words = (0xe59f000c, 0xe59f100c, 0xeb000000, 0xe12fff1e, 0, state, BASE + 40)
            refs = [(BASE, "arm_call", BASE + 12), (BASE + 20, "arm_call", BASE + called),
                    (BASE + 32, "load", state)]
            if duplicate:
                refs.append((BASE + 4, "arm_call", BASE + 40))
            if name == "eur":
                refs.append((BASE + 36, "load", BASE + 40))
            return region(name, [("Root", 0, code(1, 3)), ("Wrapper", 0, struct.pack("<7I", *words)),
                                 ("Read", 0, code(8)), ("Write", 0, code(8 if duplicate else 11))],
                          refs, [("state", state)])
        for duplicate in (False, True):
            for called in (40, 48):
                names = mapped(make("eur", 40, BASE + 64, duplicate), make("usa", called, BASE + 80, duplicate))
                self.assertEqual(names.map["main", BASE + 40], ("main", BASE + 40))
                self.assertEqual(names.name("state"), "state" if called == 40 else None)

    def test_a_referenced_caller_with_shifted_fields_can_still_prove_a_callback(self):
        def build(name, shift, last, referenced=True):
            words = (0xe5910030 - shift, 0xeb000000, 0xe5912034 - last, 0xe59f0000, 0xeb000000, 0)
            refs = [(BASE + 12, "arm_call", BASE + 32), (BASE + 24, "arm_call", BASE + 40),
                    (BASE + 28, "load", BASE + 48)]
            if referenced:
                refs.append((BASE, "arm_call", BASE + 8))
            return region(name, [("Root", 0, code(1)), ("Setup", 0, struct.pack("<6I", *words)),
                                 ("Init", 0, code(8)), ("Set", 0, code(11)),
                                 ("Callback", 0, code(33 + shift))], refs)
        eur = build("eur", 0, 0)
        for shift, last, referenced, expected in ((8, 8, True, True), (8, 4, True, False), (8, 8, False, False)):
            mapping, equal, _ = rs.map_addresses(eur, build("usa", shift, last, referenced))
            self.assertEqual(("main", BASE + 48) in mapping, expected)
            self.assertNotIn(("main", BASE + 8), equal)

    def test_shifted_fields_cannot_hide_a_known_conflicting_call(self):
        def build(name, shift, third):
            words = (0xe5910030 - shift, 0xe5912034 - shift, 0xe59f0008, 0xeb000000, 0xeb000000, 0xeb000000, 0)
            refs = [(BASE, "arm_call", BASE + 8), (BASE + 20, "arm_call", BASE + 36),
                    (BASE + 24, "arm_call", BASE + 44), (BASE + 28, "arm_call", BASE + third),
                    (BASE + 32, "load", BASE + 96)]
            return region(name, [("Root", 0, code(1)), ("Setup", 0, struct.pack("<7I", *words)),
                                 ("Init", 0, code(8)), ("Set", 0, code(11)),
                                 ("Read", 0, code(14)), ("Write", 0, code(17))], refs, [("state", BASE + 96)])
        for third in (52, 60):
            names = mapped(build("eur", 0, 52), build("usa", 8, third))
            self.assertEqual(names.name("state"), "state" if third == 52 else None)

    def test_a_changed_function_needs_a_matching_prefix_through_two_proven_calls(self):
        def build(name, extra, register=0, second=16):
            words = (0xe59f0008 + extra * 4 + register, 0xeb000000, 0xe3a02064, 0xeb000000, *([1] * extra), 0)
            return region(name, [("Root", 0, code(1)), ("Clear", 0, code(8)), ("Set", 0, code(11)),
                                 ("Setup", 0, struct.pack(f"<{len(words)}I", *words))],
                          [(BASE, "arm_call", BASE + 24), (BASE + 28, "arm_call", BASE + 8),
                           (BASE + 36, "arm_call", BASE + second), (BASE + 40 + extra * 4, "load", BASE + 96)],
                          [("buffer", BASE + 96)])
        for register in (0, 0x1000):
            names = mapped(build("eur", 0), build("usa", 1, register))
            self.assertEqual(names.name("buffer"), None if register else "buffer")
        self.assertIsNone(mapped(build("eur", 0), build("usa", 1, second=8)).name("buffer"))

    def test_the_opcode_survives_and_the_ends_can_bound_repeated_code(self):
        def calls(name, word, count):
            funcs = [(f"func_{BASE + i*4:08x}", 0, struct.pack("<I", word)) for i in range(count)]
            return region(name, funcs, [(BASE + i*4, "arm_call", BASE + 0x100) for i in range(count)])

        eur = calls("eur", 0xEB000000, 2)
        for word, count, expected in ((0xEB001234, 2, 2), (0xEA000000, 2, 0), (0xEB001234, 3, 0)):
            self.assertEqual(len(rs.map_addresses(eur, calls("usa", word, count))[1]), expected)

    def test_a_name_never_travels_by_its_text(self):
        # The region also has a func_02100000, but it is another function.
        eur = region("eur", [("func_02100000", 0, code(0x10)), ("func_02100008", 0, code(0x20))])
        usa = region("usa", [("func_02100000", 0, code(0x90)), ("func_02100008", 0, code(0x10)),
                             ("func_02100010", 0, code(0x20))])
        names = mapped(eur, usa)
        self.assertEqual(names.name("func_02100000"), "func_02100008")
        text, unknown = rs.translate("int func_02100000(void) { return func_02100008(); }\n", names, "main", set())
        self.assertEqual((text, unknown), ("int func_02100008(void) { return func_02100010(); }\n", []))

    def test_a_target_with_two_answers_is_refused(self):
        load = [(BASE, "load", 0x02200000), (BASE + 8, "load", 0x02200000)]
        eur = region("eur", [("func_02100000", 0, code(1)), ("func_02100008", 0, code(0x20))], load,
                     [("data_02200000", 0x02200000)])
        two = [(BASE, "load", 0x02200010), (BASE + 8, "load", 0x02200020)]
        usa = region("usa", [("func_02100000", 0, code(1)), ("func_02100008", 0, code(0x20))], two,
                     [("data_02200010", 0x02200010), ("data_02200020", 0x02200020)])
        self.assertIsNone(mapped(eur, usa).name("data_02200000"))

    def test_two_sources_of_one_place_are_refused(self):
        eur = region("eur", [("func_02100000", 0, code(1)), ("func_02100008", 0, code(0x20))],
                     [(BASE, "load", 0x02200000), (BASE + 8, "load", 0x02200004)],
                     [("data_02200000", 0x02200000), ("data_02200004", 0x02200004)])
        usa = region("usa", [("func_02100000", 0, code(1)), ("func_02100008", 0, code(0x20))],
                     [(BASE, "load", 0x02200010), (BASE + 8, "load", 0x02200010)], [("data_02200010", 0x02200010)])
        names = mapped(eur, usa)
        self.assertEqual([names.name("data_02200000"), names.name("data_02200004")], [None, None])

    def test_only_a_call_that_is_known_to_differ_has_no_vote(self):
        # Made-up regions: the last EUR caller calls the first function, its USA twin the second one.
        # Both also load the same datum, and that reference still counts.
        def build(name: str, last: int) -> rs.Region:
            return region(name, [("First", 0, code(1)), ("Second", 0, code(0x20)), ("func_02100010", 0, code(0x50)),
                                 ("func_02100018", 0, code(0x60)), ("Differs", 0, code(0x70))],
                          [(BASE + 16, "load", BASE), (BASE + 24, "load", BASE + 8), (BASE + 32, "load", last),
                           (BASE + 36, "load", 0x02200000)], [("gDatum", 0x02200000)])
        eur, usa = build("eur", BASE), build("usa", BASE + 8)
        with mock.patch.object(rs, "CALLS_ANOTHER", {("Differs", "First")}):
            names = mapped(eur, usa)
        self.assertEqual([names.name(n) for n in ("First", "Second", "gDatum")], ["First", "Second", "gDatum"])
        for calls in (set(), {("Differs", "Second")}, {("Other", "First")}):    # refused: not named, or not this call
            with mock.patch.object(rs, "CALLS_ANOTHER", calls):
                names = mapped(eur, usa)
            self.assertEqual([names.name(n) for n in ("First", "Second", "gDatum")], [None, None, "gDatum"])

    def test_equal_code_is_told_apart_by_its_caller(self):
        # USA lacks the first of two equal functions: the order alone would pair the wrong one.
        same = code(0x50)
        eur = region("eur", [("func_02100000", 0, same), ("func_02100008", 0, same), ("func_02100010", 0, code(1))],
                     [(BASE + 16, "load", BASE + 8)])
        usa = region("usa", [("func_02100000", 0, same), ("func_02100008", 0, code(1))], [(BASE + 8, "load", BASE)])
        names = mapped(eur, usa)
        self.assertEqual(names.name("func_02100008"), "func_02100000")
        self.assertIsNone(names.name("func_02100000"))

    def test_a_look_alike_does_not_spoil_the_map(self):
        # The first of the two equal USA functions loads something else, so it is not the twin.
        eur = region("eur", [("func_02100000", 0, code(1)), ("func_02100008", 0, code(0x50))],
                     [(BASE, "load", 0x02200000), (BASE + 8, "load", 0x02200000)], [("data_02200000", 0x02200000)])
        usa = region("usa", [("func_02100000", 0, code(1)), ("func_02100008", 0, code(0x50)),
                             ("func_02100010", 0, code(0x50))],
                     [(BASE, "load", 0x02200010), (BASE + 8, "load", 0x02200020), (BASE + 16, "load", 0x02200010)],
                     [("data_02200010", 0x02200010), ("data_02200020", 0x02200020)])
        names = mapped(eur, usa)
        self.assertEqual(names.name("data_02200000"), "data_02200010")
        self.assertIsNone(names.name("func_02100008"))

    def setters(self, name: str, fields: range, calls: list[tuple[int, int]], after: int) -> rs.Region:
        """Between two unique functions a caller and a family of setters that differ in one constant."""
        family = [(f"func_{BASE + 0x18 + 8 * i:08x}", 0, code(0xE5840000 + x)) for i, x in enumerate(fields)]
        # The caller changed too, so it is only a similar pair.
        return region(name, [("func_02100000", 0, code(1)), ("func_02100008", 0, code(0x100 + fields[0], 4)), *family,
                             (f"func_{after:08x}", 0, code(0x20))],
                      [(BASE + 8 + 4 * i, "arm_call", BASE + 0x18 + 8 * to) for i, to in calls])

    def test_similar_callers_speak_against_a_wrong_twin(self):
        # The family at EUR 0x02032f74: a field moved, so the code of one setter is that of its neighbour's twin.
        calls = [(0, 0), (1, 1), (2, 2)]
        eur = self.setters("eur", range(0xEC4, 0xED4, 4), calls, BASE + 0x38)
        usa = self.setters("usa", range(0xEBC, 0xECC, 4), calls, BASE + 0x38)
        names = mapped(eur, usa)
        self.assertEqual(names.name("func_02100000"), "func_02100000")
        for i in range(2):      # by its code alone EUR's first setter is the third in USA
            self.assertIsNone(names.name(f"func_{BASE + 0x18 + 8 * i:08x}"))

    def test_one_similar_caller_that_differs_does_not_outvote_the_others(self):
        eur = self.setters("eur", range(0xEC4, 0xED4, 4), [(0, 0), (1, 0), (2, 0)], BASE + 0x38)
        usa = self.setters("usa", range(0xEC4, 0xED4, 4), [(0, 0), (1, 0), (2, 1)], BASE + 0x38)
        start, size = 4 * 2, 16
        for each in (eur, usa):     # the callers differ in one word
            base, image = each.images["main"]
            each.images["main"] = (base, image[:start + size - 4] + each.name.ljust(4).encode() + image[start + size:])
        self.assertEqual(mapped(eur, usa).name("func_02100018"), "func_02100018")

    def similar_setters(self, called: int) -> dict[rs.Key, rs.Key]:
        """EUR 0x0203301c: two setters that both changed; the caller names the first, in USA the one at `called`."""
        def build(name: str, setters: tuple[int, int], to: int) -> rs.Region:
            return region(name, [("func_02100000", 0, code(1)), ("func_02100008", 0, code(setters[0])),
                                 ("func_02100010", 0, code(setters[1]))], [(BASE, "arm_call", to)])
        return rs.map_addresses(build("eur", (0x100, 0x200), BASE + 8), build("usa", (0x300, 0x400), called))[2]

    def test_a_similar_pair_that_the_map_confirms_stays(self):
        self.assertEqual(self.similar_setters(BASE + 8),
                         {("main", BASE + 8): ("main", BASE + 8), ("main", BASE + 16): ("main", BASE + 16)})

    def test_a_similar_pair_is_dropped_when_the_map_has_another_twin(self):
        self.assertNotIn(("main", BASE + 8), self.similar_setters(BASE + 16))

    def test_a_similar_pair_is_dropped_when_its_twin_belongs_to_another(self):
        # The map says nothing about the second setter, only that the place beside it is the first one's.
        self.assertNotIn(("main", BASE + 16), self.similar_setters(BASE + 16))

    def test_the_order_alone_says_nothing_when_the_counts_differ(self):
        def leaves(name: str, count: int) -> rs.Region:
            codes = [code(1), *[code(0x50)] * count, code(0x20)]
            return region(name, [(f"func_{BASE + 8 * i:08x}", 0, c) for i, c in enumerate(codes)])
        names = mapped(leaves("eur", 3), leaves("usa", 2))
        self.assertEqual([names.name(f"func_{BASE + 8 * i:08x}") for i in range(5)],
                         ["func_02100000", None, None, None, "func_02100018"])
        names = mapped(leaves("eur", 3), leaves("usa", 3))
        self.assertEqual(names.name("func_02100010"), "func_02100010")

    def test_a_pair_that_its_caller_contradicts_is_no_neighbour(self):
        # 2 and 3 are constants that moved by one function: EUR's third has the code of USA's fourth.
        def build(name: str, codes: list[bytes]) -> rs.Region:
            return region(name, [(f"func_{BASE + 8 * i:08x}", 0, c) for i, c in enumerate(codes)],
                          [(BASE, "arm_call", BASE + 16)])
        leaf = code(0x50)
        names = mapped(build("eur", [code(1), leaf, code(0x300), code(0x400), leaf, code(0x20)]),
                       build("usa", [code(1), leaf, code(0x200), code(0x300), leaf, code(0x20)]))
        self.assertEqual([names.name(f"func_{BASE + 8 * i:08x}") for i in (1, 2, 4)],
                         ["func_02100008", "func_02100010", "func_02100020"])


class TestDataMap(unittest.TestCase):
    def test_rodata_can_start_between_proven_code_and_a_referenced_object(self):
        def make(name, words):
            result = self.data(name, words, [8], section=".rodata")
            result.units["src/main/table.c"] = ("main", {".rodata": (BASE, BASE + 8)})
            return result
        eur = make("eur", [2, 1, 4])
        for words, expected in (([2, 1, 4], True), ([1, 1, 4], False)):
            other = make("usa", words)
            self.assertEqual(("main", BASE) in mapped(eur, other).map, expected)
            other.functions["main"] = [(BASE - 64, 60)]
            self.assertNotIn(("main", BASE), mapped(eur, other).map)

    def test_file_boundaries_between_references_survive_a_stray_inner_label(self):
        eur = self.data("eur", [1, 8, 7, 2], [0, 12])
        del eur.symbol_at["main", BASE + 4]
        eur.units["end.c"] = ("main", {".data": (BASE + 8, BASE + 12)})
        for value, expected in ((8, True), (9, False)):
            other = self.data("usa", [1, value, 7, 2], [0, 12])
            names = mapped(eur, other)
            self.assertEqual(("main", BASE + 8) in names.map, expected)
            self.assertNotIn(("main", BASE + 4), names.map)
        eur.units["other.c"] = ("main", {".data": (BASE + 4, BASE + 8)})
        eur.symbol_at["main", BASE + 4] = "other"
        other = self.data("usa", [1, 8, 7, 2], [0, 12])
        del other.symbol_at["main", BASE + 4]
        names = mapped(eur, other)
        self.assertIn(("main", BASE + 8), names.map)
        self.assertNotIn(("main", BASE + 4), names.map)

    def test_final_table_can_use_independent_placements_by_order(self):
        eur = self.data("eur", [1, 2, 3, 4, 0, 0, 0, 0], [0, 12, 16], [(16, 4), (20, 256), (24, 8)])
        eur.units["last.c"] = ("main", {".data": (BASE + 16, BASE + 32)})
        for n, ok in ((2, True), (9, False)):
            other = self.data("usa", [1, n, 3, 4, 1, 0, 0, 0, 0] + [0] * 7,
                              [0, 12, 20], [(20, 4), (24, 260), (28, 8)])
            for item, start, end in ((eur, 5, 8), (other, 6, 16)):
                for i in range(start, end):
                    item.symbol_at.pop(("main", BASE + 4*i), None)
            self.assertEqual(mapped(eur, other).name("state"), "next" if ok else None)

    def test_only_empty_unlabelled_section_fill_can_be_left_from_an_assembly_listing(self):
        unit = "src/usa/main/table.s"
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / unit).parent.mkdir(parents=True)
            (root / unit).write_text("", encoding="utf-8")
            for tail, label, ok in ((0, False, True), (1, False, False), (0, True, False)):
                other = self.data("usa", [1, 2, 3, 4, 5, 6, 7, tail])
                if not label:
                    del other.symbol_at["main", BASE + 28]
                other.units[unit] = ("main", {".data": (BASE, BASE + 32)})
                port = rs.Port("src/main/table.c", "main", 0, "src/usa/main/table.c", {".data": (BASE, BASE + 28)})
                self.assertEqual(bool(rs.settle_ranges(root, [port], other, {})), ok)

    def test_a_final_table_needs_matching_records_between_proven_pointers(self):
        # A final table whose listing includes the fill up to the next 32-byte boundary.
        def build(name, prefix, tail):
            item = self.data(name, [1] * prefix + [0, 1, 0, 2, 0, 3, 0, tail], [prefix * 4, 256, 260],
                             [(prefix * 4, 256), (prefix * 4 + 8, 264), (prefix * 4 + 16, 260)])
            item.symbol_at["main", BASE + 264] = "third"
            item.sections["main"][".bss"] = (BASE + 256, BASE + 268)
            for i in range(prefix + 1, prefix + 8):
                del item.symbol_at["main", BASE + 4*i]
            return item
        eur = build("eur", 0, 0)
        eur.units["last.c"] = ("main", {".data": (BASE, BASE + 32)})
        for tail, expected in ((0, True), (1, False)):
            other = build("usa", 1, tail)
            other.sections["main"][".data"] = (BASE, BASE + 64)
            other.images["main"] = (BASE - 64, other.images["main"][1] + bytes(28))
            self.assertEqual(("main", BASE + 264) in mapped(eur, other).map, expected)
            other.relocs["main"].pop(2)
            eur.relocs["main"].pop(2)
            self.assertNotIn(("main", BASE + 264), mapped(eur, other).map)
            eur = build("eur", 0, 0)
            eur.units["last.c"] = ("main", {".data": (BASE, BASE + 32)})

    # Made-up objects. A unique function names the anchors, and tables may name further objects.
    def data(self, name, values, anchors=(), tables=(), section=".data"):
        start, bss = BASE - 64, BASE + 256
        refs = [(start + 4*i, "load", BASE + offset) for i, offset in enumerate(anchors)]
        refs += [(BASE + offset, "load", BASE + target) for offset, target in tables]
        symbols = [(f"data_{BASE + 4*i:08x}", BASE + 4*i) for i in range(len(values))]
        other = region(name, [], refs, [*symbols, ("caller", start), ("state", bss), ("next", bss + 4)])
        image = struct.pack(f"<{len(values)}I", *values)
        other.images["main"] = (start, bytes(64) + image)
        other.functions["main"] = [(start, 64)]
        other.sections["main"] = {".text": (start, BASE), section: (BASE, BASE + len(image)), ".bss": (bss, bss + 8)}
        return other

    def test_unique_bytes_are_neither_a_name_nor_an_anchor(self):
        eur = self.data("eur", [0, 10])
        for values in ([10, 0], [0, 10]):
            self.assertIsNone(mapped(eur, self.data("jpn", values)).name("data_02100000"))
        eur = self.data("eur", [1, 8, 8, 2], [0])
        self.assertIsNone(mapped(eur, self.data("jpn", [1, 8, 8, 2], [0])).name("data_02100004"))

    def test_the_whole_run_must_match_between_two_referenced_neighbours(self):
        eur = self.data("eur", [1, 8, 8, 2], [0, 12])
        # A swap of the two identical eights is invisible. We can only use their order.
        names = mapped(eur, self.data("jpn", [9, 1, 8, 8, 2], [4, 16]))
        self.assertEqual(names.name("data_02100004"), "data_02100008")
        self.assertEqual(names.name("data_02100008"), "data_0210000c")
        for values in ([1, 8, 8, 8, 2], [1, 8, 6, 2], [1, 6, 8, 2]):
            other = self.data("jpn", values, [0, 4 * (len(values) - 1)])
            self.assertIsNone(mapped(eur, other).name("data_02100004"))
            self.assertIsNone(mapped(eur, other).name("data_02100008"))

    def test_equal_masked_bytes_alone_do_not_prove_a_table_or_its_neighbour(self):
        eur = self.data("eur", [1, 8, 44, 2], [0, 12], [(8, 256)])
        for tables, expected in (([], None), ([(8, 260)], "next")):
            other = self.data("jpn", [1, 8, 0, 2], [0, 12], tables)
            names = mapped(eur, other)
            self.assertEqual(names.name("state"), expected)
            self.assertEqual(names.name("data_02100004"), "data_02100004" if tables else None)

    def test_a_changed_size_or_relocation_addend_refuses_the_whole_gap(self):
        eur = self.data("eur", [1, 7, 0, 2], [0, 12], [(8, 256)])
        other = self.data("jpn", [1, 7, 0, 2], [0, 12], [(8, 260)])
        self.assertEqual(mapped(eur, other).name("data_02100004"), "data_02100004")
        other.relocs["main"][-1] = (BASE + 8, "load", BASE + 260, 4, "main")
        self.assertIsNone(mapped(eur, other).name("data_02100004"))
        other = self.data("jpn", [1, 7, 0, 0, 2], [0, 16], [(8, 260)])
        del other.symbol_at["main", BASE + 12]      # the table now occupies eight bytes
        del other.address_of["data_0210000c"]
        self.assertIsNone(mapped(eur, other).name("data_02100004"))

    def test_an_inner_label_cannot_cut_a_relocated_word_in_two(self):
        eur = self.data("eur", [1, 9, 7, 4], [0], [(4, 256), (8, 260)])
        other = self.data("usa", [1, 8, 5, 4], [0], [(4, 260), (8, 256)])
        for item in (eur, other):
            for offset in (4, 8):
                del item.symbol_at["main", BASE + offset]
        for offset, expected in ((6, "next"), (4, None), (9, "next")):
            eur.symbol_at["main", BASE + offset] = "inside"
            self.assertEqual(mapped(eur, other).name("state"), expected)
            del eur.symbol_at["main", BASE + offset]
        eur.symbol_at["main", BASE + 6] = "inside"
        other.relocs["main"][-1] = (BASE + 8, "load", BASE + 256, 4, "main")
        self.assertIsNone(mapped(eur, other).name("state"))

    def test_a_last_table_cannot_drop_zero_fields_as_alignment_fill(self):
        def build(name, prefix, tail, target):
            item = self.data(name, prefix + [0, 7] + tail, [4 * len(prefix)], [(4 * len(prefix), target)])
            for i in range(len(prefix) + 1, len(prefix) + 2 + len(tail)):
                del item.symbol_at["main", BASE + 4*i]
            return item

        # Both sections end at +32. Only EUR has a zero field before the five fill words.
        fill = [0] * 5
        eur = build("eur", [], [0] + fill, 256)
        self.assertEqual(mapped(eur, build("usa", [], [0] + fill, 260)).name("state"), "next")
        self.assertIsNone(mapped(eur, build("usa", [3], fill, 260)).name("state"))

    def test_a_whole_data_file_can_vote_between_referenced_ends_without_pairing_inner_labels(self):
        def build(name, inner, target, anchors, value=7):
            item = self.data(name, [1, 0, value, 4], anchors, [(4, target)])
            del item.symbol_at["main", BASE + inner]
            return item

        for anchors, expected in (([0, 12], "next"), ([0], None), ([12], None)):
            eur = build("eur", 8, 256, anchors)
            eur.units["table.c"] = ("main", {".data": (BASE, BASE + 12)})
            other = build("usa", 4, 260, anchors)
            names = mapped(eur, other)
            self.assertEqual(names.name("state"), expected)
            self.assertNotIn(("main", BASE + 4), names.map)
            self.assertIsNone(mapped(eur, build("usa", 4, 260, anchors, 8)).name("state"))
            other.relocs["main"][-1] = (BASE + 4, "load", BASE + 260, 4, "main")
            self.assertIsNone(mapped(eur, other).name("state"))

        eur = build("eur", 8, 256, [0, 12])
        eur.units["table.c"] = ("main", {".data": (BASE, BASE + 12)})
        # Both have a label at +4, but only the USA table has one at +8.
        other = self.data("usa", [1, 0, 7, 4], [0, 12], [(4, 260)])
        names = mapped(eur, other)
        self.assertEqual(names.name("state"), "next")
        self.assertNotIn(("main", BASE + 4), names.map)
        longer = self.data("usa", [1, 0, 7, 4, 5], [0, 16], [(4, 260)])
        self.assertIsNone(mapped(eur, longer).name("state"))

    def test_a_pointer_within_a_run_cannot_take_away_its_own_proof(self):
        # The first table names the second, which refers back to the first.
        # Neither can serve as an anchor until the entire run has matched.
        eur = self.data("eur", [1, 0, 0, 7, 2], [0, 16], [(4, 8), (8, 4)])
        for value, target, expected in ((7, 8, "data_02100008"), (6, 8, None), (7, 12, None)):
            other = self.data("usa", [1, 0, 0, value, 2], [0, 16], [(4, target), (8, 4)])
            self.assertEqual(mapped(eur, other).name("data_02100008"), expected)
            ordered = set()
            rs.map_addresses(eur, other, ordered)
            self.assertEqual(ordered, {("main", BASE + i) for i in (4, 8, 12)} if expected else set())

    def test_only_independent_references_count_as_relocation_proof(self):
        for anchors, offsets in (([0, 12], {4, 8, 256}), ([0, 4, 12], {8}), ([0, 8, 12], {4, 256})):
            eur, usa = [self.data(name, [1, 0, 0, 2], anchors, [(4, 256), (8, 8)]) for name in ("eur", "usa")]
            ordered = set()
            mapping = rs.map_addresses(eur, usa, ordered)[0]
            self.assertIn(("main", BASE + 256), mapping)
            self.assertEqual(ordered, {("main", BASE + i) for i in offsets})

    def test_a_disputed_place_cannot_be_restored_by_order(self):
        eur = self.data("eur", [1, 8, 8, 2], [0, 12, 4, 4])
        for last, expected in ((4, "data_02100004"), (8, None)):
            other = self.data("jpn", [1, 8, 8, 2], [0, 12, 4, last])
            names = mapped(eur, other)
            self.assertEqual(names.name("data_02100004"), expected)
            self.assertEqual(names.name("data_02100008"), "data_02100008" if expected else None)

    def test_only_an_agreed_vote_can_start_another_round(self):
        eur = self.data("eur", [0, 0, 0], [0, 4], [(0, 8), (4, 8), (8, 256)])
        for last, expected in ((8, "next"), (0, None)):
            other = self.data("jpn", [0, 0, 0], [0, 4], [(0, 8), (4, last), (8, 260)])
            self.assertEqual(mapped(eur, other).name("state"), expected)

    def test_an_unreferenced_table_cannot_overrule_the_neighbours(self):
        eur = self.data("eur", [0, 1, 8, 8, 2], [4, 16], [(0, 8)])
        other = self.data("jpn", [9, 0, 1, 8, 8, 2], [8, 20], [(4, 16)])
        names = mapped(eur, other)
        self.assertIsNone(names.name("data_02100000"))
        self.assertEqual(names.name("data_02100008"), "data_0210000c")

    def test_a_vote_needs_the_same_kind_and_section(self):
        for table in (False, True):
            def build(name, target, section=".data", through_table=table):
                if through_table:
                    return self.data(name, [0, 10], [0], [(0, target)], section)
                return self.data(name, [0, 10], [target], section=section)

            eur = build("eur", 256)
            for target, expected in ((260, "next"), (-64, None), (4, None), (300, None)):
                self.assertEqual(mapped(eur, build("jpn", target)).name("state"), expected)
            self.assertIsNone(mapped(build("eur", 4), build("jpn", 4, ".rodata")).name("data_02100004"))
            self.assertEqual(mapped(build("eur", 4), build("jpn", 4)).name("data_02100004"), "data_02100004")

    def test_a_function_and_a_data_label_can_share_a_section_but_never_a_name(self):
        def build(name, function):
            item = self.data(name, [0], [0], [(0, -4)])
            item.functions["main"] = [(BASE - 64, 60)]
            item.symbol_at["main", BASE - 4] = "target"
            item.address_of["target"] = ("main", BASE - 4)
            if function:
                item.functions["main"].append((BASE - 4, 4))
            return item

        for function in (False, True):
            eur = build("eur", function)
            self.assertEqual(mapped(eur, build("jpn", function)).name("target"), "target")
            self.assertIsNone(mapped(eur, build("jpn", not function)).name("target"))

    def test_a_referenced_table_must_agree_on_relocation_addends_to_vote(self):
        eur = self.data("eur", [0], [0], [(0, 256)])
        other = self.data("jpn", [0], [0], [(0, 260)])
        self.assertEqual(mapped(eur, other).name("state"), "next")
        other.relocs["main"][-1] = (BASE, "load", BASE + 260, 4, "main")
        self.assertIsNone(mapped(eur, other).name("state"))

    def test_every_claim_counts_even_from_a_disputed_source(self):
        for anchors in ([0, 4, 8, 12], [0, 8, 12]):
            # A->X, A->Y, B->X. In the second run a fourth table only reveals A->Y later.
            eur = self.data("eur", [0]*4, anchors, [(0, 256), (4, 256), (8, 260), (12, 4)])
            other = self.data("jpn", [0]*4, anchors, [(0, 256), (4, 260), (8, 256), (12, 4)])
            names = mapped(eur, other)
            self.assertIsNone(names.name("state"))
            self.assertIsNone(names.name("next"))

    def test_a_late_vote_can_disprove_a_pair_and_its_descendants(self):
        eur = self.data("eur", [0]*4, [0, 4], [(0, 8), (4, 12), (8, 256), (12, 8)])
        other = self.data("jpn", [0]*4, [0, 4], [(0, 8), (4, 12), (8, 260), (12, 4)])
        names = mapped(eur, other)
        self.assertIsNone(names.name("data_02100008"))
        self.assertIsNone(names.name("state"))

    def test_order_cannot_cross_a_direct_pair_even_if_it_arrives_late(self):
        for target, expected in ((20, "data_02100008"), (0, None)):
            eur = self.data("eur", [1, 8, 2, 0, 9], [0, 8, 12], [(12, 16)])
            other = self.data("jpn", [7, 1, 8, 2, 0, 9], [4, 12, 16], [(16, target)])
            self.assertEqual(mapped(eur, other).name("data_02100004"), expected)


class TestNames(unittest.TestCase):
    def test_the_proven_range_follows_the_same_renames_as_its_labels(self):
        obj = rs.proven_objects.ProvenObject("main", "old", BASE, BASE + 8, "Clear", {"part": BASE + 4})
        [updated] = rs.renamed_objects([obj], {"old": "state", "part": "value"})
        self.assertTrue(updated.accepts("value", 0, "state", 4))
        self.assertFalse(updated.accepts("value", 0, "state", 5))
        self.assertFalse(updated.accepts("part", 0, "old", 4))
        self.assertTrue(obj.accepts("part", 0, "old", 4))

    def take(self, eur_name: str, usa_name: str, *extra: tuple[str, int], baseline: str = "", usa_code: bytes = code(1),
             overlay: str = ""):
        eur = region("eur", [(eur_name, 0, code(1))])
        usa = region("usa", [("func_02100000", 0, code(0x70)), (usa_name, 0, usa_code)], extra=extra)
        if overlay:
            usa.symbol_at["ov001", 0x021A0000] = overlay
        with tempfile.TemporaryDirectory() as d:
            (Path(d) / "tools").mkdir()
            (Path(d) / "tools/reference_baseline.txt").write_text(baseline, encoding="utf-8")
            mapping, equal, _similar = rs.map_addresses(eur, usa)
            mapping = {("main", BASE): ("main", BASE + 8)}      # also when the code differs
            taken = rs.take_names(Path(d), eur, usa, mapping, equal)
        return taken, usa

    def test_a_real_name_replaces_a_placeholder(self):
        (renames, refused), usa = self.take("Text_Draw", "func_02100008")
        self.assertEqual((renames, refused), ({"func_02100008": "Text_Draw"}, []))
        self.assertEqual(usa.address_of["Text_Draw"], ("main", BASE + 8))
        self.assertEqual(rs.substitute("func_02100008(func_021000080);", renames), "Text_Draw(func_021000080);")

    def test_a_partial_name_gets_the_address_of_the_region(self):
        (renames, _), _usa = self.take("Text_02100000", "func_02100008")
        self.assertEqual(renames, {"func_02100008": "Text_02100008"})

    def test_a_name_with_the_address_of_something_else_is_not_taken(self):
        for name in ("Text_02100000_02100004", "Text_02100000Data02100004",
                     "Text_02100000_02100008", "Text_02100008"):        # also if it is the address in the region
            with self.subTest(name):
                self.assertEqual(self.take(name, "func_02100008")[0][0], {})

    def test_a_local_name_that_another_overlay_has_too_is_refused(self):
        (renames, refused), _usa = self.take("Draw", "Paint", overlay="Paint")
        self.assertEqual((renames, len(refused)), ({}, 1))
        self.assertIn("another symbol", refused[0])
        self.assertEqual(self.take("Draw", "Paint", overlay="Other")[0], ({"Paint": "Draw"}, []))

    def test_unk_with_an_address_is_a_placeholder(self):
        (renames, _), _usa = self.take("Text_Draw", "func_02100008_unk")
        self.assertEqual(renames, {"func_02100008_unk": "Text_Draw"})
        (renames, _), _usa = self.take("func_02100000_unk", "func_02100008")
        self.assertEqual(renames, {})

    def test_a_used_name_and_one_inside_a_baselined_finding_are_refused(self):
        for args, baseline in ((("Text_Draw", "func_02100008", ("Text_Draw", 0x02300000)), ""),
                               (("Text_Draw", "Text_Paint", ("Text_Draw", 0x02300000)), ""),
                               (("Text_Draw", "func_02100008"), "usa\tsrc/x.c\twrong-target\tfunc_02100008+0x0\n")):
            (renames, refused), _usa = self.take(*args, baseline=baseline)
            self.assertEqual((renames, len(refused)), ({}, 1))

    def test_another_real_name_is_replaced_only_where_the_code_is_the_same(self):
        (renames, refused), usa = self.take("Ov021_LoadTexts", "Audio_Init")
        self.assertEqual((renames, refused), ({"Audio_Init": "Ov021_LoadTexts"}, []))
        self.assertNotIn("Audio_Init", usa.address_of)
        (renames, refused), usa = self.take("Ov021_LoadTexts", "Audio_Init", usa_code=code(3))
        self.assertEqual((renames, len(refused)), ({}, 1))
        self.assertIn("Audio_Init", usa.address_of)

    def test_a_name_that_only_a_baselined_file_has_is_taken_and_the_file_keeps_it(self):
        line = "usa\tsrc/usa/main/func_02100008.legacy.c\twrong-target\t.text+0x4 original ABS32 data_02200000+0x0\n"
        (renames, refused), usa = self.take("Text_Draw", "func_02100008", baseline=line)
        self.assertEqual((renames, refused), ({"func_02100008": "Text_Draw"}, []))
        with tempfile.TemporaryDirectory() as d:
            (Path(d) / "tools").mkdir()
            (Path(d) / "tools/reference_baseline.txt").write_text(line + line.replace("usa", "jpn").replace(
                "02100008", "02100010"), encoding="utf-8")
            (Path(d) / "tools/fake_match_baseline.txt").write_text(
                "do-while-zero\tsrc/usa/main/func_02100018.c\t1\n", encoding="utf-8")
            found, files = rs.baselined(Path(d), "usa")
        self.assertEqual(files, {"func_02100008", "func_02100018"})
        self.assertNotIn("func_02100008", found)
        eur = region("eur", [("Text_Draw", 0, code(1))])
        for names, file in ((renames, "Text_Draw"), (rs.file_renames(renames, files), "func_02100008")):
            self.assertEqual(rs.target_path("src/main/Text_Draw.legacy.c", usa, mapped(eur, usa), "main", names,
                                            "src/usa/main/func_02100008.legacy.c"), f"src/usa/main/{file}.legacy.c")


class TestText(unittest.TestCase):
    def test_addressed_script_types_need_their_own_declared_object(self):
        eur = region("eur", [], extra=[("gEffectE0022Script", BASE)])
        usa = region("usa", [], extra=[("gEffectE0022Script", BASE + 64)])
        header = "typedef struct { int a; } SpriteScript_02100000;\nextern SpriteScript_02100000 gEffectE0022Script;\n"
        for address, expected in (("02100000", "SpriteScript_E0022"), ("02100004", "SpriteScript_02100004")):
            names = rs.Names(eur, usa, {("main", BASE): ("main", BASE + 64)})
            source = header.replace("02100000", address)
            names.types = rs.script_types(names, source)
            self.assertIn("extern " + expected + " ", rs.translate(source, names, "main", set())[0])
            definition = f'SpriteScript_{address} a; char *s = "SpriteScript_{address}";'
            self.assertEqual(rs.translate(definition, names, "main", set())[0],
                             f'{expected} a; char *s = "SpriteScript_{address}";')
        self.assertEqual(rs.script_types(rs.Names(eur, usa, {}), header), {})

    def setUp(self):
        self.names = mapped(region("eur", [("func_02100000", 0, code(1)), ("func_02100008", 0, code(0x20))]),
                            region("usa", [("func_02100010", 0x10, code(1))]))

    def text(self, source: str, **kw) -> tuple[str, list[str]]:
        return rs.translate(source, self.names, "main", {"game/scene.h"}, **kw)

    def test_comments_are_translated_and_stay_whole(self):
        self.assertEqual(self.text("/* Like func_02100000 at 0x02100000. */\nint a;\n")[0],
                         "/* Like func_02100010 at 0x02100010. */\nint a;\n")
        self.assertEqual(self.text("/* Adds one. See func_02100008 for the rest. Then stops. */\nint a;\n")[0],
                         "/* Adds one. See func_02100008 (in EUR) for the rest. Then stops. */\nint a;\n")
        for note in ("Brief 123 wave 2.", "Since PR\n * #126.", "From build/eur/asm/x.s."):
            source = f"/* Adds one. {note} */\nint a; // {note.split()[0]}\nint b;\n"
            self.assertEqual(self.text(source)[0], source)

    def test_sentences_that_name_a_region_stay(self):
        for start, end in (("/* ", " */"), ("// ", "")):
            for note in ("No EUR link uses it.", "The European version checks it.", "Only in USA.",
                         "The JPN build skips this."):
                source = f"int a;  {start}A recipe. {note} Then stops.{end}\nint/* EUR */x;\n"
                self.assertEqual(self.text(source)[0], source)

    def test_short_addresses_are_translated_or_said_to_be_european(self):
        for eur, usa in (("0x2100000", "0x2100010"), ("2100000", "2100010"), ("0x4000000", "0x4000000")):
            self.assertEqual(self.text(f"/* Reads {eur}. */\n")[0], f"/* Reads {usa}. */\n")
        self.names.eur.symbol_at |= {("main", 0x021CF17C): "data_021cf17c", ("main", 0x021CE950): "data_021ce950"}
        self.names = rs.Names(self.names.eur, self.names.other,
                              self.names.map | {("main", 0x021CF17C): ("main", 0x021CF09C)})
        self.assertEqual(self.text("/* Clears cf17c.unk4, f2270 and 0xcf17c, 45288 times. */\n")[0],
                         "/* Clears cf09c.unk4, f2270 and 0xcf17c, 45288 times. */\n")
        self.assertEqual(self.text("/* Adds one. Clears ce950. */\n")[0], "/* Adds one. Clears ce950 (in EUR). */\n")

    def test_an_unmapped_name_is_reported_unless_only_declared(self):
        used = "extern int func_02100008(void);\nint f(void) { return func_02100008(); }\n"
        self.assertEqual(self.text(used)[1], ["func_02100008"])
        self.assertEqual(self.text("extern int func_02100008(void);\nint f;\n"), ("int f;\n", []))

    def test_only_the_whole_declaration_takes_its_comment(self):
        before = "int first; /* stays */\n/* Section */\n\n"
        note = "// These are\n/* the offsets\n * and the bytes. */\n"
        line = "extern int func_02100008;\n"
        self.assertEqual(self.text(before + note + line + "int next;\n", header=True)[0], before + "int next;\n")
        self.assertEqual(self.text(note + "extern int a, func_02100008;\n", header=True)[0], note + "extern int a;\n")

    def test_one_unmapped_name_does_not_take_its_neighbours_along(self):
        for line, left in (
                ("extern char func_02100000[], func_02100008[];  /* two */\n", "extern char func_02100010[];  /* two */\n"),
                ("extern const S func_02100008, *func_02100000,\n    b[2];\n", "extern const S *func_02100010,\n    b[2];\n"),
                ("extern S *func_02100008, func_02100000;\n", "extern S func_02100010;\n"),
                ("extern int a, func_02100008(int x, int y), b;\n", "extern int a, b;\n"),
                ("extern int a /* x, y */, func_02100008;\n", "extern int a /* x, y */;\n"),
                ("extern int func_02100008, func_02100008[];\n", ""), ("extern void f(int x, int y[func_02100008]);\n", ""),
                ("extern int a, b[sizeof(func_02100008)];\n", ""), ("extern int f(int func_02100008, int b);\n", "")):
            for header in (True, False):
                with self.subTest(line, header=header):
                    self.assertEqual(self.text(line + "int z;\n", header=header), (left + "int z;\n", []))

    def test_strings_stay_and_own_headers_are_found(self):
        self.assertEqual(self.text('#include "game/scene.h"\n#include "game/types.h"\nchar *s = "func_02100000";\n')[0],
                         '#include "../game/scene.h"\n#include "game/types.h"\nchar *s = "func_02100000";\n')


class TestProof(unittest.TestCase):
    def test_bss_allows_alignment_space_but_does_not_check_bytes(self):
        other = region("jpn", [], extra=[("storage", BASE)])
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / "storage.o"
            path.write_bytes(small_elf(b"abcd", "storage", None, ".bss"))
            for size, ok in ((4, True), (35, True), (36, False), (3, False)):
                problems = rs.differences(other, [], "main", {".bss": (BASE, BASE + size)}, path)
                self.assertEqual(not problems, ok, problems)

    def test_packed_strings_need_the_exact_data_address(self):
        strings = b"ab\0defg\0"
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / "strings.o"
            other = region("jpn", [], extra=[("first", BASE), ("second", BASE + 3)])
            other.images["main"] = BASE, strings
            for offset in (2, 3):
                path.write_bytes(small_elf(strings, "first", None, ".rodata", ("second", offset)))
                problems = rs.differences(other, [], "main", {".rodata": (BASE, BASE + 8)}, path)
                self.assertEqual(problems, ["defines second at the wrong place"] if offset == 2 else [])

    def differences(self, elf: bytes, ranges=None) -> list[str]:
        usa = region("usa", [("func_02100000", 0, bytes(8))], [(BASE + 4, "load", 0x02200010)],
                     [("data_02200010", 0x02200010), ("data_02200000", 0x02200000)])
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / "x.o"
            path.write_bytes(elf)
            return rs.differences(usa, [], "main", ranges or {".text": (BASE, BASE + 8)}, path)

    def elf(self, target="data_02200010", text=bytes(8), name="func_02100000") -> bytes:
        return small_elf(text, name, target)

    def test_the_same_bytes_and_references_are_proven(self):
        self.assertEqual(self.differences(self.elf()), [])

    def test_every_kind_of_difference_is_seen(self):
        for elf, says in ((self.elf(text=bytes(3) + b"\1" + bytes(4)), "1 words differ"),
                          (self.elf(text=bytes(12)), "has 0xc bytes"),
                          (self.elf(target=None), "missing reference"),
                          (self.elf(target="data_02200000"), "refers to"),
                          (self.elf(target=("data_02200000", 0x10)), "object data_02200000+0x10"),
                          (self.elf(name="func_02100008"), "which the region calls func_02100000")):
            self.assertIn(says, " ".join(self.differences(elf)))

    def test_a_section_without_an_entry_is_refused(self):
        self.assertIn("section .text is not registered",
                      self.differences(self.elf(), {".bss": (0x02200010, 0x02200014)}))

    def test_owned_data_must_be_there(self):
        self.assertIn("no section .data", self.differences(
            self.elf(), {".text": (BASE, BASE + 8), ".data": (0x02200010, 0x02200014)}))


class TestPlan(unittest.TestCase):
    def test_only_written_headers_report_unmapped_names(self):
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            own = "src/usa/main/own.h"
            (root / own).parent.mkdir(parents=True)
            (root / own).write_text(f"/* {rs.OWN_HEADER} */\n", encoding="utf-8")
            files = {own: "old", "src/usa/main/new.h": "new"}
            unknown = [f"{path}: Missing" for path in files]
            with mock.patch.object(rs, "region_headers", return_value=(files, unknown)):
                plan = self.plan(root, region("eur", []), region("usa", []), None)
            self.assertEqual(plan["unknown"], ["src/usa/main/new.h: Missing"])

    def test_grouped_paths_export_only_the_named_string(self):
        table = ('static char paths[][sizeof("/one")] = {\n    "/one",\n    "/two",\n};\n'
                 'char *items[] = { paths[0], paths[1] };\n')
        models = ('#define MODEL_FILES(name) { "/" name "", name ".bin" }\n'
                  'static struct {\n    MODEL_PATHS("one") a;\n    int other;\n} group = {\n'
                  '    MODEL_FILES("one"),\n    0,\n};\nchar *items[] = { group.a.archive, group.a.model };\n')
        listing = ('#define LIST(MODEL, COLOUR, MATRIX) \\\n    MODEL(group, one) \\\n    MODEL(group, two)\n'
                   '#define FILES(group, id) { "/" #id "", #id ".bin", #id ".map" },\n'
                   'static struct {\n    LIST(PATHS, EXTRA_PATH, EXTRA_PATH)\n} group = {\n'
                   '    LIST(FILES, COLOUR_FILES, MATRIX_FILES)\n};\n'
                   '#define ENTRY(paths, colour, matrix) \\\n    { paths.archive, paths.model, paths.nodes, colour, matrix },\n'
                   'Item items[] = {\n    LIST(MODEL, COLOUR, MATRIX)\n};\n')
        for source, private, size in ((table, "paths", 10), (models, "group", 16), (listing, "group", 42)):
            for base, ok in ((b"/one", True), (b"/bad", False)):
                usa = region("usa", [], extra=[("gPath_one", BASE), ("gPath_two", BASE + 5)])
                usa.images["main"] = (BASE, base + b"\0/two\0" + bytes(54))
                port = rs.Port("src/main/a.c", "main", 0, "src/usa/main/a.c", {".data": (BASE, BASE + 64)}, source)
                result = rs.export_base(port, usa, rs.Built(locals=[(private, ".data", 0, size)]))
                self.assertEqual('char gPath_one[] = "/one";' in result, ok)
                if ok:
                    self.assertIn("{ gPath_one, ", result)
                    self.assertNotIn("} gPath_one =", result)
                else:
                    self.assertEqual(result, source)

    def test_only_a_real_local_at_the_base_can_supply_the_label(self):
        path = "src/main/paths.c"
        text = 'static char logo[] = "/logo";\nchar *list[] = { logo };\n'
        group = 'static struct { char first[6]; } paths = { "/logo" };\n'
        for name, pos, source, private, ok in (("gPath_logo", 0, text, "logo", True),
                                               ("gPath_logo", 1, text, "logo", False),
                                               ("gPath_logo", 0, group, "paths", False),
                                               ("data_02100000", 0, group, "paths", True),
                                               ("data_02100000", 0, text, "other", False)):
            usa = region("usa", [], extra=[(name, BASE)])
            port = rs.Port(path, "main", 0, "src/usa/main/paths.c", {".data": (BASE, BASE + 12)}, source)
            built = rs.Built(locals=[(private, ".data", pos, 6)])
            result = rs.export_base(port, usa, built)
            self.assertEqual(result != source, ok)
            if ok:
                self.assertIn('"/logo"', result)
                self.assertIn(name, result)
                self.assertNotIn("static ", result)

    def test_a_named_continuation_must_be_at_the_exact_pair(self):
        text = "const short table_From3[][2] = {\n    { 1, -1 }, { 2, -2 }, { 3, -3 },\n};\n"
        for offset, name, ok in ((4, "table_From4", True), (5, "table_From4", False),
                                 (4, "table_From5", False), (4, "other_From4", False)):
            usa = region("usa", [], extra=[("table_From3", BASE), (name, BASE + offset)])
            port = rs.Port("pairs.c", "main", 0, "src/usa/main/pairs.c", {".rodata": (BASE, BASE + 12)}, text)
            result = rs.split_pairs(port, usa)
            self.assertEqual(result != text, ok)
            if ok:
                self.assertIn("const short table_From4[][2] = {\n    { 2, -2 }", result)

    def test_a_regional_count_can_stay_only_in_the_same_expression(self):
        text = "void f(void) {\n    clear(0,\n        WIDTH * ROWS * TILE);\n    draw(WIDTH);\n}\n"
        old = text.replace("WIDTH *", "16 *")
        self.assertEqual(rs.regional_count(text, old), old)
        for changed in (old.replace("ROWS", "COLS"), old.replace("clear", "send"), old + old,
                        old.replace("16 *", "n *"), old.replace("draw", "other")):
            self.assertEqual(rs.regional_count(text, changed), text)

    def test_ctor_slot_must_point_at_the_mapped_initialiser(self):
        unit = "src/main/menu.cpp"
        funcs = [("Draw", 0, code(1)), ("Init", 0, code(8))]
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / unit).parent.mkdir(parents=True)
            (root / unit).write_text("void Draw() {}\n", encoding="utf-8")
            for to, accepted in ((BASE + 8, True), (BASE, False)):
                eur, usa = [region(n, funcs, [(BASE + 16, "load", addr)], [("slot", BASE + 16)])
                            for n, addr in (("eur", BASE + 8), ("usa", to))]
                for item in (eur, usa):
                    item.sections["main"] = {".text": (BASE, BASE + 8), ".init": (BASE + 8, BASE + 16),
                                             ".ctor": (BASE + 16, BASE + 20)}
                eur.units[unit] = ("main", eur.sections["main"])
                names = mapped(eur, usa)
                port = rs.plan_unit(root, unit, names, names.map, {}, {}, {}, set())
                self.assertEqual(not port.problems, accepted, port.problems)

    def test_only_a_staying_consumer_can_suppress_a_new_extern(self):
        unit, old = "src/main/use.c", "src/usa/main/use.c"
        header = "src/usa/game/cards.h"
        line = "extern int cards[2];\n"
        old_text = '#include "../game/cards.h"\nextern char cards[];\n'
        funcs = [("Use", 0, code(1))]
        refs = [(BASE + 4, "load", BASE + 8)]
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            for path, text in ((unit, '#include "game/cards.h"\nint *Use(void) { return cards; }\n'),
                               (old, old_text), (header, ""), ("include/game/cards.h", line)):
                (root / path).parent.mkdir(parents=True, exist_ok=True)
                (root / path).write_text(text, encoding="utf-8")

            def compile_use(root, shadow, region, path, text):
                if text != old_text and (reject or line not in (shadow / header).read_text(encoding="utf-8")):
                    return "compile failure"
                built = shadow / "use.o"
                built.write_bytes(small_elf(code(1), "Use", "cards"))
                return built

            for reject in (False, True):
                eur, usa = [region(name, funcs, refs, [("cards", BASE + 8)],
                                   {file: ("main", {".text": (BASE, BASE + 8)})})
                            for name, file in (("eur", unit), ("usa", old))]
                plan = self.plan(root, eur, usa, compile_use)
                self.assertEqual(plan["headers"][header], "" if reject else line)
                self.assertEqual(bool(plan["good"]), not reject)

    def plan(self, root, eur, usa, compile_unit, objects=(), eur_objects=(), modules=()):
        (root / "tools").mkdir(exist_ok=True)
        for name in ("reference", "fake_match"):
            (root / f"tools/{name}_baseline.txt").write_text("", encoding="utf-8")
        with mock.patch.object(rs, "load_region", side_effect=[eur, usa]), \
                mock.patch.object(rs.proven_objects, "load", side_effect=[objects, eur_objects]), \
                mock.patch.object(rs, "compile_unit", compile_unit):
            return rs.make_plan(root, "usa", set(modules), 1)

    def test_a_private_group_cannot_define_the_path_of_its_first_member(self):
        unit = "src/main/paths.c"
        data = b"one\0two\0"
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / unit).parent.mkdir(parents=True)

            def compile_paths(root, shadow, region, path, text):
                obj = shadow / "paths.o"
                private = "static" in text
                obj.write_bytes(small_elf(data, "paths" if private else "first", None, ".data", private=private))
                return obj

            for decl in ("static char paths[2][4]", "static struct { char a[4], b[4]; } paths", "char first[8]"):
                value = '{"one", "two"}' if decl.startswith("static") else '"one\\0two"'
                (root / unit).write_text(f"{decl} = {value};\n", encoding="utf-8")
                eur, usa = [region(name, [("Read", 0, code(1))], [(BASE, "load", BASE + 8)],
                                   [("first", BASE + 8)]) for name in ("eur", "usa")]
                eur.units[unit] = ("main", {".data": (BASE + 8, BASE + 16)})
                for item in (eur, usa):
                    item.images["main"] = (BASE, code(1) + data)
                    item.sections["main"][".data"] = (BASE + 8, BASE + 16)
                plan = self.plan(root, eur, usa, compile_paths)
                if decl.startswith("static"):
                    self.assertEqual(plan["good"], [])
                    self.assertIn("nobody would define first", plan["ports"][0].problems[0])
                else:
                    self.assertEqual(len(plan["good"]), 1)

    def test_a_staying_file_keeps_a_label_only_if_its_text_names_it(self):
        """The original reads `second`, 4 bytes into the object that EUR now has in one file."""
        old, new = "src/usa/main/old.s", "src/usa/main/whole.c"
        member, inner = "int f(void) { return whole.next; } /* second */", frozenset({"second"})
        for reader, text, proven, kept in (("read.c", member, inner, False), ("read.c", member, frozenset(), True),
                                           ("skipped.c", member, inner, True),
                                           ("read.c", "int f(void) { return second; }", inner, True),
                                           ("read.s", "f:\n    .word whole + 4\n", inner, True), (None, "", inner, True)):
            with self.subTest(reader=reader, text=text, proven=proven), tempfile.TemporaryDirectory() as d:
                root = Path(d)
                usa = region("usa", [("f", 0, code(1))], [(BASE + 4, "load", BASE + 12)],
                             [("whole", BASE + 8), ("second", BASE + 12)])
                usa.units[old] = ("main", {".data": (BASE + 8, BASE + 16)})
                (root / old).parent.mkdir(parents=True)
                (root / old).write_text("whole:\n    .word 0\nsecond:\n    .word 0\n", encoding="utf-8")
                if reader:
                    usa.units[f"src/usa/main/{reader}"] = ("main", {".text": (BASE, BASE + 8)})
                    (root / f"src/usa/main/{reader}").write_text(text, encoding="utf-8")
                port = rs.Port("src/main/whole.c", "main", 0, new, {".data": (BASE + 8, BASE + 16)},
                               "Whole whole;\n", defines={"whole"})
                good = rs.settle(root, [port], usa, {}, proven, frozenset({"src/usa/main/read.c"}))
                self.assertEqual((port.problems, len(good)),
                                 ([f"nobody would define second inside {new}"], 0) if kept else ([], 1))

    def test_a_label_that_a_staying_file_gets_from_a_header_is_missed(self):
        unit, old = "src/main/whole.c", "src/usa/main/old.s"
        for needs, before, problem in ((("second", 0), ("second", 0), ["nobody would define second"]),
                                       (("whole", 4), ("second", 0), []), (("whole", 4), ("whole", 4), []),
                                       (("whole", 0), ("whole", 4), ["other references than before"]),
                                       # A header that all versions share still says the region's old name.
                                       (("data_02100014", 0), ("data_02100014", 0), ["nobody would define data_02100014"]),
                                       # The base of the proven object can lie inside the new file.
                                       (("data_02100014", 4), ("data_02100014", 4), ["nobody would define data_02100014"]),
                                       # A reader in a module left out can reach another variable from the lost name.
                                       (("data_02100014", -4), ("data_02100014", -4), ["nobody would define data_02100014"]),
                                       # So can a file that all versions share.
                                       (("data_02100014", -4), None, ["nobody would define data_02100014"]),
                                       # The same, but the name also changes in this run.
                                       (("data_02100014", -4), (), ["nobody would define data_02100014"])):
            other = needs[1] < 0
            reader = "src/usa/main/read.c" if before else "libs/nitro/read.c"
            renamed = before == ()
            inner = needs[0] == "data_02100014" and needs[1] != 0 and not renamed
            third = "third" if inner and not other else "data_02100018"
            label = "second" if needs[0] != "data_02100014" else needs[0]
            with self.subTest(needs=needs, before=before), tempfile.TemporaryDirectory() as d:
                root = Path(d)
                for path, text in ((unit, "int whole[3] = {1, 2, 3};\n"), (reader, "int *f(void) { return CELL; }\n"),
                                   (old, f"whole:\n    .word 1\n{label}:\n    .word 2\n{third}:\n    .word 3\n")):
                    (root / path).parent.mkdir(parents=True, exist_ok=True)
                    (root / path).write_text(text, encoding="utf-8")

                def compile_use(root, shadow, region, path, text, needs=needs, before=before):
                    built = shadow / (path.replace("/", "_") + ".o")
                    shadow.mkdir(exist_ok=True)
                    built.write_bytes(small_elf(code(1), "f", before if shadow.name == "before" else needs) if path.endswith("read.c") else
                                      small_elf(struct.pack("<3I", 1, 2, 3), "whole", None, ".data"))
                    return built

                eur, usa = [region(name, [("f", 0, code(1)), ("g", 0, code(5))],
                                   [(BASE + 4, "load", BASE + 20 + needs[1] if inner or renamed else BASE + 20), (BASE + 12, "load", BASE + 16)],
                                   [("whole", BASE + 16), (third, BASE + 24)]
                                   + ([("second" if name == "eur" else label, BASE + 20)] if name == "usa" or not inner else []),
                                   {file: ("main", {".data": (BASE + 16, BASE + 28)})})
                            for name, file in (("eur", unit), ("usa", old))]
                usa.ambiguous |= {("main", BASE + 20)} if renamed else set()
                usa.units[reader] = ("ov001" if other else "main", {".text": (BASE, BASE + 8)})
                for item in (eur, usa):
                    item.images["main"] = (BASE, code(1) + code(5) + struct.pack("<3I", 1, 2, 3))
                    item.sections["main"][".data"] = (BASE + 16, BASE + 28)
                base, start, labels = (label, BASE + 20, {}) if inner else ("whole", BASE + 16, {label: BASE + 20})
                proven = rs.proven_objects.ProvenObject("main", base, start, BASE + 28, "f", labels | {third: BASE + 24})
                def take(root, eur, usa, *args, old=label):
                    key = usa.address_of.pop(old)
                    usa.address_of["second"], usa.symbol_at[key] = key, "second"
                    return {old: "second"}, []

                with mock.patch.object(rs, "take_names", take if renamed else rs.take_names):
                    plan = self.plan(root, eur, usa, compile_use, [proven], modules=["main"] if other else [])
                self.assertEqual(len(plan["good"]), 1, [p.problems for p in plan["ports"]])
                self.assertEqual([p.problems for p in plan["stays"]], [problem])

    def test_a_shared_file_is_compiled_where_it_lies(self):
        unit = "libs/nitro/read.c"
        with tempfile.TemporaryDirectory() as d, \
                mock.patch.dict(rs.SETUP, {Path(d): ([], {".c": ("2.0", "-lang=c99")})}), \
                mock.patch.object(rs.subprocess, "run") as run:
            root = Path(d)
            (root / "libs/nitro").mkdir(parents=True)
            (root / unit).write_text("int a;\n", encoding="utf-8")
            for text, folder in ((None, root), ("int b;\n", root / "shadow")):
                run.return_value = mock.Mock(stdout="", stderr="")
                self.assertEqual(rs.compile_unit(root, root / "shadow", "usa", unit, text), "no output")
                command = run.call_args[0][0]
                self.assertEqual(command[command.index("-c") + 1], str(folder / unit))
                self.assertEqual(command[command.index("-o") + 1], str(root / "shadow" / f"{unit}.o"))
            self.assertEqual((root / unit).read_text(encoding="utf-8"), "int a;\n")

    def test_plan_needs_both_the_restored_declaration_and_the_renamed_object(self):
        unit = "src/main/read.c"
        line = "extern int cards[2];\n"
        funcs = [("Read", 0, code(1)), ("Clear", 0, code(7))]
        refs = [(BASE + 4, "load", BASE + 20), (BASE + 12, "load", BASE + 16)]
        old = [("data_02100010", BASE + 16), ("data_02100014", BASE + 20)]
        obj = rs.proven_objects.ProvenObject("main", old[0][0], BASE + 16, BASE + 24, "Clear", dict(old[1:]))

        def compile_read(root, shadow, region, path, text):
            if line not in text:
                return "cards undeclared"
            built = shadow / "read.o"
            built.write_bytes(small_elf(code(1), "Read", ("cards", 4)))
            return built

        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            for path, text in ((unit, '#include "game/scene.h"\nint *Read(void) { return cards + 1; }\n'),
                               ("include/game/scene.h", line),
                               ("src/usa/game/scene.h", f"/* {rs.OWN_HEADER} */\n")):
                (root / path).parent.mkdir(parents=True, exist_ok=True)
                (root / path).write_text(text, encoding="utf-8")
            for evidence in ([], [obj]):
                eur = region("eur", funcs, refs, [("cards", BASE + 16), ("second", BASE + 20)],
                             {unit: ("main", {".text": (BASE, BASE + 8)})})
                usa = region("usa", funcs, refs, old)
                plan = self.plan(root, eur, usa, compile_read, evidence)
                [port] = plan["ports"]
                self.assertIn(line, port.text)
                self.assertEqual(bool(plan["good"]), bool(evidence), port.problems)

    def test_plan_translates_only_an_exact_byte_pointer_in_a_header(self):
        obj = rs.proven_objects.ProvenObject("main", "buffer", BASE + 8, BASE + 16, "Read", {"part": BASE + 12})
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            header = root / "src/main/read.h"
            header.parent.mkdir(parents=True)
            for offset in (4, 5):
                header.write_text(f"extern unsigned char buffer[8];\n#define PART (buffer + {offset})\n",
                                  encoding="utf-8")
                eur, usa = [region(name, [("Read", 0, code(1))], [(BASE + 4, "load", BASE + 12)],
                                   [("buffer", BASE + 8), ("part", BASE + 12)]) for name in ("eur", "usa")]
                plan = self.plan(root, eur, usa, self.fail, eur_objects=[obj])
                self.assertEqual("#define PART (&part[0])" in plan["headers"]["src/usa/main/read.h"], offset == 4)
                self.assertEqual(bool(plan["unknown"]), offset != 4)

    def test_a_known_call_can_use_the_other_proven_callee_of_the_same_function(self):
        unit = "src/main/caller.c"
        text = 'void Draw(void) { Print("Print"); Format("ok"); }\n'

        def build(name, target):
            return region(name, [("Print", 0, code(1)), ("Format", 0, code(7)), ("Draw", 0, code(20))],
                          [(BASE + 16, "arm_call", target), (BASE + 20, "arm_call", BASE + 8)],
                          units={unit: ("main", {".text": (BASE + 16, BASE + 24)})})

        with tempfile.TemporaryDirectory() as d, mock.patch.object(rs, "CALLS_ANOTHER", {("Draw", "Print")}):
            root = Path(d)
            (root / unit).parent.mkdir(parents=True)
            (root / unit).write_text(text, encoding="utf-8")
            eur = build("eur", BASE)
            for target, change in ((BASE + 8, True), (BASE + 16, False), (BASE, False)):
                other = build("usa", target)
                mapping, equal, similar = rs.map_addresses(eur, other)
                port = rs.plan_unit(root, unit, rs.Names(eur, other, mapping), equal, similar, {}, {}, set())
                self.assertEqual(port.text, text.replace("Print(", "Format(") if change else text)

    def test_a_nested_data_file_reaches_only_its_own_regional_headers(self):
        unit = "src/main/data/messages.c"
        eur = region("eur", [], units={unit: ("main", {".data": (BASE, BASE + 8)})})
        names = rs.Names(eur, region("jpn", []), {("main", BASE): ("main", BASE)})
        source = '#include /* local file */ "game/scene.h"\n#include "game/shared.h"\nchar text[] = "game/scene.h";\n'
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            for path, text in (("src/jpn/game/scene.h", "regional"), ("include/game/scene.h", "wrong"),
                               ("include/game/shared.h", "shared")):
                (root / path).parent.mkdir(parents=True, exist_ok=True)
                (root / path).write_text(text, encoding="utf-8")
            (Path(d) / unit).parent.mkdir(parents=True)
            (Path(d) / unit).write_text(source, encoding="utf-8")
            port = rs.plan_unit(Path(d), unit, names, {}, {}, {}, {}, {"game/scene.h"})
            self.assertEqual(port.text, source.replace("game/scene.h", "../../game/scene.h", 1))
            def read(path):
                return (root / path).read_text(encoding="utf-8") if (root / path).is_file() else None

            found = rs.reached_headers(port.target, port.text, read)
            self.assertEqual(found.splitlines(), ["regional", "shared"])

    def test_the_report_counts_only_data_files_and_keeps_the_size_of_refusals(self):
        other = region("jpn", [])
        ranges = {".data": (BASE, BASE + 8), ".rodata": (BASE + 8, BASE + 20), ".bss": (BASE + 20, BASE + 44)}
        other.sections["main"] = ranges
        eur = region("eur", [], units={"left.c": ("main", ranges)})
        names = rs.Names(eur, other, {("main", a): ("main", a) for a in (BASE, BASE + 8)})
        fresh = rs.Port("new.c", "main", 0, data_size=12)
        old = rs.Port("old.c", "main", 0, replaces=["old.c"], data_size=8)
        missing = rs.plan_unit(Path("."), "left.c", names, {}, {}, {}, {}, set())
        self.assertEqual(missing.problems, ["its .bss has no proven place"])
        good = [fresh, old, rs.Port("code.c", "main", 8), rs.Port("cut.s", "main", 0)]
        plan = dict(names=names, ports=[*good, missing], good=good, stays=[], dropped=[], unclear={}, unknown=[],
                    renames={}, refused=[], data_names=(0, 0))
        with tempfile.TemporaryDirectory() as d, mock.patch.object(rs, "make_plan", return_value=plan):
            report = Path(d) / "left.json"
            with contextlib.redirect_stdout(io.StringIO()) as output:
                self.assertEqual(rs.main(["--version", "jpn", "--report", str(report)]), 0)
            self.assertIn("data only: 2 files proven, 20 bytes; 1 new entries, 12 bytes", output.getvalue())
            [row] = json.loads(report.read_text(encoding="utf-8"))
            self.assertEqual((row["file"], row["data_only"], row["size"]), ("left.c", True, 44))

    def test_data_needs_room_in_the_same_section(self):
        unit = "src/main/storage.c"
        eur = region("eur", [], units={unit: ("main", {".bss": (BASE, BASE + 8)})})
        other = region("jpn", [])
        names = rs.Names(eur, other, {("main", BASE): ("main", BASE + 4)})
        with tempfile.TemporaryDirectory() as d:
            (Path(d) / "src/main").mkdir(parents=True)
            (Path(d) / unit).write_text("int storage[2];\n", encoding="utf-8")
            for section, length, ok in ((".data", 12, False), (".bss", 8, False), (".bss", 12, True)):
                other.sections["main"] = {section: (BASE, BASE + length)}
                port = rs.plan_unit(Path(d), unit, names, {}, {}, {}, {}, set())
                self.assertEqual(not port.problems, ok)
            names.map["main", BASE] = ("ov001", BASE + 4)
            self.assertIn("outside", rs.plan_unit(Path(d), unit, names, {}, {}, {}, {}, set()).problems[0])

    def test_start_up_code_is_code(self):
        """A file with only an .init section has a size, so it is ported although the region has no file for it."""
        eur = region("eur", [("__sinit_02100000", 0, code(1))], units={"src/main/sinit_02100000.c":
                                                                       ("main", {".init": (BASE, BASE + 8)})})
        usa = region("usa", [("func_02100000", 0, code(0x70)), ("__sinit_02100008", 0, code(1))])
        mapping, equal, similar = rs.map_addresses(eur, usa)
        with tempfile.TemporaryDirectory() as d:
            (Path(d) / "src/main").mkdir(parents=True)
            (Path(d) / "src/main/sinit_02100000.c").write_text("void __sinit_02100000(void) {}\n", encoding="utf-8")
            port = rs.plan_unit(Path(d), "src/main/sinit_02100000.c", rs.Names(eur, usa, mapping), equal, similar,
                                {}, {}, set())
            self.assertEqual((port.problems, port.size, port.ranges, port.target, port.text),
                             ([], 8, {".init": (BASE + 8, BASE + 16)}, "src/usa/main/sinit_02100008.c",
                              "void __sinit_02100008(void) {}\n"))
            self.assertEqual(rs.settle(Path(d), [port], usa, {}), [port])

    def test_a_file_with_both_goes_by_its_text(self):
        """.init of a file with .text is no code of its own: size, twin and target come from .text."""
        unit = "src/main/func_02100008.c"
        eur = region("eur", [("__sinit_02100000", 0, code(1)), ("func_02100008", 0, code(2, 4))],
                     units={unit: ("main", {".init": (BASE, BASE + 8), ".text": (BASE + 8, BASE + 24)})})
        usa = region("usa", [("func_02100000", 0, code(0x70)), ("__sinit_02100008", 0, code(1)),
                             ("func_02100010", 0, code(2, 4))])
        eur.sections["main"] = eur.units[unit][1]
        usa.sections["main"] = {".init": (BASE + 8, BASE + 16), ".text": (BASE + 16, BASE + 32)}
        mapping, equal, similar = rs.map_addresses(eur, usa)
        with tempfile.TemporaryDirectory() as d:
            (Path(d) / "src/main").mkdir(parents=True)
            (Path(d) / unit).write_text("void func_02100008(void) {}\n", encoding="utf-8")
            port = rs.plan_unit(Path(d), unit, rs.Names(eur, usa, mapping), equal, similar, {}, {}, set())
        self.assertEqual((port.problems, port.size, port.target), ([], 16, "src/usa/main/func_02100010.c"))
        self.assertEqual(port.ranges, {".text": (BASE + 16, BASE + 32), ".init": (BASE + 8, BASE + 16)})


class TestHeaders(unittest.TestCase):
    def test_an_own_header_may_lack_a_nested_extern_used_as_an_argument(self):
        line = "extern void Notify(int code);\n"
        declaration = "extern int keys[4];\n"
        text = '#include "work.h"\nvoid f(void) { set(0, Notify, keys); }\n'
        for kept, copy in (("", True), ("extern int keys[];\nextern void Notify(int);\n", False)):
            port = rs.Port("src/main/f.c", "main", 4, "src/usa/main/f.c", text=text)
            rs.private_externs(port, line + declaration + "extern int unused;\n", kept, {"Notify", "keys", "unused"})
            self.assertEqual(line in port.text, copy)
            self.assertEqual(declaration in port.text, copy)
            self.assertNotIn("unused", port.text)

    def test_old_members_need_the_same_record_and_a_typed_access(self):
        new = ("typedef struct Work { unsigned char state : 2; unsigned char a; unsigned char b; } Work;\n"
               "enum { FIRST = 6, NEXT };\n")
        old = "typedef struct Work { unsigned char unk0 : 2; unsigned char unk1[2]; } Work;\n"
        source = "void f(Work *p) { p->state = FIRST; p->b++; other->state++; /* p->a */ }\n"
        result = rs.regional_members(source, new, old)
        self.assertIn("enum { FIRST = 6, NEXT };", result)
        self.assertIn("p->unk0 = FIRST; p->unk1[1]++; other->state++; /* p->a */", result)
        for changed in (old.replace(": 2", ": 3"), old.replace("[2]", "[3]"), old.replace("Work", "Other")):
            self.assertEqual(rs.regional_members(source, new, changed + "enum { NEXT };\n"), source)

    def test_a_carried_prototype_follows_the_definition_that_stays(self):
        path = "src/usa/game/functions.h"
        unit = "src/usa/main/set.c"
        old = "extern int Set(int, int);\n"
        new = "extern int Set(void (*)(int, struct Work *),\n               struct Work *);\n"
        definition = "int Set(int cb, int arg) { return cb != arg; }\n"
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            for file, text in ((path, old), (unit, definition)):
                (root / file).parent.mkdir(parents=True)
                (root / file).write_text(text, encoding="utf-8")
            usa = region("usa", [("Set", 0, code(1))], units={unit: ("main", {})})
            for gone, line, expected in ((set(), new, old), ({unit}, new, new),
                                         (set(), "int Set(int a, int b);\n", "int Set(int a, int b);\n")):
                headers = {path: line}
                rs.protect_prototypes(root, usa, headers, {}, gone)
                self.assertEqual(headers[path], expected)

    def test_keep_the_whole_regional_group_on_conflict_or_unclear_syntax(self):
        path = "src/usa/game/functions.h"
        unit = "src/usa/main/second.c"
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            old = "/* Events */\nextern int First(void), /* next */ Second(void); /* both */\n"
            for file, text in ((path, old),
                               (unit, "int Second(void) { return 0; }\n")):
                (root / file).parent.mkdir(parents=True)
                (root / file).write_text(text, encoding="utf-8")
            usa = region("usa", [("First", 0, code(1)), ("Second", 0, code(2))], units={unit: ("main", {})})
            for group in ("First(int), Second(void)", "First(int), Second(int)", "First(int), (Second)(int)",
                          "First(void (*cb)(int, int), int),\n    Second(int)", "flags[2], Second(int)",
                          "Second(int), *First(void)"):
                new = f"/* Calls */\nextern int {group}; /* events */\n"
                headers = {path: new + "int Next(void);\n"}
                rs.protect_prototypes(root, usa, headers, {}, set())
                expected = new if group == "First(int), Second(void)" else old
                self.assertEqual(headers[path], expected + "int Next(void);\n")
            body = "    unsigned char (*bytes)[2];\n    for (i = 0; i < count; i++) {}\n"
            headers = {path: body}
            rs.protect_prototypes(root, usa, headers, {}, set())
            self.assertEqual(headers[path], body)

    def test_calls_in_an_inline_body_are_no_prototypes(self):
        path = "src/usa/game/save.h"
        unit = "src/usa/main/request.c"
        old = ("static inline int readData(int a) {\n    return Request(a, 6);\n}\n"
               "static inline int writeData(int a) {\n    return Request(a, 7);\n}\n")
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            for file, text in ((path, "int Request(int, int);\n" + old),
                               (unit, "int Request(int a, int b) { return a + b; }\n")):
                (root / file).parent.mkdir(parents=True)
                (root / file).write_text(text, encoding="utf-8")
            usa = region("usa", [("Request", 0, code(1))], units={unit: ("main", {})})
            headers = {path: 'extern "C" {\nint Request(void *, int);\n}\n' + old}
            rs.protect_prototypes(root, usa, headers, {}, set())
            self.assertEqual(headers[path], 'extern "C" {\nint Request(int, int);\n}\n' + old)

    def test_a_byte_pointer_macro_can_use_an_independently_mapped_inner_label(self):
        eur = region("eur", [], extra=[("buffer", BASE), ("payload", BASE + 4)])
        usa = region("usa", [], extra=[("data_02100018", BASE + 24)])
        obj = rs.proven_objects.ProvenObject("main", "buffer", BASE, BASE + 8, "Fill", {"payload": BASE + 4})
        source = "extern unsigned char buffer[8];\n#define PAYLOAD (buffer + 4)\n"
        for offset, mapped_inner, ok in ((4, True, True), (5, True, False), (4, False, False)):
            mapping = {("main", BASE + 4): ("main", BASE + 24)} if mapped_inner else {}
            names = rs.Names(eur, usa, mapping)
            text = source.replace("+ 4", f"+ {offset}")
            result = rs.byte_pointer_macros(text, names, [obj])
            if ok:
                translated, unknown = rs.translate(result, names, "main", set(), header=True)
                self.assertEqual(unknown, [])
                self.assertIn("extern unsigned char data_02100018[];", translated)
                self.assertIn("#define PAYLOAD (&data_02100018[0])", translated)
            else:
                self.assertEqual(result, text)

    def test_missing_data_from_an_own_header_can_be_declared_locally(self):
        path = "src/jpn/game/scene.h"
        old = "/* region_sync: this region's own header */\nextern int kept[];\n"
        new = "extern int kept[2];\nextern int missing[3];\nextern int unknown;\n"
        other = region("jpn", [], extra=[("kept", BASE), ("missing", BASE + 8)])
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / path).parent.mkdir(parents=True)
            (root / path).write_text(old, encoding="utf-8")
            headers, removed = {path: new}, {}
            rs.protect_declarations(root, other, headers, {}, removed)
            self.assertEqual(removed, {path: {"missing": "extern int missing[3];\n"}})
            self.assertNotIn(path, headers)
            self.assertEqual((root / path).read_text(encoding="utf-8"), old)


    def test_a_suppressed_declaration_goes_only_to_a_consumer_of_that_header(self):
        path = "src/jpn/game/scene.h"
        line = "extern int cards[8];\n"
        headers = {"src/jpn/main/local.h": '#include "../game/scene.h"\n', path: ""}
        include = '#include "local.h"\n'
        use = "int n = sizeof(cards);\n"
        for text, expected in ((include + use, True), (include + "/* cards */\n", False),
                               (include + "static int cards[8];\n" + use, False),
                               (include + "int cards[8] = {0};\n" + use, False),
                               (include + "static struct { int n; } cards;\n" + use, False),
                               (include + "extern List cards;\n" + use, False), ('#include "other.h"\n' + use, False)):
            port = rs.Port("src/main/a.c", "main", 4, "src/jpn/main/a.c", text=text)
            rs.restore_declarations(port, {path: {"cards": line}}, headers.get)
            self.assertEqual(line in port.text, expected)

    def test_an_outer_header_follows_a_regional_include(self):
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            game = root / "include/game"
            game.mkdir(parents=True)
            (game / "inner.h").write_text("extern int cards[8];\n", encoding="utf-8")
            (game / "outer.h").write_text('#include /* note */ "inner.h"\n', encoding="utf-8")
            (game / "shared.h").write_text('/* #include "inner.h" */\n', encoding="utf-8")
            self.assertEqual(rs.own_game_headers(root, region("eur", [], extra=[("cards", BASE)])),
                             {"game/inner.h", "game/outer.h"})
            self.assertEqual(rs.own_game_headers(root, region("eur", [])), set())

    def test_a_shared_declaration_may_be_needed_in_another_module(self):
        path = "src/jpn/game/scene.h"
        one, two = "src/jpn/overlay001/a.c", "src/jpn/overlay002/b.c"
        other = region("jpn", [], extra=[("cards", BASE)], units={one: ("ov001", {}), two: ("ov002", {})})
        include = '#include "../game/scene.h"\n'
        line = "extern int cards[8];\n"
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            for file, text in ((path, '#include "old_cards.h"\n'), ("src/jpn/game/old_cards.h", line),
                               (one, include + "extern int cards[];\n"), (two, include + "int n = sizeof(cards);\n")):
                (root / file).parent.mkdir(parents=True, exist_ok=True)
                (root / file).write_text(text, encoding="utf-8")
            headers = {path: line}
            rs.protect_declarations(root, other, headers, {})
            self.assertEqual(headers[path], line)

    def test_a_new_data_declaration_cannot_conflict_with_a_local_one(self):
        path = "src/jpn/game/scene.h"
        source = "src/jpn/main/use.c"
        other = region("jpn", [], extra=[("cards", BASE), ("request", BASE + 8)], units={source: ("main", {})})
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            for file in (source, path):
                (root / file).parent.mkdir(parents=True)
            (root / path).write_text("", encoding="utf-8")
            for local, keep in (("extern const List cards;", False), ("extern const int cards[8];", True),
                                ("/* extern const List cards; */", True)):
                (root / source).write_text('#include "../game/scene.h"\nextern char request[];\n' + local + "\n",
                                           encoding="utf-8")
                headers = {path: "/* Eight numbers. */\nextern const int cards[8];\n"
                                 "extern Message request;\n#define VALUE request.value\n"}
                rs.protect_declarations(root, other, headers, {})
                self.assertEqual("cards" in headers[path], keep)
                self.assertEqual("Eight numbers" in headers[path], keep)
                self.assertIn("extern Message request;", headers[path])

    def test_a_conflicting_consumer_can_reach_the_new_header_indirectly(self):
        path, outer, unit = "src/usa/game/a.h", "src/usa/game/b.h", "src/usa/main/read.c"
        usa = region("usa", [], extra=[("items", BASE)], units={unit: ("main", {})})
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            for name, text in ((path, ""), (outer, ""), (unit, '#include "../game/b.h"\nextern char items[];\n')):
                (root / name).parent.mkdir(parents=True, exist_ok=True)
                (root / name).write_text(text, encoding="utf-8")
            for includes in (True, False):
                headers = {path: "/* Size in words. */\nextern int items[8];\n", outer: '#include "a.h"\n' if includes else ""}
                rs.protect_declarations(root, usa, headers, {})
                self.assertEqual(headers[path] == "", includes)


    def test_a_header_that_only_the_region_has_is_there_for_the_files_that_stay(self):
        with tempfile.TemporaryDirectory() as d:
            game = Path(d) / "src/usa/game"
            game.mkdir(parents=True)
            (game / "match_record.h").write_text("extern int func_02100000(void);\n", encoding="utf-8")
            (game / "shared.h").write_text("old\n", encoding="utf-8")
            found = rs.all_headers(Path(d), "usa", {"src/usa/game/shared.h": "new\n"}, {"func_02100000": "Match_Get"})
        self.assertEqual(found, {"src/usa/game/match_record.h": "extern int Match_Get(void);\n",
                                 "src/usa/game/shared.h": "new\n"})

    def drop(self, files: dict[str, str], history: tuple[str, ...], headers=(), texts=None) -> list[str]:
        """What dropped_headers() names when EUR once had the files of `history`."""
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)

            def git(*args: str) -> None:
                subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@example.invalid", *args],
                               cwd=root, check=True, capture_output=True)
            git("init", "-q")
            for path in history:
                (root / path).parent.mkdir(parents=True, exist_ok=True)
                (root / path).write_text("old\n", encoding="utf-8")
            git("add", "-A")
            git("commit", "-q", "--allow-empty", "-m", "before")
            for path in history:
                (root / path).unlink()
            for path, text in files.items():
                (root / path).parent.mkdir(parents=True, exist_ok=True)
                (root / path).write_text(text, encoding="utf-8")
            found, self.unclear = rs.dropped_headers(root, "usa", set(), dict.fromkeys(headers, "new\n"), texts or {})
            return found

    OLD = "src/usa/overlay009/ov009_core.h"
    WAS = ("src/overlay009/ov009_core.h",)

    def test_a_header_goes_that_eur_has_no_more(self):
        self.assertEqual(self.drop({self.OLD: "x\n"}, self.WAS), [self.OLD])
        self.assertEqual(self.drop({"src/usa/game/a.h": "x\n"}, ("include/game/a.h",)), ["src/usa/game/a.h"])

    def test_a_header_stays_that_is_the_regions_own_or_still_in_eur(self):
        self.assertEqual(self.drop({self.OLD: f"/* {rs.OWN_HEADER}. */\n"}, self.WAS), [])
        self.assertEqual(self.drop({self.OLD: "x\n"}, ()), [])              # EUR never had it: written by hand
        self.assertEqual(self.drop({self.OLD: "x\n", self.WAS[0]: "x\n"}, self.WAS), [])
        self.assertEqual(self.drop({self.OLD: "x\n"}, self.WAS, headers=[self.OLD]), [])

    def test_a_header_stays_while_a_file_includes_it(self):
        for path, line in (("src/usa/overlay009/a.c", '#include "ov009_core.h"'),
                           ("src/usa/overlay010/a.cpp", '#include "../overlay009/ov009_core.h"'),
                           ("src/usa/overlay009/a.s", '    .include "ov009_core.h"'),
                           ("src/usa/game/b.h", "#include <../overlay009/ov009_core.h>")):
            with self.subTest(path):
                self.assertEqual(self.drop({self.OLD: "x\n", path: line + "\n"}, self.WAS), [])
        other = {self.OLD: "x\n", "src/usa/overlay009/a.c": '#include "../game/ov009_core.h"\n',
                 "src/usa/game/ov009_core.h": "x\n"}
        self.assertEqual(self.drop(other, self.WAS), [self.OLD])            # the other header of that name

    def test_what_the_run_writes_decides_who_includes_a_header(self):
        user = "src/usa/overlay009/a.c"
        files, line = {self.OLD: "x\n", user: '#include "ov009_core.h"\n'}, '#include "ov009_core.h"\n'
        self.assertEqual(self.drop(files, self.WAS, texts={user: "int a;\n"}), [self.OLD])
        self.assertEqual(self.drop(files, self.WAS, texts={user: None}), [self.OLD])
        self.assertEqual(self.drop({self.OLD: "x\n"}, self.WAS, texts={user: line}), [])

    def test_a_header_stays_and_is_reported_where_it_is_unclear_who_uses_it(self):
        for path, line in (("src/usa/overlay009/a.c", '#define H "ov009_core.h"\n#include H'),
                           ("src/usa/overlay009/a.c", '#include "OV009_Core.h"'),
                           ("src/usa/overlay009/a.c", '#include "elsewhere/ov009_core.h"'),
                           ("src/usa/overlay009/a.hpp", '#include "missing/../ov009_CORE.h"')):
            with self.subTest(line):
                self.assertEqual(self.drop({self.OLD: "x\n", path: line + "\n"}, self.WAS), [])
                self.assertEqual(self.unclear, {self.OLD: path})
        for path, line in (("src/usa/overlay009/a.c", "/* as in ov009_core.h */ // ov009_core.h"),
                           ("src/usa/overlay009/a.s", "; ov009_core.h"),
                           ("src/usa/overlay009/a.c", '#include "my_ov009_core.h"')):
            with self.subTest(line):
                self.assertEqual(self.drop({self.OLD: "x\n", path: line + "\n"}, self.WAS), [self.OLD])
                self.assertEqual(self.unclear, {})

    def test_unusual_forms_of_include_and_mark_are_seen(self):
        for path, line in (("src/usa/overlay009/a.c", '/* first */ #include "ov009_core.h"'),
                           ("src/usa/overlay009/a.c", '#include \\\n    "ov009_core.h"'),
                           ("src/usa/overlay010/a.c", '#include "..\\overlay009\\ov009_core.h"'),
                           ("src/usa/overlay009/a.hpp", '#include "ov009_core.h"'),
                           ("src/main/a.c", '#include "../usa/overlay009/ov009_core.h"')):
            with self.subTest(line):
                self.assertEqual(self.drop({self.OLD: "x\n", path: line + "\n"}, self.WAS), [])
                self.assertEqual(self.unclear, {})
        self.assertEqual(self.drop({self.OLD: "/* region_sync: this region's\n * own header. */\n"}, self.WAS), [])

    def test_headers_that_only_include_each_other_go_together(self):
        second, was = "src/usa/overlay009/ov009_more.h", (*self.WAS, "src/overlay009/ov009_more.h")
        files = {self.OLD: '#include "ov009_more.h"\n', second: "x\n"}
        self.assertEqual(self.drop(files, was), [self.OLD, second])
        files["src/usa/overlay009/a.c"] = '#include "ov009_core.h"\n'
        self.assertEqual(self.drop(files, was), [])                         # one keeps the other

    def test_the_header_that_a_region_wrote_itself_is_never_replaced(self):
        with tempfile.TemporaryDirectory() as d:
            game = Path(d) / "src/usa/game"
            game.mkdir(parents=True)
            (game / "own.h").write_text(f"/* {rs.OWN_HEADER}. */\n", encoding="utf-8")
            (game / "carried.h").write_text("old\n", encoding="utf-8")
            new = {f"src/usa/game/{n}.h": "new\n" for n in ("own", "carried", "fresh")}
            self.assertEqual(sorted(rs.without_own(Path(d), new)), ["src/usa/game/carried.h", "src/usa/game/fresh.h"])


class TestOwnHeaderMark(unittest.TestCase):
    MARKS = ("/* region_sync: this region's own header. */\n", "/* region_sync: this region's\n * own header. */\n",
             "/* Laid out for USA. region_sync:\r\n   this region's own\r\n   header */\r\n",
             "// region_sync: this\n// region's own header\n")

    def test_a_mark_broken_over_two_lines_protects_from_removal_and_from_eurs_text(self):
        path = "src/usa/game/own.h"
        for mark in self.MARKS:
            with self.subTest(mark), tempfile.TemporaryDirectory() as d:
                self.assertTrue(rs.is_own_header(mark))
                (Path(d) / path).parent.mkdir(parents=True)
                (Path(d) / path).write_bytes((mark + "int a;\n").encode())
                self.assertEqual(rs.without_own(Path(d), {path: "int b;\n"}), {})
                with mock.patch.object(rs, "eur_had", return_value=True):
                    self.assertEqual(rs.dropped_headers(Path(d), "usa", set(), {}, {}), ([], {}))

    def test_other_words_are_no_mark(self):
        for text in ("/* The region's own header. */\n", "/* region_sync: this region's header */\n", "int own;\n"):
            with self.subTest(text):
                self.assertFalse(rs.is_own_header(text))


class TestKeptDeclarations(unittest.TestCase):
    """What a file that stays gets from the header it had, when the new one says less."""
    OLD = "/* notes */\nextern char func_ov008_02100000[];\nextern int func_ov008_02100010(void);\n"

    def test_a_declaration_the_new_header_lacks_is_kept(self):
        text = '#include "core.h"\nint f(void) { return func_ov008_02100010(); }\n'
        self.assertEqual(rs.keep_declarations(text, self.OLD, "int x;\n"),
                         '#include "core.h"\n\nextern int func_ov008_02100010(void);\n'
                         "int f(void) { return func_ov008_02100010(); }\n")
        self.assertEqual(rs.keep_declarations(text, self.OLD, self.OLD), text)

    def test_a_file_that_declares_the_name_itself_gets_nothing(self):
        for own in ("extern struct State func_ov008_02100000;\n", "typedef struct { int a; } S; extern S func_ov008_02100000;\n",
                    "static char func_ov008_02100000[4];\n", "extern int a, func_ov008_02100000[4];\n"):
            with self.subTest(own):
                text = f"#include <nitro/gx.h>\n{own}int f(void) {{ return *(int *)&func_ov008_02100000; }}\n"
                self.assertEqual(rs.keep_declarations(text, self.OLD, ""), text)

    def test_only_headers_that_the_file_includes_count(self):
        headers = {"src/usa/overlay008/core.h": '#include "../game/more.h"\nint one;\n', "src/usa/game/more.h": "int two;\n",
                   "include/game/shared.h": "int three;\n", "src/usa/overlay008/other.h": "int four;\n"}
        for include, words in (("<nitro/gx.h>", ""), ('"core.h"', "one two"), ('"game/shared.h"', "three")):
            with self.subTest(include):
                found = rs.reached_headers("src/usa/overlay008/a.c", f"#include {include}\n", headers.get)
                self.assertEqual(sorted(w for w in ("one", "two", "three", "four") if w in found), sorted(words.split()))


class TestRemovedHeaders(unittest.TestCase):
    """Whole runs of the tool on a small tree: EUR had src/overlay009/old.h and include/game/a.h, and dropped both."""
    GAME, OLD, TEN = "src/usa/game/a.h", "src/usa/overlay009/old.h", "src/usa/overlay010/ov010_core.h"

    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        for region_name in ("eur", "usa"):
            self.write(f"config/{region_name}/arm9/symbols.txt", "")
            self.write(f"config/{region_name}/arm9/delinks.txt", "")
            self.write(f"extract/{region_name}/arm9_overlays/overlays.yaml", "")
            self.write(f"extract/{region_name}/arm9/arm9.bin", "")
            self.write(f"extract/{region_name}/arm9/arm9.yaml", "base_address: 33554432\n")
        for name in ("reference", "fake_match"):
            self.write(f"tools/{name}_baseline.txt", "")
        self.write("include/game/a.h", "old\n")
        self.write("src/overlay009/old.h", "old\n")
        self.git("init", "-q")
        self.git("add", "-A")
        self.git("commit", "-q", "-m", "before")
        (self.root / "include/game/a.h").unlink()
        (self.root / "src/overlay009/old.h").unlink()
        self.write(self.GAME, "int a;\n")

    def git(self, *args: str) -> None:
        subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@example.invalid", *args],
                       cwd=self.root, check=True, capture_output=True)

    def write(self, path: str, text: str) -> None:
        (self.root / path).parent.mkdir(parents=True, exist_ok=True)
        (self.root / path).write_text(text, encoding="utf-8", newline="\n")

    def has(self, path: str) -> bool:
        return (self.root / path).is_file()

    def run_tool(self, *args: str) -> str:
        out = io.StringIO()
        with mock.patch.object(rs, "ROOT", self.root), contextlib.redirect_stdout(out):
            self.assertEqual(rs.main(["--version", "usa", "--jobs", "1", *args]), 0, out.getvalue())
        return out.getvalue()

    def test_a_header_stays_for_the_header_of_a_module_that_is_not_written(self):
        self.write("src/overlay010/ov010_core.h", "int ten;\n")                     # EUR took the include out
        self.write(self.TEN, '#include "../game/a.h"\nint ten;\n')
        self.assertNotIn(" goes: ", self.run_tool("--module", "ov009", "--write"))
        self.assertTrue(self.has(self.GAME))
        self.run_tool("--module", "ov010", "--write")                               # now nobody includes it
        self.assertFalse(self.has(self.GAME))

    def test_a_header_stays_for_a_dropped_header_of_a_module_that_is_not_written(self):
        self.write("src/usa/overlay009/old.h", '#include "../game/a.h"\n')
        self.run_tool("--module", "ov010", "--write")
        self.assertTrue(self.has(self.OLD) and self.has(self.GAME))
        self.run_tool("--write")
        self.assertFalse(self.has(self.OLD) or self.has(self.GAME))

    def test_a_header_stays_that_is_included_through_other_headers(self):
        self.write("src/usa/game/own.h", f'/* {rs.OWN_HEADER} */\n#include "a.h"\n')
        self.write("src/usa/overlay010/x.s", '    .include "../game/own.h"\n')
        self.run_tool("--write")
        self.assertTrue(self.has(self.GAME))

    def test_without_write_nothing_is_removed(self):
        self.write(self.OLD, "x\n")
        out = self.run_tool()
        self.assertIn(f"{self.GAME} goes", out)
        self.assertIn(f"{self.OLD} goes", out)
        self.assertTrue(self.has(self.GAME) and self.has(self.OLD))
        self.run_tool("--write")
        self.assertFalse(self.has(self.GAME) or self.has(self.OLD))

    def test_the_last_look_is_at_the_files_on_disk(self):
        self.write("src/usa/main/x.s", '    .include "../game/a.h"\n')
        plan = {"good": [], "stays": [], "headers": {}, "renames": {}, "names": None, "dropped": [self.GAME]}
        self.assertEqual(rs.write_plan(self.root, "usa", set(), plan), {"headers kept after all": 1})
        self.assertTrue(self.has(self.GAME))

    def test_an_unclear_use_is_told(self):
        self.write("src/usa/main/x.s", '    .include "../game/A.h"\n')
        self.assertIn(f"{self.GAME} stays, though EUR has it no more: src/usa/main/x.s", self.run_tool("--write"))
        self.assertTrue(self.has(self.GAME))

    def test_a_run_that_stops_half_way_leaves_every_include_whole(self):
        first, second = "src/usa/overlay009/a.c", "src/usa/overlay009/b.c"
        for path in (first, second):
            self.write(path, '#include "../game/a.h"\nint x;\n')
        ranges = {".text": (BASE, BASE + 4)}
        ports = [rs.Port(p.replace("usa/", ""), "ov009", 4, p, ranges, "int x;\n", replaces=[p]) for p in (first, second)]
        plan = {"good": ports, "stays": [], "headers": {}, "renames": {}, "names": None, "dropped": [self.GAME]}
        real = rs.write_text

        def stops(path: Path, text: str) -> bool:
            if path == self.root / second:
                raise KeyboardInterrupt
            return real(path, text)

        with mock.patch.object(rs, "module_dirs", return_value={}):
            with mock.patch.object(rs, "write_text", stops), self.assertRaises(KeyboardInterrupt):
                rs.write_plan(self.root, "usa", set(), plan)
            self.assertIn("a.h", (self.root / second).read_text(encoding="utf-8"))
            self.assertTrue(self.has(self.GAME))
            self.assertEqual(rs.write_plan(self.root, "usa", set(), plan)["headers removed"], 1)    # the next run
        self.assertEqual((self.root / second).read_text(encoding="utf-8"), "int x;\n")
        self.assertFalse(self.has(self.GAME))


@unittest.skipUnless((rs.ROOT / "tools/mwccarm/2.0/sp1p5/mwccarm.exe").is_file()
                     and (os.name == "nt" or os.environ.get("WINE")), "needs the ARM compiler")
class TestCompiler(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        compile_unit = rs.compile_unit
        project = rs.ROOT

        def compile_here(root, *args):
            return compile_unit(project, *args)

        self.enterContext(mock.patch.object(rs, "compile_unit", compile_here))
        for name in ("reference", "fake_match"):
            self.write(f"tools/{name}_baseline.txt", "")

    def write(self, path, text):
        (self.root / path).parent.mkdir(parents=True, exist_ok=True)
        (self.root / path).write_text(text, encoding="utf-8")

    def test_an_unselected_consumer_can_stop_the_run(self):
        one, two = "src/usa/overlay001/a.c", "src/usa/overlay002/b.c"
        scene, old = "src/usa/game/scene.h", "src/usa/game/old.h"
        line = "extern int cards[8];\n"
        self.write(scene, "")
        self.write(old, line)
        self.write(one, '#include "../game/scene.h"\nextern int cards[];\nint first(void) { return cards[0]; }\n')
        self.write("src/usa/overlay002/local.h", '#include "../game/scene.h"\n#include "../game/old.h"\n')
        self.write(two, '#include "local.h"\nint count(void) { return sizeof(cards); }\n')
        other = region("usa", [], extra=[("cards", BASE)], units={one: ("ov001", {}), two: ("ov002", {})})
        for kept, status in ((line, 0), ("", 1)):
            out = io.StringIO()
            with (mock.patch.object(rs, "ROOT", self.root), contextlib.redirect_stdout(out),
                  mock.patch.object(rs, "load_region", side_effect=[region("eur", []), other]),
                  mock.patch.object(rs, "region_headers", return_value=({scene: line, old: kept}, []))):
                result = rs.main(["--version", "usa", "--module", "ov001"])
            self.assertEqual(result, status, out.getvalue())
            if status:
                self.assertIn(two, out.getvalue())
                self.assertIn("nothing written", out.getvalue())

    def test_data_replaces_a_registered_listing_only_with_all_its_labels(self):
        # Made-up regions. The caller names the two ends, leaving the middle word to order.
        unit, old = "src/main/data/values.c", "src/usa/main/data/values.s"
        text = "int first = 22;\nint middle = 11;\nint last = 33;\n"
        self.write(old, "")
        for name, source in (("eur", unit), ("usa", old)):
            config = f"config/{name}/arm9"
            symbols = "func_02100000 kind:function(arm,size=0x8) addr:0x02100000\n"
            # The compiler puts middle first in this example.
            for at, label in zip((BASE + 8, BASE + 12, BASE + 16), ("middle", "first", "last"), strict=True):
                symbol = label if name == "eur" else f"data_{at:08x}"
                symbols += f"{symbol} kind:data(any) addr:0x{at:08x}\n"
            self.write(f"{config}/symbols.txt", symbols)
            self.write(f"{config}/relocs.txt", "from:0x02100000 kind:load to:0x02100008 module:main\n"
                       "from:0x02100004 kind:load to:0x02100010 module:main\n")
            self.write(f"{config}/delinks.txt",
                       "    .text start:0x02100000 end:0x02100008 kind:code align:4\n"
                       "    .data start:0x02100008 end:0x02100014 kind:data align:4\n\n"
                       f"{source}:\n    complete\n    .data start:0x02100008 end:0x02100014\n")
            self.write(f"extract/{name}/arm9_overlays/overlays.yaml", "")
            self.write(f"extract/{name}/arm9/arm9.yaml", f"base_address: {BASE}\n")
            image = struct.pack("<5I", BASE + 8, BASE + 16, 11, 22, 33)
            (self.root / f"extract/{name}/arm9/arm9.bin").write_bytes(image)
        self.write(unit, "int middle[3] = {11, 22, 33};\n")
        refused = rs.make_plan(self.root, "usa", set(), 1)
        self.assertEqual(refused["good"], [])
        self.assertIn("nobody would define first", refused["ports"][0].problems[0])
        self.write(unit, text)
        plan = rs.make_plan(self.root, "usa", set(), 1)
        self.assertEqual(plan["data_names"], (2, 1))
        self.assertEqual(plan["ports"][0].problems, [])
        [port] = plan["good"]
        self.assertEqual(port.defines, {"first", "middle", "last"})
        self.assertEqual(port.replaces, [old])
        rs.write_plan(self.root, "usa", set(), plan)
        self.assertFalse((self.root / old).exists())
        self.assertEqual((self.root / port.target).read_text(encoding="utf-8"), text)
        self.assertEqual(rs.load_region(self.root, "usa").units,
                         {port.target: ("main", {".data": (BASE + 8, BASE + 20)})})
        self.write("config/usa/arm9/symbols.txt",
                   "middle kind:data(any) addr:0x02100008 ambiguous\n"
                   "first kind:data(any) addr:0x0210000c\n")
        self.assertEqual(rs.load_region(self.root, "usa").ambiguous, {("main", BASE + 8)})


class TestPendingObjects(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.enterContext(mock.patch.object(rs, "ROOT", self.root))
        self.pending = self.root / "pending.tsv"
        self.report = self.root / "left.json"
        self.pending.write_text("main\tcards\t0x02100010\t0x02100018\tRead uses 0x8 bytes\n", encoding="utf-8")
        config = self.root / "config/usa/arm9"
        config.mkdir(parents=True)
        (config / "symbols.txt").write_text(
            "Read kind:function(arm,size=0x8) addr:0x02100000\n"
            "Clear kind:function(arm,size=0x8) addr:0x02100008\n"
            "cards kind:data(any) addr:0x02100010\npart kind:data(any) addr:0x02100014\n", encoding="utf-8")
        (config / "relocs.txt").write_text(
            "from:0x02100004 kind:load to:0x02100014 module:main\n"
            "from:0x0210000c kind:load to:0x02100010 module:main\n", encoding="utf-8")
        (config / "delinks.txt").write_text(
            "    .data start:0x02100010 end:0x02100018\n"
            "src/usa/main/a.c:\n    complete\n    .data start:0x02100010 end:0x02100014\n"
            "src/usa/main/b.c:\n    complete\n    .data start:0x02100014 end:0x02100018\n", encoding="utf-8")
        for path in ("tools/reference_baseline.txt", "tools/fake_match_baseline.txt",
                     "src/main/cards.c", "src/main/read.c", "src/usa/main/a.c", "src/usa/main/b.c"):
            (self.root / path).parent.mkdir(parents=True, exist_ok=True)
            (self.root / path).write_text("", encoding="utf-8")

    def sync(self, reject=False, second=None):
        funcs = [("Read", 0, code(1)), ("Clear", 0, code(7))]
        refs = [(BASE + 4, "load", BASE + 20), (BASE + 12, "load", BASE + 16)]
        eur, usa = [region(name, funcs, refs, [("cards", BASE + 16), ("part", BASE + 20)]) for name in ("eur", "usa")]
        for item in (eur, usa):
            item.images["main"] = (BASE, code(1) + code(7) + code(3))
            item.sections["main"][".data"] = (BASE + 16, BASE + 24)
        eur.units = {"src/main/cards.c": ("main", {".data": (BASE + 16, BASE + 24)}),
                     "src/main/read.c": ("main", {".text": (BASE, BASE + 8)})}
        usa.units = {"src/usa/main/a.c": ("main", {".data": (BASE + 16, BASE + 20)}),
                     "src/usa/main/b.c": ("main", {".data": (BASE + 20, BASE + 24)})}

        def compile_unit(root, shadow, region, path, text):
            obj = shadow / "unit.o"
            if path.endswith("/a.c"):
                if reject:
                    return "cannot build the replacement"
                obj.write_bytes(small_elf(code(3), "cards", None, ".data", second=second))
            else:
                obj.write_bytes(small_elf(code(1), "Read", ("cards", 4)))
            return obj

        with mock.patch.object(rs, "load_region", side_effect=[eur, usa]), \
                mock.patch.object(rs, "compile_unit", compile_unit), contextlib.redirect_stdout(io.StringIO()) as out:
            status = rs.main(["--version", "usa", "--jobs", "1", "--pending-objects", str(self.pending),
                              "--report", str(self.report)])
        return status, out.getvalue()

    def test_the_port_replaces_both_parts_and_its_reader_uses_the_pending_object(self):
        status, output = self.sync()
        self.assertEqual(status, 0, output)
        self.assertEqual(json.loads(self.report.read_text(encoding="utf-8")), [])
        self.assertFalse((self.root / "config/usa/proven_objects.txt").exists())

    def test_two_definitions_in_one_port_do_not_make_one_object(self):
        status, output = self.sync(second=("part", 4))
        self.assertEqual(status, 1, output)
        self.assertIn("cards needs one EUR port defining the whole object", output)
        self.assertFalse(self.report.exists())

    def test_if_the_parts_stay_the_strict_check_stops_even_the_report(self):
        status, output = self.sync(reject=True)
        self.assertEqual(status, 1)
        self.assertIn("cards goes past 0x02100014, the end of src/usa/main/a.c", output)
        self.assertFalse(self.report.exists())

    def test_the_report_cannot_overwrite_the_regions_list(self):
        self.report = self.root / "config/usa/proven_objects.txt"
        self.report.write_text("# approved\n", encoding="utf-8")
        status, output = self.sync()
        self.assertEqual(status, 1, output)
        self.assertEqual(self.report.read_text(encoding="utf-8"), "# approved\n")

    def test_a_port_covering_the_object_must_replace_every_old_piece(self):
        usa = region("usa", [], units={"a.c": ("main", {".data": (BASE, BASE + 4)}),
                                       "b.c": ("main", {".data": (BASE + 4, BASE + 8)})})
        obj = rs.proven_objects.ProvenObject("main", "cards", BASE, BASE + 8, "Read uses 0x8 bytes")
        port = rs.Port("src/main/cards.c", "main", 0, "a.c", {".data": (BASE, BASE + 8)},
                       defines={"cards"}, replaces=["a.c"], data_objects={"cards": (BASE, BASE + 8)})
        with self.assertRaisesRegex(rs.proven_objects.ProvenObjectsError, "replacing all its parts"):
            rs.check_replacements(self.root, usa, [port], [obj])


class TestWrite(unittest.TestCase):
    def test_pending_writes_protect_approved_bases_and_readers_before_changing_files(self):
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / "config/usa/proven_objects.txt"
            path.parent.mkdir(parents=True)
            line = "main\tcards\t0x02100008\t0x02100010\tRead uses 0x8 bytes\n"
            path.write_text(line, encoding="utf-8")
            symbols = path.parent / "arm9/symbols.txt"
            symbols.parent.mkdir()
            original = ("Read kind:function(arm,size=0x8) addr:0x02100000\n"
                        "cards kind:data(any) addr:0x02100008\nend kind:data(any) addr:0x02100010\n")
            symbols.write_text(original, encoding="utf-8")
            symbols.with_name("relocs.txt").write_text(
                "from:0x02100000 kind:load to:0x02100008 module:main\n", encoding="utf-8")
            plan = {"good": [], "stays": [], "headers": {}, "renames": {},
                    "planned_delinks": {}, "dropped": []}
            for old in ("Read", "cards"):
                plan["renames"] = {old: "NewName"}
                with self.assertRaisesRegex(rs.proven_objects.ProvenObjectsError, old):
                    rs.write_plan(Path(d), "usa", set(), plan)
                self.assertEqual(symbols.read_text(encoding="utf-8"), original)
            plan["renames"] = {"end": "next"}
            rs.write_plan(Path(d), "usa", set(), plan)
            self.assertIn("next kind:data", symbols.read_text(encoding="utf-8"))
            self.assertEqual(path.read_text(encoding="utf-8"), line)

    def test_a_new_name_reaches_every_file_of_the_region_and_no_baseline(self):
        line = "usa\tsrc/usa/main/func_02100008.s\twrong-target\t.text+0x4 original ABS32 data_02200000+0x0\n"
        files = {"config/usa/arm9/symbols.txt": ("func_02100008 kind:function(arm,size=0x8) addr:0x02100008\n",
                                                 "Text_Draw kind:function(arm,size=0x8) addr:0x02100008\n"),
                 "config/usa/proven_objects.txt": ("main\tdata_02200000\t0x02200000\t0x02200008\tfunc_02100008 clears it\n",
                                                   "main\tdata_02200000\t0x02200000\t0x02200008\tText_Draw clears it\n"),
                 "src/usa/main/func_02100008.s": ("func_02100008:\n", "Text_Draw:\n"),
                 "src/main/func_02100008.c": ("func_02100008\n", "func_02100008\n"),
                 "tools/reference_baseline.txt": (line, line)}
        plan = {"good": [], "stays": [], "headers": {}, "renames": {"func_02100008": "Text_Draw"}, "names": None,
                "dropped": []}
        with tempfile.TemporaryDirectory() as d:
            for path, (old, _new) in files.items():
                (Path(d) / path).parent.mkdir(parents=True, exist_ok=True)
                (Path(d) / path).write_text(old, encoding="utf-8")
            rs.write_plan(Path(d), "usa", set(), plan)
            self.assertEqual({path: (Path(d) / path).read_text(encoding="utf-8") for path in files},
                             {path: new for path, (_old, new) in files.items()})

    def test_a_new_name_never_changes_the_bytes_of_a_string(self):
        old = {"text.s": 'func_02100008:\n        .asciz "func_02100008"    ; isn\'t func_02100008, it\'s a text\n',
               "a.c": 'char *s = "a \\" func_02100008"; /* func_02100008 */\nint c = \'"\' + func_02100008;\n',
               "a.h": '#include "func_02100008.h"\nextern int func_02100008;\n'}
        new = {"text.s": 'Text_Draw:\n        .asciz "func_02100008"    ; isn\'t Text_Draw, it\'s a text\n',
               "a.c": 'char *s = "a \\" func_02100008"; /* Text_Draw */\nint c = \'"\' + Text_Draw;\n',
               "a.h": '#include "func_02100008.h"\nextern int Text_Draw;\n'}
        plan = {"good": [], "stays": [], "headers": {}, "renames": {"func_02100008": "Text_Draw"}, "names": None,
                "dropped": []}
        with tempfile.TemporaryDirectory() as d:
            folder = Path(d) / "src/usa/main"
            folder.mkdir(parents=True)
            for name, text in old.items():
                (folder / name).write_text(text, encoding="utf-8", newline="\n")
            rs.write_plan(Path(d), "usa", set(), plan)
            self.assertEqual({name: (folder / name).read_text(encoding="utf-8") for name in old}, new)

    def test_a_character_constant_keeps_its_value_also_outside_the_selected_modules(self):
        plan = {"good": [], "stays": [], "headers": {}, "renames": {"HUD": "Draw"}, "names": None, "dropped": []}
        with tempfile.TemporaryDirectory() as d:
            for module in ("main", "overlay001"):
                file = Path(d) / f"src/usa/{module}/menu.cpp"
                file.parent.mkdir(parents=True)
                file.write_text("int id = 'HUD'; int tag = 'HUD\\0'; int gap = 'HUD '; int at = HUD;\n", encoding="utf-8")
            rs.write_plan(Path(d), "usa", {"main"}, plan)
            for module in ("main", "overlay001"):       # who uses the symbol follows its name, wherever it is
                self.assertEqual((Path(d) / f"src/usa/{module}/menu.cpp").read_text(encoding="utf-8"),
                                 "int id = 'HUD'; int tag = 'HUD\\0'; int gap = 'HUD '; int at = Draw;\n")


class TestEntries(unittest.TestCase):
    OLD = ("    .text       start:0x02100000 end:0x02100020 kind:code align:32\n\n"
           "src/usa/main/a.s:\n    complete\n    .text start:0x02100000 end:0x02100010\n"
           "src/usa/main/b.s:\n    complete\n    .text start:0x02100010 end:0x02100018\n")

    def settle(self, *ranges: rs.Ranges, units=None, root=Path(".")) -> tuple[list[rs.Port], list[rs.Port]]:
        usa = region("usa", [], units=units or {
            "src/usa/main/a.s": ("main", {".text": (BASE, BASE + 0x10)}),
            "src/usa/main/b.s": ("main", {".text": (BASE + 0x10, BASE + 0x18)})})
        ports = [rs.Port(f"src/main/{i}.c", "main", 4, f"src/usa/main/{i}.c", r) for i, r in enumerate(ranges)]
        return ports, rs.settle_ranges(root, ports, usa, {})

    def test_an_entry_is_replaced_only_as_a_whole(self):
        ports, good = self.settle({".text": (BASE, BASE + 8)}, {".text": (BASE + 0x10, BASE + 0x18)})
        self.assertEqual([p.target for p in good], ["src/usa/main/1.c"])
        self.assertIn("also covers", ports[0].problems[0])
        _, good = self.settle({".text": (BASE, BASE + 8)}, {".text": (BASE + 8, BASE + 0x10)})
        self.assertEqual(len(good), 2)

    def test_the_new_entries_name_the_data_too(self):
        _, good = self.settle({".text": (BASE, BASE + 0x10), ".data": (0x02200000, 0x02200004)})
        text = rs.new_delinks(self.OLD, good)
        self.assertNotIn("a.s", text)
        self.assertIn("src/usa/main/0.c:\n    complete\n    .text start:0x02100000 end:0x02100010\n"
                      "    .data start:0x02200000 end:0x02200004\n", text)
        self.assertIn("src/usa/main/b.s:\n    complete\n    .text start:0x02100010 end:0x02100018\n", text)
        self.assertTrue(text.startswith(self.OLD.split("\n")[0]))

    def test_only_a_file_that_shares_nothing_is_left_as_entered(self):
        mine, rest = {".text": (BASE, BASE + 0x10)}, {".text": (BASE + 8, BASE + 0x10)}
        for units, entered in (({"src/usa/main/0.c": ("main", mine)}, True),
                               ({"src/usa/main/0.c": ("main", mine), "src/usa/main/b.c": ("main", rest)}, False)):
            [port], _ = self.settle(mine, units=units)
            self.assertEqual(rs.is_entered(port, region("usa", [], units=units)), entered)

    def test_an_entry_with_empty_lines_inside_is_replaced_too(self):
        _, good = self.settle({".text": (BASE, BASE + 0x10)})
        old = self.OLD.replace("a.s:\n    complete\n", "a.s:\n\n    complete\n\n")
        text = rs.new_delinks(old, good)
        self.assertNotIn("a.s", text)
        self.assertEqual(text.count("start:0x02100000 end:0x02100010"), 1)
        with self.assertRaises(ValueError):
            rs.new_delinks(old.replace("a.s", "c.s"), good)

    def test_a_name_inside_the_data_of_a_file_must_be_defined_there(self):
        mine, shared, special = "src/usa/main/bundle.c", "libs/nitro/bundle.s", "src/usa/main/bundle.S"
        with tempfile.TemporaryDirectory() as d:
            for unit, text, count in ((mine, "int data_02200000[2]; /* data_02200004 */\n", 0),
                                      (mine, "int data_02200000, data_02200004;\n", 1),
                                      (mine, "int data_02200000, old;\n", 1),
                                      # The run leaves these two as they are: they keep the old name.
                                      (shared, "old:\n", 0), (special, "old:\n", 0),
                                      (shared, "data_02200004:\n", 1), (special, "    .word data_02200004\n", 0)):
                (Path(d) / unit).parent.mkdir(parents=True, exist_ok=True)
                (Path(d) / unit).write_text(text, encoding="utf-8")
                usa = region("usa", [], extra=[("data_02200004", 0x02200004)],
                             units={unit: ("main", {".data": (0x02200000, 0x02200008)})})
                port = rs.Port("src/main/0.c", "main", 4, "src/usa/main/0.c", {".text": (BASE, BASE + 8)},
                               refers={"data_02200004"})
                self.assertEqual(len(rs.settle(Path(d), [port], usa, {"old": "data_02200004"})), count)

    def test_a_port_may_not_swallow_a_name_that_others_take(self):
        usa = region("usa", [], [(0x02300000, "load", 0x02200004)], [("data_02200004", 0x02200004)], units={})
        port = rs.Port("src/main/0.c", "main", 4, "src/usa/main/0.c", {".bss": (0x02200000, 0x02200008)},
                       defines={"data_02200000"})
        self.assertEqual(rs.settle(Path("."), [port], usa, {}), [])
        self.assertIn("data_02200004", port.problems[0])
        port.problems, port.defines = [], {"data_02200000", "data_02200004"}
        self.assertEqual(rs.settle(Path("."), [port], usa, {}), [port])

    def test_a_piece_of_a_cut_listing_is_not_blamed(self):
        """The listing never had the label, so no port can be dropped to mend it: blaming the piece never ends."""
        with tempfile.TemporaryDirectory() as d:
            (Path(d) / "bss.s").write_text("        .bss\n\n" + "".join(
                f"        .global data_{a:08x}\ndata_{a:08x}:\n        .space 0x4\n"
                for a in (0x02200000, 0x02200004)), encoding="utf-8")
            usa = region("usa", [], [(0x02300000, "load", 0x02200006)], [("data_02200006", 0x02200006)],
                         units={"bss.s": ("main", {".bss": (0x02200000, 0x02200008)})})
            port = rs.Port("src/main/0.c", "main", 4, "src/usa/main/0.c", {".bss": (0x02200000, 0x02200004)},
                           defines={"data_02200000"})
            good = rs.settle(Path(d), [port], usa, {})
            self.assertEqual([p.target for p in good], ["src/usa/main/0.c", "bss.s"])

    def test_a_piece_of_a_cut_listing_has_the_new_names(self):
        with tempfile.TemporaryDirectory() as d:
            (Path(d) / "bss.s").write_text("        .bss\n\n" + "".join(
                f"        .global data_{a:08x}\ndata_{a:08x}:\n        .space 0x4\n"
                for a in (0x02200000, 0x02200004)), encoding="utf-8")
            usa = region("usa", [], [], [("gFirst", 0x02200000), ("gSecond", 0x02200004)],
                         units={"bss.s": ("main", {".bss": (0x02200000, 0x02200008)})})
            port = rs.Port("src/main/0.c", "main", 4, "src/usa/main/0.c", {".bss": (0x02200000, 0x02200004)},
                           defines={"gFirst"})
            _, piece = rs.settle(Path(d), [port], usa, {"data_02200000": "gFirst", "data_02200004": "gSecond"})
            self.assertTrue(piece.text.rstrip().endswith(".global gSecond\ngSecond:\n        .space 0x4"), piece.text)

    def test_new_data_needs_every_label_and_gets_an_entry(self):
        usa = region("usa", [], extra=[("first", BASE), ("second", BASE + 4)])
        for section in (".data", ".rodata", ".bss"):
            port = rs.Port("a.c", "main", 0, "new.c", {section: (BASE, BASE + 8)}, defines={"first"})
            self.assertEqual(rs.settle(Path("."), [port], usa, {}), [])
            self.assertIn("second", " ".join(port.problems))
            port.problems.clear()
            port.defines.add("second")
            good = rs.settle(Path("."), [port], usa, {})
            self.assertEqual(good, [port])
            self.assertIn(f"new.c:\n    complete\n    {section} start:0x02100000 end:0x02100008",
                          rs.new_delinks(self.OLD, good))

    def test_unused_inner_data_labels_but_never_the_base_or_an_alias(self):
        for name, offset, ok in (("data_02100004", 4, True), ("data_02100000", 0, False),
                                 ("part", 4, True), ("part_alias", 4, False), ("second", 4, False)):
            usa = region("usa", [], extra=[(name, BASE + offset)])
            if name in ("part", "part_alias"):
                usa.ambiguous.add(("main", BASE + offset))
            port = rs.Port("a.c", "main", 0, "new.c", {".data": (BASE, BASE + 8)})
            self.assertEqual(rs.settle(Path("."), [port], usa, {}), [port] if ok else [], name)

    def test_an_unused_label_inside_a_relocated_pointer_does_not_need_a_definition(self):
        for offset, kind, reader, ok in ((7, "load", False, True), (4, "load", False, False),
                                         (7, "load", True, False), (7, "arm_call", False, False)):
            refs = [(BASE + 4, kind, BASE + 48)]
            if reader:
                refs.append((BASE + 12, "load", BASE + offset))
            usa = region("usa", [], refs, [("table", BASE), ("part", BASE + offset)])
            port = rs.Port("a.c", "main", 0, "new.c", {".data": (BASE, BASE + 8)}, defines={"table"},
                           data_objects={"table": (BASE, BASE + 8)})
            self.assertEqual(bool(rs.settle(Path("."), [port], usa, {})), ok)


    def test_ambiguous_is_no_excuse_to_lose_a_live_label(self):
        for taken in (False, True):
            usa = region("usa", [], [(BASE + 8, "load", BASE + 4)] if taken else [], [("part", BASE + 4)])
            usa.ambiguous = {("main", BASE + 4)}
            port = rs.Port("a.c", "main", 0, "new.c", {".bss": (BASE, BASE + 8)})
            self.assertEqual(rs.settle(Path("."), [port], usa, {}), [] if taken else [port])

    def test_only_the_port_that_replaces_the_reader_can_drop_its_reference(self):
        for name in ("second", "data_02100004"):
            usa = region("usa", [], [(BASE + 8, "load", BASE + 4)], [(name, BASE + 4), ("first", BASE)])
            for mode in ("member", "name", "gap", "refused", "self", "late"):
                data = rs.Port("a.c", "main", 0, "new.c", {".data": (BASE, BASE + 8)}, defines={"first"})
                reader = rs.Port("b.c", "main", 4, "user.c", {".text": (BASE + 8, BASE + 12)},
                                 refers={name if mode == "name" else "first"})
                if mode == "refused":
                    reader.problems.append("compile error")
                if mode == "self":
                    data.refers.add(name)
                if mode == "late":
                    # A gap needs a label the reader lacks. Losing that reader
                    # brings back the original relocation to the data.
                    usa.address_of["entry"] = ("main", BASE + 8)
                    usa.symbol_at["main", BASE + 8] = "entry"
                    usa.relocs["main"].append((BASE + 20, "load", BASE + 8, 0, "main"))
                good = rs.settle(Path("."), [data] if mode == "gap" else [data, reader], usa, {})
                self.assertEqual(data in good, mode == "member", (mode, name))

    def test_a_staying_reader_and_overlapping_overlay_addresses_still_count(self):
        name = "data_02100004"
        with tempfile.TemporaryDirectory() as d:
            unit = "src/usa/main/old.s"      # the run gives a listing of the region the new names
            (Path(d) / unit).parent.mkdir(parents=True)
            for use in (False, True):
                (Path(d) / unit).write_text(".word old\n" if use else "; old\n", encoding="utf-8")
                usa = region("usa", [], extra=[(name, BASE + 4)], units={unit: ("main", {})})
                port = rs.Port("a.c", "main", 0, "new.c", {".data": (BASE, BASE + 8)})
                self.assertEqual(rs.settle(Path(d), [port], usa, {"old": name}), [] if use else [port])
            # A listing can also branch to a label with a dot, in the middle of code.
            for label in (".L_02100004", "other.label"):
                (Path(d) / unit).write_text(f"    bne {label}\n", encoding="utf-8")
                usa = region("usa", [], extra=[(label, BASE + 4)], units={unit: ("main", {})})
                port = rs.Port("a.c", "main", 8, "new.c", {".text": (BASE, BASE + 8)}, defines={"first"})
                self.assertEqual(rs.settle(Path(d), [port], usa, {}), [], label)
                self.assertEqual(port.problems, [f"nobody would define {label} any more, which {unit} takes"])
        usa = region("usa", [], [(BASE + 8, "load", BASE + 4)], [(name, BASE + 4)])
        usa.relocs["ov001"] = [(BASE + 8, "load", BASE + 20, 0, "main")]
        port = rs.Port("a.c", "main", 0, "new.c", {".data": (BASE, BASE + 8)})
        self.assertEqual(rs.settle(Path("."), [port], usa, {}), [])

    def test_new_data_cannot_take_another_range_or_path(self):
        usa = region("usa", [])
        for path, start in (("new.c", BASE + 8), ("other.c", BASE + 4)):
            a = rs.Port("a.c", "main", 0, "new.c", {".data": (BASE, BASE + 8)})
            b = rs.Port("b.c", "main", 0, path, {".data": (start, start + 8)})
            self.assertEqual(rs.settle(Path("."), [a, b], usa, {}), [])
            self.assertTrue(a.problems and b.problems)
        b.target = "other.c"
        b.ranges = {".data": (BASE + 8, BASE + 16)}
        a.problems.clear()
        b.problems.clear()
        self.assertEqual(rs.settle(Path("."), [a, b], usa, {}), [a, b])

    def test_new_data_cannot_overwrite_a_file_elsewhere(self):
        with tempfile.TemporaryDirectory() as d:
            (Path(d) / "other.c").write_text("int other;", encoding="utf-8")
            for target in ("other.c", "new.c"):
                port = rs.Port("a.c", "main", 0, target, {".data": (BASE, BASE + 8)})
                good = rs.settle(Path(d), [port], region("jpn", []), {})
                self.assertEqual(good, [port] if target == "new.c" else [])
                self.assertEqual(bool(port.problems), target == "other.c")

    def test_split_listing_paths_and_aliases_have_one_owner(self):
        usa = region("usa", [], extra=[("middle", BASE + 4)], units={"bss.s": ("main", {".bss": (BASE, BASE + 12)})})
        usa.address_of["middle_alias"] = ("main", BASE + 4)
        listing = ("        .bss\n.global first\nfirst:\n.space 4\n.global middle\nmiddle:\n"
                   ".global middle_alias\nmiddle_alias:\n.space 4\n.global last\nlast:\n.space 4\n")
        piece = "bss_02100008.s"
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / "bss.s").write_text(listing, encoding="utf-8")
            port = rs.Port("a.c", "main", 0, "new.c", {".bss": (BASE + 4, BASE + 8)}, defines={"middle"})
            self.assertEqual(rs.settle(root, [port], usa, {}), [])
            port.problems.clear()
            port.defines.add("middle_alias")
            good = rs.settle(root, [port], usa, {})
            self.assertEqual([p.target for p in good], ["new.c", "bss.s", piece])
            self.assertNotIn("middle_alias", "".join(p.text for p in good[1:]))
            (root / piece).write_text("unrelated", encoding="utf-8")
            self.assertEqual(rs.settle(root, [port], usa, {}), [])
            self.assertIn(piece, port.problems[0])
            (root / piece).unlink()
            usa.units[piece] = ("main", {".bss": (BASE + 24, BASE + 28)})
            (root / piece).write_text("unrelated", encoding="utf-8")
            port.problems.clear()
            self.assertEqual(rs.settle(root, [port], usa, {}), [])

    def test_a_bss_listing_is_cut_around_the_new_owner(self):
        listing = "; note\n\n        .bss\n\n" + "".join(
            f"        .global data_{a:08x}\ndata_{a:08x}:\n        .space 0x4\n" for a in range(0x02200000, 0x02200010, 4))
        start = 0x02200000
        left = rs.cut_bss(listing, start, start + 0x10, [(start + 4, start + 8)])
        self.assertEqual([(a - start, b - start) for a, b, _ in left], [(0, 4), (8, 16)])
        self.assertNotIn("data_02200004", "".join(t for *_, t in left))
        self.assertIsNone(rs.cut_bss(listing, start, start + 0x10, [(start + 2, start + 8)]))
        second = listing.replace("data_02200004:\n", "data_02200004:\n        .global x_alias\nx_alias:\n")
        [first, _] = rs.cut_bss(second, start, start + 0x10, [(start + 4, start + 8)])
        self.assertTrue(first[2].endswith("x_alias:\n        .space 0x0\n"))
        self.assertIsNone(rs.cut_bss(listing + "        .word 1\n", start, start + 0x10, [(start, start + 4)]))


if __name__ == "__main__":
    unittest.main()
