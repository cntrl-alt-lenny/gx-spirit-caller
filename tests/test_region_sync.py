"""Tests for tools/region_sync.py: a name goes by the proven map only, what is ambiguous is refused,
and nothing is called proven that differs from the original."""

from __future__ import annotations

import contextlib
import io
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "tools"))

import region_sync as rs  # noqa: E402

BASE = 0x02100000


def region(name: str, functions: list[tuple[str, int, bytes]], relocs=(), extra=(), units=None) -> rs.Region:
    """A one-module region. `functions` lie one after the other from BASE; relocs are (from, kind, to)."""
    out = rs.Region(name)
    at, image = BASE, b""
    rows = []
    for symbol, gap, code in functions:
        image += bytes(gap) + code
        at += gap
        out.symbol_at[("main", at)] = symbol
        rows.append((at, len(code)))
        at += len(code)
    out.symbol_at.update({("main", address): symbol for symbol, address in extra})
    out.address_of = {symbol: key for key, symbol in out.symbol_at.items()}
    out.functions = {"main": rows}
    out.relocs = {"main": sorted((f, kind, to, 0, "main") for f, kind, to in relocs)}
    out.images = {"main": (BASE, image)}
    out.units = units or {}
    return out


def code(seed: int, words: int = 2) -> bytes:
    return struct.pack(f"<{words}I", *(seed + i for i in range(words)))


def mapped(eur: rs.Region, other: rs.Region) -> rs.Names:
    return rs.Names(eur, other, rs.map_addresses(eur, other)[0])


class TestMap(unittest.TestCase):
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


class TestNames(unittest.TestCase):
    def take(self, eur_name: str, usa_name: str, *extra: tuple[str, int], baseline: str = "", usa_code: bytes = code(1)):
        eur = region("eur", [(eur_name, 0, code(1))])
        usa = region("usa", [("func_02100000", 0, code(0x70)), (usa_name, 0, usa_code)], extra=extra)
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
    def setUp(self):
        self.names = mapped(region("eur", [("func_02100000", 0, code(1)), ("func_02100008", 0, code(0x20))]),
                            region("usa", [("func_02100010", 0x10, code(1))]))

    def text(self, source: str, **kw) -> tuple[str, list[str]]:
        return rs.translate(source, self.names, "main", {"game/scene.h"}, **kw)

    def test_comments_are_translated_and_stale_sentences_left_out(self):
        self.assertEqual(self.text("/* Like func_02100000 at 0x02100000. */\nint a;\n")[0],
                         "/* Like func_02100010 at 0x02100010. */\nint a;\n")
        self.assertEqual(self.text("/* Adds one. See func_02100008 for the rest. Then stops. */\nint a;\n")[0],
                         "/* Adds one. Then stops. */\nint a;\n")
        self.assertEqual(self.text("/* Brief 123 wave 2. */\nint a; // campaign note\nint b;\n")[0],
                         "int a; \nint b;\n")
        for note in ("Lever cm-sm64ds-lever-apply.", "Since PR\n * #126.", "Shifts (see #218 intel).",
                     "From build/eur/asm/x.s."):
            self.assertEqual(self.text(f"/* Adds one. {note} */\nint a;\n")[0], "/* Adds one. */\nint a;\n")

    def test_short_addresses_are_translated_or_left_out(self):
        for eur, usa in (("0x2100000", "0x2100010"), ("2100000", "2100010"), ("0x4000000", "0x4000000")):
            self.assertEqual(self.text(f"/* Reads {eur}. */\n")[0], f"/* Reads {usa}. */\n")
        self.names.eur.symbol_at |= {("main", 0x021CF17C): "data_021cf17c", ("main", 0x021CE950): "data_021ce950"}
        self.names = rs.Names(self.names.eur, self.names.other,
                              self.names.map | {("main", 0x021CF17C): ("main", 0x021CF09C)})
        self.assertEqual(self.text("/* Clears cf17c.unk4, f2270 and 0xcf17c, 45288 times. */\n")[0],
                         "/* Clears cf09c.unk4, f2270 and 0xcf17c, 45288 times. */\n")
        self.assertEqual(self.text("/* Adds one. Clears ce950. */\n")[0], "/* Adds one. */\n")

    def test_an_unmapped_name_is_reported_unless_only_declared(self):
        used = "extern int func_02100008(void);\nint f(void) { return func_02100008(); }\n"
        self.assertEqual(self.text(used)[1], ["func_02100008"])
        self.assertEqual(self.text("extern int func_02100008(void);\nint f;\n"), ("int f;\n", []))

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


def small_elf(text: bytes, name: str, target: str | tuple[str, int] | None) -> bytes:
    """An ARM object with one function and, if there is a `target`, one R_ARM_ABS32 to it at +4."""
    other, addend = (target or "", 0) if not isinstance(target, tuple) else target
    names = f"\0{name}\0{other}\0".encode()
    symbols = bytes(16) + struct.pack("<IIIBBH", 1, 0, 8, 0x12, 0, 1)
    symbols += struct.pack("<IIIBBH", len(name) + 2, 0, 0, 0x10, 0, 0)
    relocs = struct.pack("<IIi", 4, 2 << 8 | 2, addend) if target else b""
    titles = b"\0.text\0.symtab\0.strtab\0.rela.text\0"
    # name, type, flags, content, link, info, align, entry size
    rows = [(1, 1, 6, text, 0, 0, 4, 0), (7, 2, 0, symbols, 3, 1, 4, 16), (15, 3, 0, names, 0, 0, 1, 0),
            (23, 4, 0, relocs, 2, 1, 4, 12), (15, 3, 0, titles, 0, 0, 1, 0)]
    body, headers = b"", bytes(40)
    for title, kind, flags, content, link, info, align, entry in rows:
        body += bytes(-len(body) % 4)
        headers += struct.pack("<10I", title, kind, flags, 0, 52 + len(body), len(content), link, info, align, entry)
        body += content
    body += bytes(-len(body) % 4)
    return (b"\x7fELF\1\1\1" + bytes(9) + struct.pack("<HHIIIIIHHHHHH", 1, 40, 1, 0, 0, 52 + len(body), 0, 52, 0, 0,
                                                       40, len(rows) + 1, len(rows)) + body + headers)


class TestProof(unittest.TestCase):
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
        mapping, equal, similar = rs.map_addresses(eur, usa)
        with tempfile.TemporaryDirectory() as d:
            (Path(d) / "src/main").mkdir(parents=True)
            (Path(d) / unit).write_text("void func_02100008(void) {}\n", encoding="utf-8")
            port = rs.plan_unit(Path(d), unit, rs.Names(eur, usa, mapping), equal, similar, {}, {}, set())
        self.assertEqual((port.problems, port.size, port.target), ([], 16, "src/usa/main/func_02100010.c"))
        self.assertEqual(port.ranges, {".text": (BASE + 16, BASE + 32), ".init": (BASE + 8, BASE + 16)})


class TestHeaders(unittest.TestCase):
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
                    "extern int a, func_ov008_02100000[4];\n"):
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


class TestWrite(unittest.TestCase):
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
        with tempfile.TemporaryDirectory() as d:
            data = Path(d) / "bundle.c"
            for text, count in (("int data_02200000[2]; /* data_02200004 */\n", 0),
                                ("int data_02200000, data_02200004;\n", 1),
                                ("int data_02200000, old;\n", 1)):
                data.write_text(text, encoding="utf-8")
                usa = region("usa", [], extra=[("data_02200004", 0x02200004)],
                             units={"bundle.c": ("main", {".data": (0x02200000, 0x02200008)})})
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

    def test_data_alone_needs_an_entry_to_replace(self):
        usa = region("usa", [], units={"src/usa/main/b.s": ("main", {".data": (0x02200000, 0x02200004)})})
        ports = [rs.Port("a.c", "main", 0, "a.c", {".data": (at, at + 4)}) for at in (0x02200000, 0x02200004)]
        self.assertEqual(rs.settle(Path("."), ports, usa, {}), ports[:1])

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
