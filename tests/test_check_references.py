"""Tests for tools/check_references.py on synthetic ELF objects: identical
bytes with a different reference must fail, and the baseline ratchets."""

from __future__ import annotations

import contextlib
import io
import struct
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

_TOOLS = Path(__file__).resolve().parent.parent / "tools"
sys.path.insert(0, str(_TOOLS))

import check_references as cr  # noqa: E402
import patch_lcf_arm9_align  # noqa: E402

ABS32, PC24 = 2, 1


def make_elf(relocs, *, text=b"\0" * 32, local_labels=(), functions=(("func_02000000", 0, 32),),
             rel=False, before=0, named=None) -> bytes:
    """A minimal ARM ELF relocatable: .text, .symtab, .strtab, .rel(a).text, .shstrtab.

    `before` puts an earlier, separate `.text` of that many bytes in front, as
    mwcc does for each function; offsets stay relative to the main one.
    `named` is (section, label): one more loaded section, with a local label at its start.

    `relocs` is a list of (offset, type, symbol) where symbol is an external
    name, ("local", value) for a label defined in .text, or (name, addend).
    """
    strtab = bytearray(b"\0")

    def s(name: str) -> int:
        idx = len(strtab)
        strtab.extend(name.encode() + b"\0")
        return idx

    syms = [struct.pack("<IIIBBH", 0, 0, 0, 0, 0, 0),
            struct.pack("<IIIBBH", 0, 0, 0, 3, 0, 1)]  # section symbol for .text
    index: dict[object, int] = {}
    main = 2 if before else 1  # section index of the main .text
    if named:
        index[named[1]] = len(syms)
        syms.append(struct.pack("<IIIBBH", s(named[1]), 0, 0, 1, 0, main + 5))
    for label, value in local_labels:
        index[label] = len(syms)
        syms.append(struct.pack("<IIIBBH", s(label), value, 0, 1, 0, 1))
    for name, value, size in functions:
        index[name] = len(syms)
        syms.append(struct.pack("<IIIBBH", s(name), value, size, 0x12, 0, 1))
    for _off, _type, sym in relocs:
        name = sym if isinstance(sym, str) else sym[0]
        if name != "local" and name not in index:
            index[name] = len(syms)
            syms.append(struct.pack("<IIIBBH", s(name), 0, 0, 0x10, 0, 0))
    rel_entries = bytearray()
    for off, rtype, sym in relocs:
        if isinstance(sym, tuple):
            sym_index, addend = 1 if sym[0] == "local" else index[sym[0]], sym[1]
        else:
            sym_index, addend = index[sym], 0
        if rel:
            rel_entries += struct.pack("<II", off, (sym_index << 8) | rtype)
        else:
            rel_entries += struct.pack("<IIi", off, (sym_index << 8) | rtype, addend)
    shstr = b"\0.text\0.symtab\0.strtab\0.rela.text\0.shstrtab\0"
    sh_name = {".text": 1, ".symtab": 7, ".strtab": 15, ".rela.text": 23, ".shstrtab": 34}
    named_at = len(shstr)
    if named:
        shstr += named[0].encode() + b"\0"
    syms = [s[:14] + struct.pack("<H", main) if s[14:] == b"\1\0" else s for s in syms]
    body = bytearray(b"\0" * 52)
    offsets = {}
    for name, data in ((".text", text), (".symtab", b"".join(syms)), (".strtab", bytes(strtab)),
                       (".rela.text", bytes(rel_entries)), (".shstrtab", shstr)):
        while len(body) % 4:
            body.append(0)
        offsets[name] = (len(body), len(data))
        body += data
    while len(body) % 4:
        body.append(0)
    shoff = len(body)
    headers = [struct.pack("<IIIIIIIIII", *([0] * 10))]
    if before:
        headers.append(struct.pack("<IIIIIIIIII", sh_name[".text"], 1, 0x6, 0, 52, before, 0, 0, 4, 0))
    headers.append(struct.pack("<IIIIIIIIII", sh_name[".text"], 1, 0x6, 0, *offsets[".text"], 0, 0, 4, 0))
    headers.append(struct.pack("<IIIIIIIIII", sh_name[".symtab"], 2, 0, 0, *offsets[".symtab"], main + 2, 2, 4, 16))
    headers.append(struct.pack("<IIIIIIIIII", sh_name[".strtab"], 3, 0, 0, *offsets[".strtab"], 0, 0, 1, 0))
    headers.append(struct.pack("<IIIIIIIIII", sh_name[".rela.text"], 9 if rel else 4, 0, 0,
                               *offsets[".rela.text"], main + 1, main, 4, 8 if rel else 12))
    headers.append(struct.pack("<IIIIIIIIII", sh_name[".shstrtab"], 3, 0, 0, *offsets[".shstrtab"], 0, 0, 1, 0))
    if named:
        headers.append(struct.pack("<IIIIIIIIII", named_at, 1, 0x2, 0, 52, 4, 0, 0, 4, 0))
    body += b"".join(headers)
    ident = b"\x7fELF\x01\x01\x01" + b"\0" * 9
    header = ident + struct.pack("<HHIIIIIHHHHHH", 1, 40, 1, 0, 0, shoff, 0, 52, 0, 0, 40, len(headers), main + 4)
    body[:52] = header
    return bytes(body)


class TestCompare(unittest.TestCase):
    def _diff(self, original: bytes, built: bytes):
        with tempfile.TemporaryDirectory() as d:
            a, b = Path(d) / "a.o", Path(d) / "b.o"
            a.write_bytes(original)
            b.write_bytes(built)
            return cr.compare_objects("eur", "src/x.c", cr.read_object(a), cr.read_object(b))

    def test_same_references_match(self):
        elf = make_elf([(0x1c, ABS32, "data_02100000"), (0x4, PC24, "func_02000800")])
        self.assertEqual(self._diff(elf, elf), [])

    def test_raw_number_for_a_symbol_is_missing_reloc(self):
        [d] = self._diff(make_elf([(0x1c, ABS32, "data_027e0000")]), make_elf([]))
        self.assertEqual((d.kind, d.offset, d.function), ("missing-reloc", 0x1c, "func_02000000"))
        self.assertEqual(d.original.target, "data_027e0000")

    def test_alias_at_the_same_address_is_wrong_target(self):
        [d] = self._diff(make_elf([(0x4, PC24, "func_02000800")]),
                         make_elf([(0x4, PC24, "Alias_02000800")]))
        self.assertEqual(d.kind, "wrong-target")
        self.assertIn("Alias_02000800", d.describe())

    def test_extra_reloc_is_reported(self):
        [d] = self._diff(make_elf([]), make_elf([(0x8, ABS32, "data_02100000")]))
        self.assertEqual(d.kind, "extra-reloc")

    def test_local_label_equals_section_offset(self):
        original = make_elf([(0x1c, ABS32, ".L_0200001c")], local_labels=((".L_0200001c", 0x10),))
        built = make_elf([(0x1c, ABS32, ("local", 0x10))])
        self.assertEqual(self._diff(original, built), [])

    def test_one_text_section_per_function_matches_a_single_one(self):
        funcs = (("func_02000000", 0, 8), ("func_02000008", 8, 24))
        original = make_elf([(0x1c, ABS32, "data_02100000"), (0xc, PC24, ("local", 0x10))],
                            functions=funcs)
        built = make_elf([(0x14, ABS32, "data_02100000"), (0x4, PC24, ("local", 0x8))],
                         text=b"\0" * 24, functions=(("func_02000008", 0, 24),), before=8)
        self.assertEqual(self._diff(original, built), [])

    def test_wrong_reference_in_a_later_text_section_is_found(self):
        original = make_elf([(0x1c, ABS32, "data_02100000")],
                            functions=(("func_02000000", 0, 8), ("func_02000008", 8, 24)))
        built = make_elf([(0x14, ABS32, "data_02100004")], text=b"\0" * 24,
                         functions=(("func_02000008", 0, 24),), before=8)
        [d] = self._diff(original, built)
        self.assertEqual((d.kind, d.offset, d.function), ("wrong-target", 0x1c, "func_02000008"))

    def test_rel_implicit_addend_is_read(self):
        text = bytearray(32)
        struct.pack_into("<i", text, 0x1c, 4)
        a = make_elf([(0x1c, ABS32, "data_02100000")], rel=True, text=bytes(text))
        b = make_elf([(0x1c, ABS32, "data_02100000")])
        [d] = self._diff(a, b)
        self.assertEqual((d.kind, d.original.addend, d.built.addend), ("wrong-target", 4, 0))


class _TreeCase(unittest.TestCase):
    def _tree(self, original: bytes, built: bytes) -> Path:
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        root = Path(tmp.name)
        (root / "config/eur/arm9").mkdir(parents=True)
        (root / "config/eur/arm9/delinks.txt").write_text(
            ".text start:0x02000000 end:0x02100000 kind:code align:32\n\n"
            "src/main/func_02000000.c:\n    complete\n"
            "    .text start:0x02000000 end:0x02000020\n", encoding="utf-8")
        for path, data in (("build/eur/delinks/src/main/func_02000000.o", original),
                           ("build/eur/src/main/func_02000000.o", built)):
            (root / path).parent.mkdir(parents=True, exist_ok=True)
            (root / path).write_bytes(data)
        return root

    def _main(self, *args):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            code = cr.main(list(args))
        return code, out.getvalue()


class TestMain(_TreeCase):
    def test_wrong_reference_fails_then_baseline_tolerates_and_ratchets(self):
        good = make_elf([(0x1c, ABS32, "data_02100000")])
        root = self._tree(good, make_elf([(0x1c, ABS32, "data_02100004")]))
        code, out = self._main("--version", "eur", "--root", str(root))
        self.assertEqual(code, 1)
        self.assertIn("NEW: [eur] src/main/func_02000000.c: wrong-target", out)
        self.assertIn("original ABS32 data_02100000+0x0, built ABS32 data_02100004+0x0", out)

        self.assertEqual(self._main("--version", "eur", "--root", str(root), "--write-baseline")[0], 0)
        self.assertEqual(self._main("--version", "eur", "--root", str(root))[0], 0)

        (root / "build/eur/src/main/func_02000000.o").write_bytes(good)
        code, out = self._main("--version", "eur", "--root", str(root))
        self.assertEqual(code, 1)
        self.assertIn("STALE: [eur] src/main/func_02000000.c: wrong-target", out)

    def test_swapping_one_difference_for_another_in_the_same_unit_fails(self):
        good = make_elf([(0x1c, ABS32, "data_02100000"), (0x4, PC24, "func_02000800")])
        first = make_elf([(0x1c, ABS32, "data_02100004"), (0x4, PC24, "func_02000800")])
        second = make_elf([(0x1c, ABS32, "data_02100000"), (0x4, PC24, "func_02000804")])
        root = self._tree(good, first)
        self.assertEqual(self._main("--version", "eur", "--root", str(root), "--write-baseline")[0], 0)
        self.assertEqual(self._main("--version", "eur", "--root", str(root))[0], 0)
        # Fix the ABS32 one, break the PC24 one: same unit, same kind, same count.
        (root / "build/eur/src/main/func_02000000.o").write_bytes(second)
        code, out = self._main("--version", "eur", "--root", str(root))
        self.assertEqual(code, 1)
        self.assertIn("NEW: [eur] src/main/func_02000000.c: wrong-target at .text+0x4", out)
        self.assertIn("STALE: [eur]", out)

    def test_prune_removes_stale_entries_and_never_adds(self):
        good = make_elf([(0x1c, ABS32, "data_02100000")])
        root = self._tree(good, make_elf([(0x1c, ABS32, "data_02100004")]))
        self._main("--version", "eur", "--root", str(root), "--write-baseline")
        baseline = root / "tools/reference_baseline.txt"
        (root / "build/eur/src/main/func_02000000.o").write_bytes(good)  # fixed
        code, _ = self._main("--version", "eur", "--root", str(root), "--prune-baseline")
        self.assertEqual(code, 0)
        self.assertEqual([ln for ln in baseline.read_text(encoding="utf-8").splitlines()
                          if not ln.startswith("#")], [])
        # A new difference is not recorded by prune, and still fails.
        (root / "build/eur/src/main/func_02000000.o").write_bytes(
            make_elf([(0x1c, ABS32, "data_02100008")]))
        before = baseline.read_text(encoding="utf-8")
        self.assertEqual(self._main("--version", "eur", "--root", str(root), "--prune-baseline")[0], 1)
        self.assertEqual(baseline.read_text(encoding="utf-8"), before)

    def test_format_one_baseline_is_refused(self):
        root = self._tree(make_elf([]), make_elf([]))
        (root / "tools").mkdir()
        (root / "tools/reference_baseline.txt").write_text(
            "eur\tsrc/main/func_02000000.c\twrong-target\t1\n", encoding="utf-8")
        with contextlib.redirect_stderr(io.StringIO()):
            code, _ = self._main("--version", "eur", "--root", str(root))
        self.assertEqual(code, 2)

    def test_unbuilt_region_is_an_input_error(self):
        root = self._tree(make_elf([]), make_elf([]))
        code, out = self._main("--version", "usa", "--root", str(root))
        self.assertEqual(code, 2)
        self.assertIn("build the region first", out)

    def test_missing_built_object_is_an_input_error(self):
        root = self._tree(make_elf([]), make_elf([]))
        (root / "build/eur/src/main/func_02000000.o").unlink()
        code, out = self._main("--version", "eur", "--root", str(root))
        self.assertEqual(code, 2)
        self.assertIn("missing build/eur/src/main/func_02000000.o", out)


class TestLinkConstants(_TreeCase):
    """The owner's exception: five pool words, each with its name and value, nothing else."""

    MAIN, IRQ = "GAME_MAIN_STACK_SIZE", "GAME_IRQ_STACK_SIZE"
    SITES = {
        ("OS_InitThread", 0x124, MAIN): 0,
        ("OS_InitThread", 0x138, IRQ): 0x400,
        ("Os_GetInitialArenaHigh", 0x11c, MAIN): 0,
        ("Os_GetInitialArenaHigh", 0x120, IRQ): 0x400,
        ("OS_SetIrqStackChecker", 0x30, IRQ): 0x400,
    }
    SIZE = 0x15c
    WHOLE = (("OS_InitThread", 0, SIZE),)

    def _run(self, original, built):
        return self._main("--version", "eur", "--root", str(self._tree(original, built)), "--list")

    def _original(self, word=0, at=0x124, relocs=(), functions=WHOLE):
        """The original object: `word` at `at`, every other byte 0xff."""
        text = bytearray(b"\xff" * self.SIZE)
        struct.pack_into("<I", text, at, word)
        return make_elf(relocs, text=bytes(text), functions=functions)

    def _built(self, name=MAIN, at=0x124, kind=ABS32, functions=WHOLE, **more):
        more.setdefault("text", b"\0" * self.SIZE)
        return make_elf([(at, kind, name)], functions=functions, **more)

    def _refused(self, original, built, at=0x124):
        code, out = self._run(original, built)
        self.assertEqual(code, 1, out)
        self.assertRegex(out, rf"NEW: \[eur\] src/main/func_02000000\.c: extra-reloc at \.\w+\+{at:#x}\b")
        self.assertNotIn("ACCEPTED", out)

    def test_the_five_places_are_accepted(self):
        self.assertEqual(cr.LINK_CONSTANT_SITES, set(self.SITES))
        for (function, at, name), value in self.SITES.items():
            with self.subTest(function=function, name=name):
                functions = ((function, 0, self.SIZE),)
                code, out = self._run(self._original(value, at, functions=functions),
                                      self._built(name, at, functions=functions))
                self.assertEqual(code, 0, out)
                self.assertIn(f"ACCEPTED link constant {value:#x}:", out)
                self.assertIn("link constants: 1 references accepted", out)

    def test_a_wrong_value_is_refused(self):
        for (function, at, name), value in self.SITES.items():
            for word in (0x400 - value, value + 1):
                with self.subTest(function=function, name=name, word=word):
                    functions = ((function, 0, self.SIZE),)
                    self._refused(self._original(word, at, functions=functions),
                                  self._built(name, at, functions=functions), at)

    def test_another_name_at_a_listed_place_is_refused(self):
        for name, word in ((self.IRQ, 0x400), ("GAME_OTHER_STACK_SIZE", 0), ("data_02100000", 0)):
            with self.subTest(name=name):
                self._refused(self._original(word), self._built(name))

    def test_another_place_is_refused(self):
        for at in (0, 0x11c, 0x120, 0x125, 0x128):
            with self.subTest(at=at):
                self._refused(self._original(at=at), self._built(at=at), at)
        # The main stack's size in the function that has only the other one.
        functions = (("OS_SetIrqStackChecker", 0, self.SIZE),)
        self._refused(self._original(at=0x30, functions=functions),
                      self._built(at=0x30, functions=functions), 0x30)

    def test_the_whole_word_must_lie_in_the_function_on_both_sides(self):
        for functions in ((("func_02000000", 0, self.SIZE),),
                          (("OS_InitThread", 4, self.SIZE - 4),),
                          (("OS_InitThread", 0, 0x100), ("Other", 0x100, 0x5c)),
                          (("OS_InitThread", 0, 0x126), ("Other", 0x126, 0x36)),
                          (("OS_InitThread", 0, 0x100),)):
            with self.subTest(functions=functions):
                self._refused(self._original(functions=functions), self._built())
                self._refused(self._original(), self._built(functions=functions))

    def test_an_offset_or_a_call_is_refused(self):
        for addend in (4, -4, 1):
            with self.subTest(addend=addend):
                self._refused(self._original(), self._built((self.MAIN, addend)))
        text = bytearray(self.SIZE)
        struct.pack_into("<I", text, 0x124, 4)
        self._refused(self._original(), self._built(rel=True, text=bytes(text)))
        self._refused(self._original(), self._built(kind=PC24))

    def test_a_section_with_the_name_is_refused(self):
        self._refused(self._original(), self._built("label", named=(self.MAIN, "label")))

    def test_a_data_section_is_refused(self):
        self._refused(self._original().replace(b".text", b".data"),
                      self._built().replace(b".text", b".data"))

    def test_a_second_relocation_on_the_same_bytes_gives_no_verdict(self):
        for first, at in (("data_02100000", 0x124), ((self.MAIN, 4), 0x124), ("data_02100000", 0x122),
                          ("data_02100000", 0x126)):
            original = [(at, ABS32, first)] if at != 0x124 else []
            pair = [(at, ABS32, first), (0x124, ABS32, self.MAIN)]
            for relocs in (pair, pair[::-1]):
                with self.subTest(relocs=relocs):
                    code, out = self._run(self._original(relocs=original),
                                          make_elf(relocs, text=b"\0" * self.SIZE, functions=self.WHOLE))
                    self.assertEqual(code, 2, out)
                    self.assertIn("relocations in .text overlap or leave the section", out)

    def test_a_relocation_past_the_section_gives_no_verdict(self):
        for size in (0x124, 0x126):
            with self.subTest(size=size):
                code, out = self._run(self._original(), self._built(text=b"\0" * size))
                self.assertEqual(code, 2, out)
                self.assertIn("relocations in .text overlap or leave the section", out)

    def test_a_name_in_place_of_a_symbol_is_refused(self):
        code, out = self._run(self._original(relocs=[(0x124, ABS32, "data_02100000")]), self._built())
        self.assertEqual(code, 1, out)
        self.assertIn("wrong-target at .text+0x124", out)

    def test_the_link_script_step_defines_the_same_names_and_values(self):
        self.assertEqual(patch_lcf_arm9_align.LINK_CONSTANTS, {self.MAIN: 0, self.IRQ: 0x400})
        self.assertIs(cr.LINK_CONSTANTS, patch_lcf_arm9_align.LINK_CONSTANTS)


# A 0x20-byte object with inner labels at +8 and +0x10, the next object, and a function.
SYMBOLS = """\
data_01fffff0 kind:bss addr:0x01fffff0
func_02000000 kind:function(arm,size=0x20) addr:0x02000000
func_02000020 kind:function(arm,size=0x20) addr:0x02000020
data_02100000 kind:bss addr:0x02100000
data_02100008 kind:bss addr:0x02100008
data_02100010 kind:bss addr:0x02100010
data_02100020 kind:bss addr:0x02100020
data_02100028 kind:bss addr:0x02100028
data_02100030 kind:bss addr:0x02100030
"""
RELOCS = """\
from:0x0200001c kind:load to:0x02100008 module:main
from:0x0200003c kind:load to:0x02100030 module:main
"""
ENTRY = "main\tdata_02100000\t0x02100000\t0x02100020\tfunc_02000000 clears 0x20 bytes from the base"
INNER = [(0x1c, ABS32, "data_02100008")]


class TestProvenObjects(_TreeCase):
    """`base + offset` equals an inner label inside a listed object, and nowhere else."""

    def _run(self, original, built, *entries, named=None):
        root = self._tree(make_elf(original), make_elf(built, named=named))
        (root / "config/eur/arm9/symbols.txt").write_text(SYMBOLS, encoding="utf-8")
        (root / "config/eur/arm9/relocs.txt").write_text(RELOCS, encoding="utf-8")
        if entries:
            (root / "config/eur/proven_objects.txt").write_text(
                "# comment\n" + "\n".join(entries) + "\n", encoding="utf-8")
        err = io.StringIO()
        with contextlib.redirect_stderr(err):
            code, out = self._main("--version", "eur", "--root", str(root), "--list")
        return code, out + err.getvalue()

    def _refused(self, built, *entries, original=INNER):
        code, out = self._run(original, built, *entries)
        self.assertEqual(code, 1, out)
        self.assertIn("NEW: [eur] src/main/func_02000000.c: wrong-target at .text+0x1c", out)
        self.assertNotIn("ACCEPTED", out)

    def test_base_plus_offset_is_the_inner_label(self):
        code, out = self._run(INNER, [(0x1c, ABS32, ("data_02100000", 8))], ENTRY)
        self.assertEqual(code, 0, out)
        self.assertIn("ACCEPTED inside data_02100000:", out)
        self.assertIn("1 listed, 1 references accepted", out)

    def test_a_section_with_the_name_of_the_object_fails(self):
        code, out = self._run(INNER, [(0x1c, ABS32, ("label", 8))], ENTRY, named=("data_02100000", "label"))
        self.assertEqual(code, 1, out)
        self.assertIn("wrong-target", out)
        self.assertNotIn("ACCEPTED", out)

    def test_the_function_loads_the_address_with_the_offset(self):
        """The evidence names func_02000000: `to:X add:N` counts as X + N, inside the object or not."""
        for line, code in (("to:0x02100028 add:-0x20", 0), ("to:0x02100008 add:0x20", 2)):
            with mock.patch.dict(globals(), RELOCS=RELOCS.replace("to:0x02100008", line)):
                got, out = self._run(INNER, [(0x1c, ABS32, ("data_02100000", 8))], ENTRY)
            self.assertEqual(got, code, out)

    def test_unlisted_object_fails(self):
        self._refused([(0x1c, ABS32, ("data_02100000", 8))])

    def test_wrong_offset_inside_the_object_fails(self):
        for offset in (0, 4, 9, 0x10, 0x1c):
            with self.subTest(offset=offset):
                self._refused([(0x1c, ABS32, ("data_02100000", offset))], ENTRY)

    def test_target_at_or_past_the_end_fails(self):
        for label, offset in (("data_02100020", 0x20), ("data_02100028", 0x28)):
            with self.subTest(label=label):
                self._refused([(0x1c, ABS32, ("data_02100000", offset))], ENTRY,
                              original=[(0x1c, ABS32, label)])

    def test_wrong_object_fails_even_at_the_right_address(self):
        for base, offset in (("data_02100020", -0x18), ("data_02100010", -8), ("Other_02100000", 8)):
            with self.subTest(base=base):
                self._refused([(0x1c, ABS32, (base, offset))], ENTRY)

    def test_the_rule_has_one_direction_and_no_original_addend(self):
        self._refused([(0x1c, ABS32, ("data_02100008", -8))], ENTRY,
                      original=[(0x1c, ABS32, "data_02100000")])
        for offset in (8, 0xc):
            self._refused([(0x1c, ABS32, ("data_02100000", offset))], ENTRY,
                          original=[(0x1c, ABS32, ("data_02100008", 4))])

    def test_a_call_and_a_raw_number_are_not_covered(self):
        code, out = self._run([(0x1c, PC24, "data_02100008")], [(0x1c, PC24, ("data_02100000", 8))], ENTRY)
        self.assertEqual(code, 1, out)
        self.assertIn("wrong-target", out)
        code, out = self._run(INNER, [], ENTRY)
        self.assertEqual(code, 1, out)
        self.assertIn("missing-reloc", out)

    def test_an_entry_nothing_needs_fails(self):
        code, out = self._run(INNER, INNER, ENTRY)
        self.assertEqual(code, 1, out)
        self.assertIn("UNUSED: [eur] data_02100000", out)

    def test_another_regions_list_does_not_apply(self):
        root = self._tree(make_elf(INNER), make_elf([(0x1c, ABS32, ("data_02100000", 8))]))
        (root / "config/usa").mkdir()
        (root / "config/usa/proven_objects.txt").write_text(ENTRY + "\n", encoding="utf-8")
        code, out = self._main("--version", "eur", "--root", str(root))
        self.assertEqual(code, 1, out)

    def test_only_section_padding_may_follow_an_end_without_a_symbol(self):
        def run(end, section_end):
            size = int(end, 16) - 0x02100030
            entry = f"main\tdata_02100030\t0x02100030\t{end}\tfunc_02000020 clears 0x{size:x} bytes"
            root = self._tree(make_elf([(0x1c, ABS32, "data_02100034")]),
                              make_elf([(0x1c, ABS32, ("data_02100030", 4))]))
            config = root / "config/eur"
            (config / "arm9/symbols.txt").write_text(
                SYMBOLS + "data_02100034 kind:bss addr:0x02100034\n", encoding="utf-8")
            (config / "arm9/relocs.txt").write_text(RELOCS, encoding="utf-8")
            delinks = config / "arm9/delinks.txt"
            delinks.write_text(f"    .bss start:0x02100000 end:{section_end} kind:bss align:32\n"
                               + delinks.read_text(encoding="utf-8"), encoding="utf-8")
            (config / "proven_objects.txt").write_text(entry + "\n", encoding="utf-8")
            err = io.StringIO()
            with contextlib.redirect_stderr(err):
                code, out = self._main("--version", "eur", "--root", str(root), "--list")
            return code, out + err.getvalue()

        code, out = run("0x02100044", "0x02100060")
        self.assertEqual(code, 0, out)
        # A symbol in the gap, or a section that goes on after the padding.
        for end, section_end in (("0x02100032", "0x02100040"), ("0x02100044", "0x02100080")):
            with self.subTest(end=end, section_end=section_end):
                code, out = run(end, section_end)
                self.assertEqual(code, 2, out)
                self.assertIn("where no symbol or section edge lies", out)

    def _run_with_sections(self, entry, delinks):
        """The check's exit code and output for one entry, with more lines in delinks.txt."""
        root = self._tree(make_elf(INNER), make_elf([(0x1c, ABS32, ("data_02100000", 8))]))
        config = root / "config/eur"
        (config / "arm9/symbols.txt").write_text(SYMBOLS, encoding="utf-8")
        (config / "arm9/relocs.txt").write_text(RELOCS, encoding="utf-8")
        path = config / "arm9/delinks.txt"
        path.write_text(path.read_text(encoding="utf-8") + "\n" + delinks, encoding="utf-8")
        (config / "proven_objects.txt").write_text(entry + "\n", encoding="utf-8")
        err = io.StringIO()
        with contextlib.redirect_stderr(err):
            code, out = self._main("--version", "eur", "--root", str(root))
        return code, out + err.getvalue()

    def test_a_range_that_swallows_the_next_object_gives_no_verdict(self):
        no_size = "main\tdata_02100000\t0x02100000\t0x02100020\tfunc_02000000 indexes whole records"
        base = "src/main/base.c:\n    .bss start:0x02100000 end:0x02100020\n"
        own_base = "    .bss start:0x02100000 end:0x02100020\n"
        short_base = "src/main/base.c:\n    .bss start:0x02100000 end:0x02100010\n"
        nested = base + "src/main/next.c:\n    .bss start:0x02100010 end:0x02100020\n"
        assembly = "src/main/bss.s:\n    .bss start:0x02100000 end:0x02100010\n"
        cases = {
            "its evidence says 0x20 bytes": (ENTRY.replace("0x02100020", "0x02100028"), ""),
            "its evidence says 0x20 bytes ": (ENTRY.replace("0x02100020", "0x02100010"), ""),
            "goes past 0x02100010, the end of src/main/base.c": (ENTRY, short_base),
            "goes past 0x02100010, the end of src/main/base.c ": (no_size, short_base),
            "swallows data that src/main/next.c defines at 0x02100010": (no_size, nested),
            "unconfirmed length": (no_size, ""),
            "unconfirmed length ": (no_size, assembly),
        }
        for why, (entry, delinks) in cases.items():
            with self.subTest(why=why):
                code, out = self._run_with_sections(entry, delinks)
                self.assertEqual(code, 2, out)
                self.assertIn(why.strip(), out)
        # The same object, confirmed by a size or by the C file that defines it (here the only unit).
        for entry, delinks in ((ENTRY, ""), (ENTRY, own_base), (no_size, own_base)):
            with self.subTest(entry=entry, delinks=delinks):
                code, out = self._run_with_sections(entry, delinks)
                self.assertEqual(code, 0, out)

    def test_a_range_may_not_leave_the_section_of_its_base(self):
        header = "    .data start:0x02100000 end:0x02100010 kind:data align:32\n"
        root = self._tree(make_elf(INNER), make_elf([(0x1c, ABS32, ("data_02100000", 8))]))
        config = root / "config/eur"
        (config / "arm9/symbols.txt").write_text(SYMBOLS, encoding="utf-8")
        (config / "arm9/relocs.txt").write_text(RELOCS, encoding="utf-8")
        path = config / "arm9/delinks.txt"
        path.write_text(header + path.read_text(encoding="utf-8"), encoding="utf-8")
        (config / "proven_objects.txt").write_text(ENTRY + "\n", encoding="utf-8")
        err = io.StringIO()
        with contextlib.redirect_stderr(err):
            code, _out = self._main("--version", "eur", "--root", str(root))
        self.assertEqual(code, 2)
        self.assertIn("the end of its section", err.getvalue())

    def test_invalid_entries_give_no_verdict(self):
        good = ENTRY.split("\t")

        def entry(**change):
            names = ("module", "base", "start", "end", "evidence")
            return "\t".join(change.get(n, v) for n, v in zip(names, good, strict=True))

        second = "main\tdata_02100010\t0x02100010\t0x02100028\tfunc_02000000"
        cases = {
            "expected 5 tab-separated": ["\t".join(good[:4])],
            "has no evidence": [entry(evidence=" ")],
            "names no function that loads": [entry(evidence="it is obviously one object")],
            "names no function that loads ": [entry(evidence="func_02000020 loads another object")],
            "names func_02000010, which is not a function": [
                entry(evidence="func_02000000 clears 0x20 bytes; func_02000010 reaches the end")],
            "is not a data symbol of main at": [entry(base="data_02100004", start="0x02100004")],
            "is not a data symbol of main at ": [entry(start="0x02100004")],
            "is not a data symbol of main": [entry(base="func_02000000", start="0x02000000")],
            "ends at or before": [entry(end="0x02100000")],
            "where no symbol or section edge lies": [entry(end="0x02100022")],
            "contains the function": [entry(base="data_01fffff0", start="0x01fffff0")],
            "overlaps data_02100000": [ENTRY, second],
            "overlaps data_02100000 ": [ENTRY, ENTRY],
            "unknown module": [entry(module="overlay(2)")],
            "lower-case digits": [entry(end="0x2100020")],
        }
        for why, entries in cases.items():
            with self.subTest(why=why):
                code, out = self._run(INNER, [(0x1c, ABS32, ("data_02100000", 8))], *entries)
                self.assertEqual(code, 2, out)
                self.assertIn(why.strip(), out)


if __name__ == "__main__":
    unittest.main()
