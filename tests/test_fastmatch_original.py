"""fastmatch's comparison with the original: linked at the real addresses, nothing assumed equal.

A file that reads OK here and is wrong costs far more than one that reads DIFF and is right, so
most of these tests hand it a wrong object and ask that it says so. The objects are built by
`elf()` below, in the shape mwcc writes: a `.text` section per function, relocations with addends.
"""
from __future__ import annotations

import contextlib
import io
import struct
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "tools"))

import fastmatch  # noqa: E402

ABS32, PC24, THM_CALL = 2, 1, 10
FUNC, OBJECT, SECTION = 2, 1, 3
MAIN, OVERLAY = 0x02000000, 0x02100000


def elf(sections: list[tuple], undefined: tuple[str, ...] = ()) -> bytes:
    """sections: (name, bytes or .bss size, symbols, relocs[, alignment]); a symbol is (name, offset,
    kind[, "local"]) and is local too when its name starts with `@`; a reloc is (offset, type, symbol
    or section name, addend)."""
    names, strings, symbols, index = b"\0", b"\0", [struct.pack("<IIIBBH", 0, 0, 0, 0, 0, 0)], {}
    headers, body = [struct.pack("<10I", *[0] * 10)], b""

    def add(name: str, value: int, info: int, section: int) -> None:
        nonlocal strings
        index.setdefault(name, len(symbols))
        symbols.append(struct.pack("<IIIBBH", len(strings) if name[:1] != "." else 0, value, 0, info, 0, section))
        strings += name.encode() + b"\0"

    def header(name: str, kind: int, flags: int, data: bytes, size: int, link: int = 0, info: int = 0,
               align: int = 4) -> None:
        nonlocal names, body
        headers.append(struct.pack("<10I", len(names), kind, flags, 0, 0x34 + len(body), size, link, info, align, 0))
        names += name.encode() + b"\0"
        body += data

    for number, (name, data, defined, _relocs, *align) in enumerate(sections, 1):
        bss = isinstance(data, int)
        header(name, 8 if bss else 1, 2, b"" if bss else data, data if bss else len(data), align=(*align, 4)[0])
        add(name, 0, SECTION, number)
        for symbol, offset, kind, *local in defined:
            add(symbol, offset, kind | (0 if local or symbol.startswith("@") else 0x10), number)
    for symbol in undefined:
        add(symbol, 0, 0x10, 0)
    table = len(sections) + 1
    header(".symtab", 2, 0, b"".join(symbols), 16 * len(symbols), table + 1)
    header(".strtab", 3, 0, strings, len(strings))
    for number, (name, _data, _defined, relocs, *_align) in enumerate(sections, 1):
        rows = b"".join(struct.pack("<IIi", at, index[to] << 8 | kind, addend) for at, kind, to, addend in relocs)
        header(".rela" + name, 4, 0, rows, len(rows), table, number)
    names_at = len(headers)
    header(".shstrtab", 3, 0, b"", len(names) + 10)
    body += names
    return struct.pack("<16sHHIIIIIHHHHHH", b"\x7fELF\x01\x01\x01", 1, 40, 1, 0, 0, 0x34 + len(body), 0,
                       0x34, 0, 0, 40, len(headers), names_at) + body + b"".join(headers)


def words(*values: int) -> bytes:
    return struct.pack(f"<{len(values)}I", *values)


def halves(*values: int) -> bytes:
    return struct.pack(f"<{len(values)}H", *values)


MAIN_SYMBOLS = """\
func_one kind:function(arm,size=0x10) addr:0x02000000
func_two kind:function(arm,size=0x8) addr:0x02000010
func_thumb kind:function(thumb,size=0xc) addr:0x02000018
func_tail kind:function(arm,size=0x4) addr:0x02000024
data_table kind:data(any) addr:0x02000028
data_02000030 kind:data(any) addr:0x02000030
data_bss kind:bss addr:0x02000040
"""
MAIN_RELOCS = """\
from:0x02000004 kind:arm_call to:0x02000010 module:main
from:0x0200000c kind:load to:0x02100004 module:overlay(1)
from:0x02000010 kind:arm_call_thumb to:0x02000018 module:main
from:0x0200001a kind:thumb_call_arm to:0x02000010 module:main
from:0x02000020 kind:load to:0x02000028 module:main
from:0x0200002c kind:load to:0x02000019 module:main
"""
DELINKS = """\
    .text start:0x02000000 end:0x02000028 kind:code align:4

src/main/quiz.c:
    complete
    .text start:0x02000000 end:0x02000018

src/main/scene.cpp:
    complete
    .text start:0x02000010 end:0x02000018

src/main/table.thumb.c:
    complete
    .text start:0x02000018 end:0x02000024
    .data start:0x02000028 end:0x02000030

src/main/later.c:
    .bss start:0x02000040 end:0x02000050
"""
# What the ROM holds: func_one, func_two, func_thumb, func_tail, data_table, data_02000030.
IMAGE = (words(0xE3A00005, 0xEB000001, 0xE12FFF1E, 0x02100004)
         + words(0xFA000000, 0xE12FFF1E)
         + halves(0xB500, 0xF7FF, 0xEFFA, 0xBD00) + words(0x02000028)
         + words(0xE12FFF1E) + words(7, 0x02000019) + words(1, 2))

ONE = (".text", words(0xE3A00005, 0xEB000000, 0xE12FFF1E, 0), [("func_one", 0, FUNC)],
       [(4, PC24, "func_two", -8), (12, ABS32, "data_ov001_far", 0)])
TWO = (".text", words(0xEB000000, 0xE12FFF1E), [("func_two", 0, FUNC)], [(0, PC24, "func_thumb", -8)])
THUMB = (".text", halves(0xB500, 0xF000, 0xF800, 0xBD00) + words(0), [("func_thumb", 0, FUNC)],
         [(2, THM_CALL, "func_two", -4), (8, ABS32, "data_table", 0)])


TABLE = "src/main/table.thumb.c"
TABLE_DATA = (".data", words(7, 0), [("data_table", 0, OBJECT)], [(4, ABS32, "func_thumb", 0)])


def edited(section: tuple, data: bytes | None = None, relocs: list | None = None) -> tuple:
    return (section[0], section[1] if data is None else data, section[2], section[3] if relocs is None else relocs)


class Original(unittest.TestCase):
    """A two-module game with a main module and overlays 1 and 2 at the same address."""

    def setUp(self) -> None:
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.root = Path(directory.name)
        fastmatch._load_config.cache_clear()
        fastmatch._load_image.cache_clear()
        fastmatch._linker_values.cache_clear()
        fastmatch._references.cache_clear()
        arm9 = "config/eur/arm9"
        self.write(f"{arm9}/symbols.txt", MAIN_SYMBOLS)
        self.write(f"{arm9}/relocs.txt", MAIN_RELOCS)
        self.write(f"{arm9}/delinks.txt", DELINKS)
        overlays = "overlays:\n"
        for number in (1, 2):
            self.write(f"{arm9}/overlays/ov00{number}/symbols.txt",
                       f"data_ov00{number}_far kind:data(any) addr:0x02100004\n"
                       f"func_ov00{number}_call kind:function(arm,size=0x4) addr:0x02100000\n")
            overlays += f"  - id: {number}\n    base_address: {OVERLAY}\n"
            (self.root / "extract/eur/arm9_overlays").mkdir(parents=True, exist_ok=True)
            (self.root / f"extract/eur/arm9_overlays/ov00{number}.bin").write_bytes(words(0xE12FFF1E, 0))
        self.write("extract/eur/arm9_overlays/overlays.yaml", overlays)
        self.write("extract/eur/arm9/arm9.yaml", f"base_address: {MAIN}\n")
        (self.root / "extract/eur/arm9/arm9.bin").write_bytes(IMAGE)
        self.write("build.ninja", "")
        for patcher in (mock.patch.object(fastmatch, "ROOT", self.root),
                        mock.patch.object(fastmatch, "ninja_compile_one", return_value=(True, ""))):
            patcher.start()
            self.addCleanup(patcher.stop)

    def write(self, path: str, text: str) -> None:
        (self.root / path).parent.mkdir(parents=True, exist_ok=True)
        (self.root / path).write_text(text, encoding="utf-8")

    def check(self, *sections: tuple, source: str = "src/main/draft.c", func: str | None = None) -> dict:
        """The result of match_one; `self.said` and `self.code` are what the command line gives."""
        self.write(source, "")
        out = (self.root / "build/eur" / source).with_suffix(".o")
        out.parent.mkdir(parents=True, exist_ok=True)
        names = {s[0] for section in sections for s in section[2]} | {s[0] for s in sections}
        undefined = tuple({r[2] for section in sections for r in section[3]} - names)
        out.write_bytes(elf(list(sections), undefined))
        with contextlib.redirect_stdout(io.StringIO()) as said:
            self.code = fastmatch.main(["eur", source, *(["--func", func] if func else [])])
        self.said = said.getvalue()
        return fastmatch.match_one(self.root / source, "eur", func=func)

    def assert_ok(self, *sections: tuple, source: str = "src/main/draft.c", **kwargs) -> dict:
        """Equal, and a plain OK only for a file that delinks.txt lists: the draft is not."""
        result = self.check(*sections, source=source, **kwargs)
        draft = source == "src/main/draft.c"
        self.assertEqual(self.code, 3 if draft else 0, self.said)
        self.assertIn("100.0%  PARTLY CHECKED" if draft else "100.0%  OK", self.said)
        self.assertEqual("NOT FULLY CHECKED" in self.said, draft)
        return result

    def assert_refused(self, *sections: tuple, says: str = "DIFF", code: int = 1, **kwargs) -> dict:
        result = self.check(*sections, **kwargs)
        self.assertEqual(self.code, code, self.said)
        self.assertIn(says, self.said)
        return result


class TestRightFiles(Original):
    def test_arm_calls_and_pool_words(self):
        self.assert_ok(ONE)

    def test_a_call_from_arm_to_thumb_becomes_blx(self):
        self.assert_ok(TWO)

    def test_thumb_with_a_call_and_a_literal_pool(self):
        self.assert_ok(THUMB)

    def test_thumb_pool_word_written_as_a_number_is_ok_with_a_note(self):
        data = THUMB[1][:8] + words(0x02000028)
        self.assert_ok(edited(THUMB, data, THUMB[3][:1]))
        self.assertIn("NOTE +0x8 is a plain number", self.said)

    def test_a_file_of_several_functions_whose_name_is_no_address(self):
        result = self.assert_ok(ONE, TWO, source="src/main/quiz.c")
        self.assertEqual([f["name"] for f in result["functions"]], ["func_one", "func_two"])
        self.assertNotIn("NOTE", self.said)

    def test_a_cpp_file(self):
        self.assert_ok(TWO, source="src/main/scene.cpp")

    def test_owned_data_with_a_pointer_to_thumb_code(self):
        data = (".data", words(7, 0), [("data_table", 0, OBJECT)], [(4, ABS32, "func_thumb", 0)])
        self.assertEqual(self.assert_ok(THUMB, data, source=TABLE)["data"][0]["match_percent"], 100.0)

    def test_a_value_the_linker_supplies_goes_by_its_name(self):
        self.write("config/eur/arm9/relocs.txt",
                   MAIN_RELOCS + "from:0x02000020 kind:link_time_const(CTOR_START)\n")
        self.assert_ok(edited(THUMB, relocs=[THUMB[3][0], (8, ABS32, "CTOR_START", 0)]))
        self.assert_refused(edited(THUMB, relocs=[THUMB[3][0], (8, ABS32, "CTOR_END", 0)]), says="UNRESOLVED")

    def test_without_a_delinks_entry_it_is_no_plain_ok(self):
        self.assert_ok(ONE)
        self.assertIn("NOT FULLY CHECKED: delinks.txt has no entry", self.said)
        self.assertIn("NEXT STEP: add the file to config/eur/arm9/delinks.txt, run `python tools/configure.py eur`", self.said)

    def test_a_draft_goes_by_the_entry_of_the_file_it_replaces(self):
        self.assert_ok(ONE, TWO, source="src/main/quiz.legacy.c")
        self.assertIn("NOTE delinks.txt still lists src/main/quiz.c", self.said)
        self.assert_refused(ONE, source="src/main/quiz.legacy.c", says="LAYOUT .text has")
        self.assertNotIn("OK", self.said)

    def test_a_file_with_nothing_but_bss(self):
        self.assert_ok((".bss", 16, [("data_bss", 0, OBJECT)], []), source="src/main/later.c")


class TestALineWithAnOffset(Original):
    """`to:S add:N` in relocs.txt means the address S + N, and S is the name."""

    def line(self, add: str) -> None:
        for number in (1, 2):
            path = f"config/eur/arm9/overlays/ov00{number}/symbols.txt"
            old = (self.root / path).read_text(encoding="utf-8")
            self.write(path, old + f"data_ov00{number}_end kind:data(any) addr:0x02100008\n")
        self.write("config/eur/arm9/relocs.txt",
                   MAIN_RELOCS.replace("to:0x02100004 module", f"to:0x02100008 add:{add} module"))

    def refers(self, name: str, addend: int) -> tuple:
        return edited(ONE, relocs=[ONE[3][0], (12, ABS32, name, addend)])

    def test_the_same_name_and_offset(self):
        self.line("-0x4")
        self.assert_ok(self.refers("data_ov001_end", -4))
        self.assertNotIn("NOTE", self.said)

    def test_the_same_address_by_another_name_is_ok_with_a_note(self):
        self.line("-0x4")
        self.assert_ok(self.refers("data_ov001_far", 0))
        self.assertIn("+0xc data_ov001_far is data_ov001_end-0x4 in the original", self.said)

    def test_another_offset(self):
        self.line("-0x4")
        for addend in (0, 4, -8):
            self.assert_refused(self.refers("data_ov001_end", addend))

    def test_the_wrong_overlay(self):
        self.line("-0x4")
        self.assert_refused(self.refers("data_ov002_end", -4))
        self.assertIn("is in ov002, the original refers to ov001", self.said)

    def test_a_number_in_place_of_the_reference(self):
        self.line("-0x4")
        data = words(0xE3A00005, 0xEB000000, 0xE12FFF1E, 0x02100004)
        self.check(edited(ONE, data, relocs=[ONE[3][0]]))
        self.assertIn("+0xc is a plain number, the original has a reference", self.said)

    def test_a_line_that_does_not_fit_the_original_bytes(self):
        self.line("-0x8")
        self.assert_refused(self.refers("data_ov001_end", -4))
        self.assertIn("relocs.txt says 0x02100000", self.said)

    def test_an_offset_in_an_unknown_form_is_not_skipped(self):
        self.line("+4")
        self.assertNotIn(self.check(ONE)["status"], ("ok",))
        self.assertIn("add:+4", self.said)


class TestWrongFilesAreRefused(Original):
    def test_wrong_constant(self):
        self.assert_refused(edited(ONE, words(0xE3A00006, 0xEB000000, 0xE12FFF1E, 0)))

    def test_wrong_callee(self):
        self.assert_refused(edited(ONE, relocs=[(4, PC24, "func_tail", -8), ONE[3][1]]))

    def test_wrong_callee_in_thumb(self):
        self.assert_refused(edited(THUMB, relocs=[(2, THM_CALL, "func_one", -4), THUMB[3][1]]))

    def test_wrong_data_and_wrong_offset_in_thumb(self):
        for name, addend in (("data_02000030", 0), ("data_table", 4)):
            self.assert_refused(edited(THUMB, relocs=[THUMB[3][0], (8, ABS32, name, addend)]))

    def test_a_thumb_call_too_far_away(self):
        self.write("config/eur/arm9/symbols.txt", MAIN_SYMBOLS + "func_away kind:function(arm,size=0x4) addr:0x02400020\n")
        self.assert_refused(edited(THUMB, relocs=[(2, THM_CALL, "func_away", -4), THUMB[3][1]]), says="cannot reach")

    def test_an_arm_call_too_far_away(self):
        self.write("config/eur/arm9/symbols.txt", MAIN_SYMBOLS + "func_away kind:function(arm,size=0x4) addr:0x05000000\n")
        self.assert_refused(edited(ONE, relocs=[(ONE[3][0][0], PC24, "func_away", -8), ONE[3][1]]), says="cannot reach")

    def test_thumb_constant_next_to_the_pool(self):
        self.assert_refused(edited(THUMB, halves(0xB501, 0xF000, 0xF800, 0xBD00) + words(0)))

    def test_the_right_address_in_the_wrong_overlay(self):
        self.assert_refused(edited(ONE, relocs=[ONE[3][0], (12, ABS32, "data_ov002_far", 0)]))
        self.assertIn("is in ov002, the original refers to ov001", self.said)

    def test_where_relocs_txt_leaves_the_overlay_open(self):
        """`overlays(1,2)` means the first, as in dsd, but both answers say that it is a guess;
        for `none` only the address is proved."""
        far = edited(ONE, relocs=[ONE[3][0], (12, ABS32, "data_ov002_far", 0)])
        self.write("config/eur/arm9/relocs.txt", MAIN_RELOCS.replace("overlay(1)", "overlays(1,2)"))
        self.assert_ok(ONE)
        self.assertIn("a guess, relocs.txt leaves open which of ov001, ov002 is meant", self.said)
        self.assertIn("NEXT STEP: show from the code which overlay is meant", self.said)
        self.check(ONE, TWO, source="src/main/quiz.c")
        self.assertEqual(self.code, 3, self.said)       # listed in delinks.txt, and still no plain OK
        self.assertNotIn("%  OK", self.said)
        self.assert_refused(far, says="UNRESOLVED +0xc data_ov002_far: relocs.txt does not say which of")
        fastmatch._load_config.cache_clear()
        self.write("config/eur/arm9/relocs.txt", MAIN_RELOCS.replace("module:overlay(1)", "module:none"))
        self.assert_ok(far)
        self.assertIn("relocs.txt does not say in which overlay it is", self.said)

    def test_a_name_that_symbols_txt_does_not_have(self):
        """Its own digits say the right address, but nothing links to such a name."""
        result = self.assert_refused(edited(ONE, relocs=[ONE[3][0], (12, ABS32, "data_02100004", 0)]), says="UNRESOLVED")
        self.assertLess(result["functions"][0]["match_percent"], 100.0)
        self.assertIn("data_02100004: symbols.txt has no such name", self.said)

    def test_a_string_of_its_own_without_a_place(self):
        text = (".rodata", words(7), [("@12", 0, OBJECT)], [])
        self.assert_refused(edited(THUMB, relocs=[THUMB[3][0], (8, ABS32, ".rodata", 0)]), text, says="UNRESOLVED")
        self.assertIn("its place in the original is not known", self.said)

    def test_missing_and_extra_zero_words_at_the_end(self):
        self.write("config/eur/arm9/symbols.txt", "func_zero kind:function(arm,size=0x8) addr:0x02000000\n")
        (self.root / "extract/eur/arm9/arm9.bin").write_bytes(words(0xE12FFF1E, 0, 0, 0))
        zero = (".text", words(0xE12FFF1E, 0), [("func_zero", 0, FUNC)], [])
        self.assert_ok(zero)
        self.assert_refused(edited(zero, words(0xE12FFF1E)))
        self.assert_refused(edited(zero, words(0xE12FFF1E, 0, 0)))
        # An unknown name leaves the zero in place, which must not count as the original's zero.
        self.assert_refused(edited(zero, relocs=[(4, ABS32, "nobody", 0)]), says="UNRESOLVED")

    def test_one_bad_word_in_a_huge_function_does_not_round_up(self):
        count = 30000
        self.write("config/eur/arm9/symbols.txt", f"func_big kind:function(arm,size=0x{count * 4:x}) addr:0x02000000\n")
        (self.root / "extract/eur/arm9/arm9.bin").write_bytes(words(*[1] * count))
        self.assert_refused((".text", words(*[1] * (count - 1), 2), [("func_big", 0, FUNC)], []))
        self.assertNotIn("100.0%", self.said)

    def test_wrong_owned_data(self):
        good = (".data", words(7, 0), [("data_table", 0, OBJECT)], [(4, ABS32, "func_thumb", 0)])
        self.assert_refused(THUMB, edited(good, words(8, 0)), source=TABLE)
        self.assert_refused(THUMB, edited(good, relocs=[(4, ABS32, "func_two", 0)]), source=TABLE)

    def test_a_function_that_symbols_txt_does_not_have_is_not_checked(self):
        self.assert_refused(edited((".text", ONE[1], [("func_nowhere", 0, FUNC)], ONE[3])), says="NOT CHECKED", code=2)
        self.assert_refused(ONE, func="func_two", says="NOT CHECKED", code=2)


class TestLayoutOfARegisteredFile(Original):
    def test_functions_in_the_wrong_order(self):
        self.assert_refused(TWO, ONE, source="src/main/quiz.c", says="LAYOUT .text: func_two would land at 0x02000000")

    def test_a_function_is_missing(self):
        self.assert_refused(ONE, source="src/main/quiz.c", says="LAYOUT .text has 0x10 bytes, delinks.txt gives it 0x18")

    def test_another_name_than_symbols_txt_has_at_that_place(self):
        """The bytes are right, but no other file could link to such a function or object."""
        renamed = (".text", TWO[1], [("func_new", 0, FUNC)], TWO[3])
        self.assert_refused(ONE, renamed, source="src/main/quiz.c", says="symbols.txt calls this function func_two")
        data = (".data", words(7, 0), [("data_new", 0, OBJECT)], [(4, ABS32, "func_thumb", 0)])
        self.assert_refused(THUMB, data, source=TABLE, says="symbols.txt calls data_new data_table")

    def test_data_that_the_entry_does_not_list(self):
        data = (".data", words(7), [("data_table", 0, OBJECT)], [])
        self.assert_refused(ONE, TWO, data, source="src/main/quiz.c", says="LAYOUT .data (0x4 bytes) is not in")

    def test_bss_names_in_another_order_than_the_original(self):
        self.write("config/eur/arm9/symbols.txt", MAIN_SYMBOLS + "data_bss2 kind:bss addr:0x02000048\n")
        good, bad = ([("data_bss", a, OBJECT), ("data_bss2", b, OBJECT)] for a, b in ((0, 8), (8, 0)))
        self.assert_ok((".bss", 16, good, []), source="src/main/later.c")
        self.assert_refused((".bss", 16, bad, []), source="src/main/later.c", says="do not lie as in the original")


class TestSizes(Original):
    """The allowance for a short section: only what the linker's own alignment fills."""

    def lay(self, name: str, needs: int | None, listed: str = ".data", start: int = 0x02000030) -> None:
        """Put a file after table.thumb.c (or later.c) whose section needs that alignment."""
        self.write("config/eur/arm9/delinks.txt", f"    {listed} start:0x02000000 end:0x02001000 kind:data align:4\n"
                   + DELINKS + f"\n{name}:\n    {listed} start:0x{start:08x} end:0x{start + 8:08x}\n")
        built = (self.root / "build/eur" / name).with_suffix(".o")
        built.parent.mkdir(parents=True, exist_ok=True)
        if needs:
            built.write_bytes(elf([(listed, words(1, 2), [("data_02000030", 0, OBJECT)], [], needs)]))
        patcher = mock.patch.object(fastmatch, "_run_ninja_once")
        patcher.start()
        self.addCleanup(patcher.stop)

    def short_data(self) -> tuple:
        """data_table without its last two zeros; the original has zeros there."""
        (self.root / "extract/eur/arm9/arm9.bin").write_bytes(IMAGE[:0x2C] + words(9) + IMAGE[0x30:])
        return (".data", words(7) + halves(9), [("data_table", 0, OBJECT)], [])

    def assert_padded(self, *sections: tuple, source: str) -> None:
        """It links right, but nobody can tell padding from an object that is too small."""
        self.check(*sections, source=source)
        self.assertEqual(self.code, 3, self.said)
        self.assertIn("shorter than its delinks.txt range", self.said)
        self.assertIn("NEXT STEP: check the size of the last object", self.said)

    def test_the_file_before_ends_early(self):
        """Only the alignment brings this file to its place, so the object must have it."""
        self.write("config/eur/arm9/delinks.txt", DELINKS + "\nsrc/main/before.c:\n    .bss start:0x02000030 end:0x02000040\n")
        built = self.root / "build/eur/src/main/before.o"
        built.parent.mkdir(parents=True, exist_ok=True)
        bss = (".bss", 16, [("data_bss", 0, OBJECT)], [])
        for size, align, right in ((16, 4, True), (4, 4, False), (4, 16, True), (12, 4, False)):
            built.write_bytes(elf([(".bss", size, [("data_02000030", 0, OBJECT)], [])]))
            if right:
                self.assert_ok((*bss, align), source="src/main/later.c")
            else:
                self.assert_refused((*bss, align), source="src/main/later.c", says="does not bring this one to 0x02000040")

    def test_two_missing_zeros_in_main(self):
        self.lay("src/main/next.c", 2)
        self.assert_refused(THUMB, self.short_data(), source=TABLE, says="LAYOUT .data has 0x6 bytes")
        self.lay("src/main/next.c", 4)
        self.assert_padded(THUMB, self.short_data(), source=TABLE)

    def test_the_file_behind_is_not_there(self):
        self.lay("src/main/next.c", None)
        self.assert_refused(THUMB, self.short_data(), source=TABLE, says="LAYOUT .data has 0x6 bytes")

    def test_bss_too_short(self):
        short = (".bss", 12, [("data_bss", 0, OBJECT)], [])
        self.assert_refused(short, source="src/main/later.c", says="LAYOUT .bss has 0xc bytes")
        for needs, right in ((4, False), (8, True), (16, True)):
            self.lay("src/main/next.c", needs, ".bss", 0x02000050)
            if right:
                self.assert_padded(short, source="src/main/later.c")
            else:
                self.assert_refused(short, source="src/main/later.c", says="LAYOUT .bss has 0xc bytes")

    def test_the_missing_end_is_not_zero_in_the_original(self):
        self.lay("src/main/next.c", 4)
        short = self.short_data()
        (self.root / "extract/eur/arm9/arm9.bin").write_bytes(IMAGE[:0x2C] + halves(9, 5) + IMAGE[0x30:])
        fastmatch._load_image.cache_clear()
        self.assert_refused(THUMB, short, source=TABLE, says="the last 2 bytes of the original are missing")

    def test_a_section_that_needs_more_alignment_than_its_place_has(self):
        self.assert_refused((*THUMB, 16), TABLE_DATA, source=TABLE, says="at 0x02000018 is not aligned to 16")

    def test_bytes_before_the_first_function(self):
        self.write("config/eur/arm9/symbols.txt", MAIN_SYMBOLS.replace("size=0x8) addr:0x02000010",
                                                                       "size=0x4) addr:0x02000014"))
        inner = (".text", TWO[1], [("func_two", 4, FUNC)], TWO[3])
        self.assert_refused(inner, source="src/main/scene.cpp", says="0x4 bytes before the first function")


class TestWhatOthersLinkTo(Original):
    def test_static_on_what_other_files_use(self):
        static = (".text", TWO[1], [("func_two", 0, FUNC, "local")], TWO[3])
        self.assert_refused(static, source="src/main/scene.cpp", says="func_two is static, but main refers to it")

    def test_static_on_what_only_the_file_itself_uses(self):
        """func_one calls func_two from the same file; the Thumb call from outside is taken away."""
        self.write("config/eur/arm9/relocs.txt", MAIN_RELOCS.replace(
            "from:0x0200001a kind:thumb_call_arm to:0x02000010 module:main\n", ""))
        self.assert_ok(ONE, (".text", TWO[1], [("func_two", 0, FUNC, "local")], TWO[3]), source="src/main/quiz.c")

    def test_a_name_that_another_file_uses_is_gone(self):
        """data_table and what lies 4 bytes behind it, written as one object."""
        self.write("config/eur/arm9/symbols.txt", MAIN_SYMBOLS + "data_0200002c kind:data(any) addr:0x0200002c\n"
                   "data_table_alias kind:data(any) addr:0x02000028\n")
        self.write("config/eur/arm9/relocs.txt", MAIN_RELOCS + "from:0x02000014 kind:load to:0x0200002c module:main\n"
                   "from:0x02000008 kind:load to:0x02000028 module:main\n")
        self.assert_ok(THUMB, TABLE_DATA, source=TABLE)         # nobody that is built uses the name
        user = self.root / "build/eur/src/main/quiz.o"
        user.parent.mkdir(parents=True, exist_ok=True)
        for used, right in (("data_table", True), ("data_table_alias", True), ("data_0200002c", False)):
            user.write_bytes(elf([(".text", words(0), [("func_one", 0, FUNC)], [(0, ABS32, used, 0)])], (used,)))
            if right:
                self.assert_ok(THUMB, TABLE_DATA, source=TABLE)
            else:
                self.assert_refused(THUMB, TABLE_DATA, source=TABLE,
                                    says="data_0200002c (0x0200002c) is not defined any more, but src/main/quiz.c uses it")
        both = (*TABLE_DATA[:2], [*TABLE_DATA[2], ("data_0200002c", 4, OBJECT)], TABLE_DATA[3])
        self.assert_ok(THUMB, both, source=TABLE)

    def test_an_unused_constant_with_the_name_of_another_file(self):
        for name, right in (("data_02000030", False), ("kOwn", True)):
            spare = (".rodata", words(0), [(name, 0, OBJECT)], [])
            if right:
                self.assert_ok(ONE, TWO, spare, source="src/main/quiz.c")
            else:
                self.assert_refused(ONE, TWO, spare, source="src/main/quiz.c", says="LAYOUT .rodata (0x")

    def test_data_under_the_name_of_another_module(self):
        other = (".data", TABLE_DATA[1], [("data_ov001_far", 0, OBJECT)], TABLE_DATA[3])
        self.assert_refused(THUMB, other, source=TABLE, says="defines data_ov001_far at 0x02000028, "
                                                             "symbols.txt has it in ov001")

    def test_a_draft_with_an_extern_that_was_forgotten(self):
        for bss in ((".bss", 16, [("data_bss", 0, OBJECT)], []), (".bss", 4, [("fresh", 0, OBJECT)], [])):
            self.assert_refused(ONE, bss, says="LAYOUT .bss (0x")
            self.assertIn("is an `extern` missing?", self.said)
        self.assert_refused(ONE, TABLE_DATA, says=f"which gives it to {TABLE}")


class TestPartOfTheFile(Original):
    def test_one_function_is_no_plain_ok(self):
        """The rest of the file is wrong here, and nothing looked at it."""
        self.check(ONE, source="src/main/quiz.c", func="func_one")
        self.assertEqual(self.code, 3)
        self.assertNotIn("OK", self.said)
        self.assertIn("NOT FULLY CHECKED: only func_one", self.said)
        self.assertIn("NEXT STEP: run it again without --func", self.said)

    def test_the_older_comparisons_are_no_plain_ok(self):
        self.check(ONE, source="src/main/quiz.c")
        dump = ("00000000 g     F .text\t00000004 func_one\n00000000 <func_one>:\n   0:\te3a00005 \tmov\tr0, #5\n")
        obj = str(self.root / "build/eur/src/main/quiz.o")
        for flags in (["--unresolved", "--gap", obj], ["--gap", obj]):
            with mock.patch.object(fastmatch, "_run_objdump", return_value=dump), \
                 mock.patch.object(fastmatch, "_resolve_obj_bytes", return_value=b""), \
                 contextlib.redirect_stdout(io.StringIO()) as said:
                code = fastmatch.main(["eur", "src/main/quiz.c", *flags])
            self.assertEqual(code, 3, said.getvalue())
            self.assertNotIn("OK", said.getvalue())

    def test_the_worst_file_decides_the_exit_code(self):
        self.check(ONE, TWO, source="src/main/quiz.c")
        self.check(ONE)
        with contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(fastmatch.main(["eur", "src/main/quiz.c", "src/main/draft.c"]), 3)
            self.assertEqual(fastmatch.main(["eur", "src/main/draft.c", "src/main/nowhere.c"]), 2)

    def test_code_without_a_function_name(self):
        """What the assembler makes of a .s file."""
        self.assert_refused((".text", ONE[1], [("func_one", 0, 0)], ONE[3]), says="names no function", code=2)

    def test_a_compile_error_is_not_ok(self):
        with mock.patch.object(fastmatch, "ninja_compile_one", return_value=(False, "line 3: no")):
            self.assert_refused(ONE, says="COMPILE ERROR", code=2)


class TestNoSilentFallback(Original):
    def test_gap_object_with_thumb_calls_gives_no_verdict(self):
        """It used to go on without relocations and could print 100% for a wrong callee."""
        self.check(THUMB)
        obj = self.root / "build/eur/src/main/draft.o"
        table = "00000000 g     F .text\t0000000c func_thumb\n"
        with mock.patch.object(fastmatch, "_run_objdump", return_value=table), \
             contextlib.redirect_stdout(io.StringIO()) as said:
            code = fastmatch.main(["eur", "src/main/draft.c", "--gap", str(obj)])
        self.assertEqual(code, 2)
        self.assertIn("cannot be resolved", said.getvalue())

    def test_no_original_gives_no_verdict(self):
        (self.root / "extract/eur/arm9/arm9.bin").unlink()
        fastmatch._load_image.cache_clear()
        self.assert_refused(ONE, says="NOT CHECKED", code=2)


if __name__ == "__main__":
    unittest.main()
