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
sys.path.insert(0, str(Path(__file__).resolve().parent))

import check_references as cr  # noqa: E402
import patch_lcf_arm9_align  # noqa: E402
from region_sync_objects import start_up_elf  # noqa: E402

ABS32, PC24 = 2, 1


def make_elf(relocs, *, text=b"\0" * 32, local_labels=(), functions=(("func_02000000", 0, 32),),
             rel=False, before=0, named=None, section=".text", executable=None, defined=(), align=4,
             kind=1, loaded=True) -> bytes:
    """A minimal ARM ELF relocatable: .text, .symtab, .strtab, .rel(a).text, .shstrtab.

    `before` puts an earlier, separate `.text` of that many bytes in front, as
    mwcc does for each function; offsets stay relative to the main one.
    `named` is (section, label): one more loaded section, with a local label at its start.
    `section=".data"` makes the main section data, writable and not executable
    unless `executable` says otherwise. `defined` lists global data (name, offset) or
    (name, offset, size); without a size it goes on to the end. `kind` is the type of the main
    section, and `loaded=False` takes its SHF_ALLOC away.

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
    for name, value, *size in defined:
        index[name] = len(syms)
        syms.append(struct.pack("<IIIBBH", s(name), value, *(size or [max(len(text) - value, 0)]), 0x11, 0, 1))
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
    assert len(section) == len(".text")  # the offsets below stay
    shstr = b"\0.text\0.symtab\0.strtab\0.rela.text\0.shstrtab\0".replace(b".text", section.encode())
    flags = (0x6 if (section == ".text" if executable is None else executable) else 0x3) & (-1 if loaded else ~2)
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
    headers.append(struct.pack("<IIIIIIIIII", sh_name[".text"], kind, flags, 0, *offsets[".text"], 0, 0, align, 0))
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

    def test_short_relocations_may_stand_side_by_side(self):
        abs16, abs8 = 5, 8
        for relocs in ([(28, abs16, "a"), (30, abs16, "b")], [(30, abs8, "a"), (31, abs8, "b")]):
            with self.subTest(relocs=relocs):
                self.assertEqual(self._diff(make_elf(relocs), make_elf(relocs)), [])
        for relocs in ([(28, abs16, "a"), (29, abs16, "b")], [(31, abs16, "a")], [(28, ABS32, "a"), (30, abs16, "b")]):
            with self.subTest(relocs=relocs), self.assertRaises(cr.ElfError):
                self._diff(make_elf(relocs), make_elf(relocs))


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
                           ("build/eur/src/main/func_02000000.o", built), ("src/main/func_02000000.c", b"")):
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

    def test_a_missing_source_is_an_input_error_although_its_old_objects_are_there(self):
        root = self._tree(make_elf([]), make_elf([]))
        self.assertEqual(self._main("--version", "eur", "--root", str(root))[0], 0)
        (root / "src/main/func_02000000.c").unlink()
        code, out = self._main("--version", "eur", "--root", str(root))
        self.assertEqual(code, 2, out)
        self.assertIn("INPUT: [eur] src/main/func_02000000.c: no such source", out)

    def test_a_region_without_a_full_list_of_units_is_an_input_error(self):
        root = self._tree(make_elf([]), make_elf([]))
        (root / "build/jpn/delinks").mkdir(parents=True)
        code, out = self._main("--version", "jpn", "--root", str(root))
        self.assertEqual(code, 2, out)
        self.assertIn("INPUT: [jpn] config/jpn registers no unit", out)
        overlay = root / "config/eur/arm9/overlays/ov001"
        overlay.mkdir(parents=True)
        (overlay / "symbols.txt").write_text("", encoding="utf-8")
        code, out = self._main("--version", "eur", "--root", str(root))
        self.assertEqual(code, 2, out)
        self.assertIn("INPUT: [eur] config/eur/arm9/overlays/ov001 has no delinks.txt", out)


class TestStartUpNames(_TreeCase):
    """symbols.txt may call a start-up function after a C++ file only as the compiler does."""

    def test_only_the_name_kind_and_place_that_the_compiler_gives_pass(self):
        right = start_up_elf("new.cpp")
        for original, built, status in (
                (right, right, 0), (right, start_up_elf("wrong.cpp"), 1), (right, start_up_elf("new.cpp", "wrong.cpp"), 1),
                (right, start_up_elf("new.cpp", info=(1, 1)), 1), (right, start_up_elf("new.cpp", at=4), 1),
                (start_up_elf("new.cpp", info=(0x12, 0x11)), right, 1),       # not marked as local
                (start_up_elf("02100018", info=(0x12, 0x11)), right, 0)):     # a placeholder names no file
            root = self._tree(original, built)
            for _ in range(2):          # the second time with a baseline, which cannot hold such a name
                code, out = self._main("--version", "eur", "--root", str(root))
                self.assertEqual(code, status, out)
                self.assertEqual("START-UP: [eur] src/main/func_02000000.c: " in out, bool(status), out)
                self._main("--version", "eur", "--root", str(root), "--write-baseline")

    def test_a_wrong_name_stops_the_baseline_commands(self):
        root = self._tree(start_up_elf("a.cpp"), start_up_elf("b.cpp"))
        baseline = root / "tools/reference_baseline.txt"
        baseline.parent.mkdir()
        baseline.write_text("# format 2\n", encoding="utf-8")
        for mode in ("--write-baseline", "--prune-baseline"):
            code, out = self._main("--version", "eur", "--root", str(root), mode)
            self.assertEqual((code, out.count("START-UP: ")), (1, 2), out)
            self.assertIn("the baseline is unchanged", out)
            self.assertEqual(baseline.read_text(encoding="utf-8"), "# format 2\n")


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
    LINES = f"    {MAIN} = 0x0;\n    {IRQ} = 0x400;\n"
    SCRIPT = "SECTIONS {\n" + LINES + "    .arm9 : {\n    }\n}\n"

    def _run(self, original, built, script=SCRIPT, region="eur"):
        """Check one unit; `script` is the link script of `region`, None for no script."""
        root = self._tree(original, built)
        if script is not None:
            (root / "build" / region).mkdir(exist_ok=True)
            (root / "build" / region / "arm9.lcf").write_text(script, encoding="utf-8")
        return self._main("--version", "eur", "--root", str(root), "--list")

    def _original(self, word=0, at=0x124, relocs=(), functions=WHOLE, **more):
        """The original object: `word` at `at`, every other byte 0xff."""
        text = bytearray(b"\xff" * self.SIZE)
        struct.pack_into("<I", text, at, word)
        return make_elf(relocs, text=bytes(text), functions=functions, **more)

    def _built(self, name=MAIN, at=0x124, kind=ABS32, functions=WHOLE, **more):
        more.setdefault("text", b"\0" * self.SIZE)
        return make_elf([(at, kind, name)], functions=functions, **more)

    def _refused(self, original, built, at=0x124, script=SCRIPT):
        code, out = self._run(original, built, script)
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
        for size in (0x125, 0x127):  # the same part of the word on both sides
            short = (("OS_InitThread", 0, size),)
            self._refused(self._original(functions=short), self._built(functions=short))

    def test_two_listed_functions_at_one_place_are_refused(self):
        # .text+0x124 is OS_InitThread+0x124 on one side and Os_GetInitialArenaHigh+0x11c on the other.
        other = (("Os_GetInitialArenaHigh", 8, 0x130),)
        self._refused(self._original(), self._built(functions=other))
        self._refused(self._original(functions=other), self._built())

    def test_a_second_function_over_the_word_is_refused(self):
        for second in (("Other", 0x120, 8), ("Other", 0x126, 8), ("Other", 0x120, 5)):
            functions = (second, *self.WHOLE)
            with self.subTest(second=second):
                self._refused(self._original(), self._built(functions=functions))
                self._refused(self._original(functions=functions), self._built(functions=functions))
        beside = (("Other", 0x120, 4), ("Next", 0x128, 4), *self.WHOLE)
        code, out = self._run(self._original(functions=beside), self._built(functions=beside))
        self.assertEqual(code, 0, out)

    def test_an_unaligned_word_is_refused(self):
        functions = (("OS_InitThread", 1, self.SIZE - 1),)
        self._refused(self._original(at=0x125, functions=functions),
                      self._built(at=0x125, functions=functions), 0x125)

    def test_a_section_that_is_not_executable_is_refused(self):
        self._refused(self._original(), self._built(executable=False))
        self._refused(self._original(executable=False), self._built())

    def test_the_link_script_must_give_the_names_those_values(self):
        for script in (self.SCRIPT.replace("0x400", "0x800"), self.SCRIPT.replace("= 0x0", "= 0x1"),
                       self.SCRIPT.replace(self.LINES, ""), self.SCRIPT + f"{self.IRQ} = 0x800;\n",
                       self.SCRIPT.replace(f"    {self.IRQ} = 0x400;\n", ""),
                       self.SCRIPT.replace(self.LINES, "    /*\n" + self.LINES + "    */\n"),
                       "/*\n" + self.SCRIPT + "*/\n", self.SCRIPT + "// old\n", "# old\n" + self.SCRIPT):
            with self.subTest(script=script):
                self._refused(self._original(), self._built(), script=script)

    def test_a_place_counts_once_and_only_in_the_main_module(self):
        original, built = self._original(), self._built()
        unit = "src/main/func_02000000.c:\n    complete\n    .text start:0x02000000 end:0x02000020\n"
        for folder, name in (("arm9", "src/main/Other.c"), ("arm9/overlays/ov001", "src/overlay001/Other.c")):
            for alone in (False, True):
                with self.subTest(name=name, alone=alone):
                    root = self._tree(original, built)
                    (root / "build/eur/arm9.lcf").write_text(self.SCRIPT, encoding="utf-8")
                    delinks = root / "config/eur/arm9/delinks.txt"
                    if alone:
                        delinks.write_text("", encoding="utf-8")
                    for path, data in ((f"build/eur/delinks/{name[:-2]}.o", original), (name, b""),
                                       (f"build/eur/{name[:-2]}.o", built)):
                        (root / path).parent.mkdir(parents=True, exist_ok=True)
                        (root / path).write_bytes(data)
                    (root / "config/eur" / folder).mkdir(parents=True, exist_ok=True)
                    with (root / "config/eur" / folder / "delinks.txt").open("a", encoding="utf-8") as f:
                        f.write(unit.replace("src/main/func_02000000.c", name))
                    code, out = self._main("--version", "eur", "--root", str(root), "--list")
                    accepted = 1 if folder == "arm9" or not alone else 0
                    self.assertEqual(out.count("ACCEPTED link constant"), accepted, out)
                    self.assertEqual(code, 0 if folder == "arm9" and alone else 1, out)

    def test_no_link_script_gives_no_verdict_where_one_is_needed(self):
        for script, region in ((None, "eur"), (self.SCRIPT, "usa")):
            with self.subTest(region=region):
                code, out = self._run(self._original(), self._built(), script, region)
                self.assertEqual(code, 2, out)
                self.assertIn("INPUT: [eur] no readable build/eur/arm9.lcf", out)
        self.assertEqual(self._run(self._original(), self._original(), None)[0], 0)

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
        root = self.root = self._tree(make_elf(original), make_elf(built, named=named))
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

    def test_an_entry_nothing_needs_stops_the_baseline_commands(self):
        self._run(INNER, INNER, ENTRY)
        for flag in ("--prune-baseline", "--write-baseline"):
            code, out = self._main("--version", "eur", "--root", str(self.root), flag)
            self.assertEqual(code, 1, out)
            self.assertIn("UNUSED: [eur] data_02100000", out)
            self.assertFalse((self.root / "tools/reference_baseline.txt").exists())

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


# A function, a table whose last word points at a name, three names without padding, and the next object.
NAMES = b"a.bin\0bb.bin\0c.bin\0".ljust(0x30, b"\0")
NAME_SYMBOLS = """\
Load kind:function(arm,size=0x20) addr:0x02000000
table kind:data(any) addr:0x02000020
first kind:data(any) addr:0x02000030
middle kind:data(any) addr:0x02000032
second kind:data(any) addr:0x02000036
third kind:data(any) addr:0x0200003d
padding kind:data(any) addr:0x02000044
next kind:data(any) addr:0x02000060
"""
NAME_ADDRESSES = {line.split()[0]: int(line[-10:], 16) for line in NAME_SYMBOLS.splitlines()}
NAME_DELINKS = """\
    .text start:0x02000000 end:0x02000020 kind:code align:32
    .data start:0x02000020 end:0x02000070 kind:data align:32

src/main/Load.c:
    complete
    .text start:0x02000000 end:0x02000020
src/main/data/table.c:
    complete
    .data start:0x02000020 end:0x02000030
src/main/data/names.c:
    complete
    .data start:0x02000030 end:0x02000060
src/main/data/next.c:
    complete
    .data start:0x02000060 end:0x02000070
"""
NAME_BLOCK = "0x02000030\t0x02000043"
STALE_BASELINE = "# format: 2\neur\tsrc/main/Load.c\textra-reloc\t.text+0x0 original none built ABS32 first+0x0\n"


class TestFileNameBlocks(_TreeCase):
    """`block + offset` from a table is the label of a name in a listed block, and nothing else is."""

    def _run(self, label="second", offset=6, *, blocks=(NAME_BLOCK,), base="first", taker="table", word=None,
             names=NAMES, symbols=NAME_SYMBOLS, delinks=NAME_DELINKS, objects=None, flags=(), loads=None):
        """Check one reference: the original names `label`, the build says `base + offset`.

        `objects` changes how make_elf writes one object: ("original" or "built", unit) -> arguments.
        `loads` is a label that the function Load names too, in the original and in the build."""
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        root = self.root = Path(tmp.name)
        place = 0x1c if taker == "Load" else 0xc
        image = bytearray(0x30) + names + b"next.bin".ljust(0x10, b"\0")
        at = {"Load": 0, "table": 0x20}[taker] + place
        struct.pack_into("<I", image, at, word or NAME_ADDRESSES[label])

        def elf(side, unit, relocs):
            if unit == "Load" and loads:
                relocs = [(0x1c, ABS32, loads)]
            how = {"functions": (("Load", 0, 32),)} if unit == "Load" else {"functions": (), "section": ".data"}
            if unit == "names":
                how["defined"] = (("first", 0),)
            return make_elf(relocs, **{**how, **(objects or {}).get((side, unit), {})})

        def write(path, content):
            (root / path).parent.mkdir(parents=True, exist_ok=True)
            (root / path).write_bytes(content if isinstance(content, bytes) else content.encode())

        for unit, path in (("Load", "Load"), ("table", "data/table"), ("names", "data/names"), ("next", "data/next")):
            here = unit == taker
            write(f"src/main/{path}.c", "")
            write(f"build/eur/delinks/src/main/{path}.o",
                  elf("original", unit, [(place, ABS32, label)] if here else []))
            write(f"build/eur/src/main/{path}.o",
                  elf("built", unit, [(place, ABS32, (base, offset))] if here else []))
        write("config/eur/arm9/symbols.txt", symbols)
        write("config/eur/arm9/delinks.txt", delinks)
        write("extract/eur/arm9/arm9.yaml", "base_address: 33554432\n")
        write("extract/eur/arm9/arm9.bin", bytes(image))
        if blocks:
            write("config/eur/file_name_blocks.txt", "# comment\n" + "\n".join(blocks) + "\n")
        if flags:
            write("tools/reference_baseline.txt", STALE_BASELINE)
        err = io.StringIO()
        with contextlib.redirect_stderr(err):
            code, out = self._main("--version", "eur", "--root", str(root), "--list", *flags)
        return code, out + err.getvalue()

    def _refused(self, *args, **kwargs):
        code, out = self._run(*args, **kwargs)
        self.assertEqual(code, 1, out)
        self.assertIn("NEW: [eur] src/main/", out)
        self.assertNotIn("ACCEPTED", out)

    def _no_verdict(self, why, **kwargs):
        code, out = self._run(**kwargs)
        self.assertEqual(code, 2, out)
        self.assertIn(why, out)

    def test_a_table_reaches_a_name_through_the_block(self):
        for label, offset in (("second", 6), ("third", 0xd)):
            with self.subTest(label=label):
                code, out = self._run(label, offset)
                self.assertEqual(code, 0, out)
                self.assertIn("ACCEPTED file name in 0x02000030-0x02000043:", out)
                self.assertIn("1 listed, 1 references from tables accepted", out)

    def test_a_block_that_is_not_listed_fails(self):
        self._refused(blocks=())

    def test_the_middle_of_a_text_fails(self):
        self._refused("middle", 2)

    def test_the_zeroes_after_the_names_are_no_name(self):
        self._refused("padding", 0x14)
        for end in ("0x02000044", "0x02000050", "0x02000060"):
            with self.subTest(end=end):
                self._no_verdict("b'' at 0x02000043, which is no file name", blocks=(f"0x02000030\t{end}",))

    def test_the_first_address_after_the_names_is_no_name(self):
        self._refused("after", 0x13, word=0x02000043, symbols=NAME_SYMBOLS + "after kind:data(any) addr:0x02000043\n")

    def test_a_neighbouring_text_fails(self):
        for offset in (0, 5, 7, 0xd):
            with self.subTest(offset=offset):
                self._refused("second", offset)

    def test_a_text_past_the_end_fails(self):
        self._refused("next", 0x30)
        # Names left out at the end would be taken for padding.
        self._no_verdict("leaves out data", blocks=("0x02000030\t0x0200003d",))

    def test_another_base_fails_even_at_the_right_address(self):
        self._refused("second", 6, base="table")
        self._refused("second", 0x16, base="table")
        self._refused("second", -7, base="third")

    def test_another_name_for_the_first_text_fails(self):
        """`alias + 0` for `first` only swaps one symbol for another, whatever the built file defines."""
        self._refused("first", 0, base="alias", symbols=NAME_SYMBOLS + "alias kind:data(any) addr:0x02000030\n",
                      objects={("built", "names"): {"defined": (("first", 0), ("alias", 0))}})

    def test_a_symbol_with_two_addresses_fails(self):
        for twice in ("first kind:data(any) addr:0x02000060\n", "second kind:data(any) addr:0x0200003d\n",
                      "second kind:function(arm,size=0x4) addr:0x02000000\n"):
            for symbols in (twice + NAME_SYMBOLS, NAME_SYMBOLS + twice):
                with self.subTest(symbols=symbols):
                    self._refused(symbols=symbols)

    def test_the_built_file_must_define_the_base_at_its_start(self):
        for how in ({"defined": (("first", 6),)}, {"defined": ()}, {"defined": (("other", 0),)},
                    {"defined": (), "local_labels": (("first", 0),)}):
            with self.subTest(how=how):
                self._refused(objects={("built", "names"): how})
        # symbols.txt has to agree: there first + 4 would be the name, in the build it is not.
        self._refused(offset=4, symbols=NAME_SYMBOLS.replace("addr:0x02000030", "addr:0x02000032"))

    def test_the_built_data_must_cover_the_block_at_its_address(self):
        for how in ({"text": NAMES[:0x12]}, {"text": NAMES[:6]}, {"text": b""}, {"align": 32}):  # 0x02000030
            with self.subTest(how=how):
                self._refused(objects={("built", "names"): how})
        for how in ({"text": NAMES[:0x13]}, {"align": 16}, {"align": 0}):
            with self.subTest(how=how):
                code, out = self._run(objects={("built", "names"): how})
                self.assertEqual(code, 0, out)

    def test_the_built_symbol_must_be_the_whole_block(self):
        """An object that ends before the name is another one, however long the section is."""
        for defined in ((("first", 0, 6), ("other", 6, 42)), (("first", 0, 0x12),), (("first", 0, 0),)):
            with self.subTest(defined=defined):
                self._refused(objects={("built", "names"): {"defined": defined}})
        code, out = self._run(objects={("built", "names"): {"defined": (("first", 0, 0x13),)}})
        self.assertEqual(code, 0, out)

    def test_the_built_names_must_be_loaded_bytes(self):
        for how in ({"kind": 8}, {"loaded": False}):  # SHT_NOBITS; no SHF_ALLOC
            with self.subTest(how=how):
                self._refused(objects={("built", "names"): how})

    def test_a_section_with_the_name_of_the_block_fails(self):
        self._refused(base="label", objects={("built", "table"): {"named": ("first", "label")}})

    def test_a_block_that_code_reaches_fails(self):
        """Only tables may point at the names, also where the original and the build agree."""
        for label in ("second", "first", "middle"):
            for flags in ((), ("--prune-baseline",)):
                with self.subTest(label=label, flags=flags):
                    code, out = self._run(loads=label, flags=flags)
                    self.assertEqual(code, 1, out)
                    self.assertIn("NOT ONLY TABLES: [eur] 0x02000030-0x02000043 in file_name_blocks.txt: "
                                  "src/main/Load.c .text+0x1c", out)
        code, out = self._run(loads="next")
        self.assertEqual(code, 0, out)

    def test_an_addend_in_the_original_fails(self):
        self._refused(("second", 7), 6, word=NAME_ADDRESSES["second"])

    def test_a_missing_object_gives_no_verdict(self):
        def lost(*args):
            (self.root / "build/eur/src/main/data/names.o").unlink()
            return main(*args)

        main = self._main
        with mock.patch.object(self, "_main", lost):
            self._no_verdict("missing build/eur/src/main/data/names.o")

    def test_a_reference_from_a_function_fails(self):
        self._refused(taker="Load")
        # A word of .text is code even where no function is recorded, and a function among the data is one too.
        self._refused(taker="Load", symbols=NAME_SYMBOLS.split("\n", 1)[1])
        self._refused(symbols=NAME_SYMBOLS + "InData kind:function(arm,size=0x8) addr:0x02000028\n")
        # A short function inside a long one does not hide the long one.
        self._refused(symbols=NAME_SYMBOLS + "Outer kind:function(arm,size=0x10) addr:0x02000020\n"
                                             "Inner kind:function(arm,size=0x4) addr:0x02000024\n")

    def test_code_in_an_object_of_the_table_or_the_names_fails(self):
        for side in ("original", "built"):
            for unit in ("table", "names"):
                for how in ({"functions": (("Read", 0, 16),)}, {"functions": (("Read", 0, 0),)},
                            {"executable": True}):
                    with self.subTest(side=side, unit=unit, how=how):
                        self._refused(objects={(side, unit): how})

    def test_a_table_in_the_code_of_the_module_fails(self):
        self._refused(delinks=NAME_DELINKS.replace("0x02000020 kind:code", "0x02000030 kind:code")
                      .replace("0x02000020 end:0x02000070", "0x02000030 end:0x02000070"))
        self._refused(delinks=NAME_DELINKS.replace("0x02000020 kind:code", "0x02000030 kind:code"))

    def test_a_word_outside_the_data_of_the_module_or_its_file_fails(self):
        self._refused(delinks=NAME_DELINKS.replace("0x02000020 end:0x02000070", "0x02000030 end:0x02000070"))
        self._refused(delinks=NAME_DELINKS.replace("0x02000020 end:0x02000030", "0x02000020 end:0x0200002c"))

    def test_a_word_that_another_file_claims_too_fails(self):
        for there in ("start:0x0200002c end:0x02000030", "start:0x02000028 end:0x0200002d"):
            for section in (".text", ".data"):
                with self.subTest(there=there, section=section):
                    self._refused(delinks=NAME_DELINKS.replace(
                        ".data start:0x02000060 end:0x02000070", f"{section} {there}"))

    def test_a_line_of_the_map_that_no_reader_knows_gives_no_verdict(self):
        code = "    .text start:0x02000000 end:0x02000020 kind:code"
        for line in ("    .text start:0x02000000 end:0x0200002F kind:code", "    .text start:0x02000000 end:0x0200003F kind:code",
                     "    .text start:0x02000000 end:0x02000030  kind:code", "\t.text start:0x02000000 end:0x02000030 kind:code"):
            with self.subTest(line=line):
                self._no_verdict("delinks.txt:1: not in the exact form", delinks=NAME_DELINKS.replace(code, line))
        for line in (" Outer kind:function(arm,size=0x10) addr:0x02000020", " second kind:data(any) addr:0x0200003d",
                     "second kind:data(any)"):
            with self.subTest(line=line):
                self._no_verdict("symbols.txt:9: not in the exact form", symbols=NAME_SYMBOLS + line + "\n")

    def test_a_section_that_stands_twice_gives_no_verdict(self):
        table = "src/main/data/table.c:\n    complete\n    .data start:0x02000020 end:0x02000030\n"
        moved = NAME_DELINKS.replace(table, "").replace("next.c", "table.c") + table
        for delinks, twice in ((moved, "src/main/data/table.c"), (NAME_DELINKS.replace("next.c", "names.c"), "src/main/data/names.c")):
            with self.subTest(delinks=delinks):
                self._no_verdict(f"{twice} has .data twice", delinks=delinks)
        data = "    .data start:0x02000020 end:0x02000070"
        self._no_verdict("the module has .data twice", delinks=NAME_DELINKS.replace(
            data, f"    .data start:0x02000020 end:0x02000034 kind:data align:32\n{data}"))
        # Twice under one file: the strict reader refuses the second line.
        self._no_verdict("not in the exact form", delinks=NAME_DELINKS + "    .data start:0x0200003d end:0x02000043\n")

    def test_the_original_must_have_the_address_there(self):
        self._refused(word=NAME_ADDRESSES["third"])

    def test_a_block_nothing_needs_fails(self):
        code, out = self._run("next", 0, base="next")
        self.assertEqual(code, 1, out)
        self.assertIn("UNUSED: [eur] 0x02000030-0x02000043 in file_name_blocks.txt", out)

    def test_a_block_nothing_needs_stops_the_baseline_commands(self):
        for flag in ("--prune-baseline", "--write-baseline"):
            with self.subTest(flag=flag):
                code, out = self._run("next", 0, base="next", flags=(flag,))
                self.assertEqual(code, 1, out)
                self.assertIn("UNUSED: [eur] 0x02000030-0x02000043", out)
                self.assertEqual((self.root / "tools/reference_baseline.txt").read_text(encoding="utf-8"),
                                 STALE_BASELINE)
                code, out = self._run(flags=(flag,))
                self.assertEqual(code, 0, out)

    def test_a_text_that_is_no_file_name_gives_no_verdict(self):
        for text in (b"b\x01.bin", b"bb\nbin", b"bb.b\x7fn", b"bb.b\x83n", b"/menu/", b"HELLOO", b"bb bin",
                     b"bb.   ", b".bbbin", b"/a/.bn", b"//b.bn", b"%s.bin", b"bb.bi."):
            with self.subTest(text=text):
                self.assertEqual(len(text), len(b"bb.bin"))
                self._no_verdict("at 0x02000036, which is no file name", names=NAMES.replace(b"bb.bin", text))
        self._no_verdict("which is no file name", names=b"HELLO\0WORLD!\0HELLO\0".ljust(0x30, b"\0"))

    def test_code_in_the_block_gives_no_verdict(self):
        for line in ("Code kind:function(arm,size=0x4) addr:0x02000036", "Code kind:label(arm) addr:0x02000036",
                     "Code kind:function(arm,size=0x8) addr:0x02000040",
                     "Code kind:function(arm,size=0x4) addr:0x02000050",
                     "Code kind:function(arm,size=0x20) addr:0x0200001c\n"
                     "Short kind:function(arm,size=0x4) addr:0x02000024"):
            with self.subTest(line=line):
                self._no_verdict("shares its file with code", symbols=NAME_SYMBOLS + line + "\n")

    def test_the_owner_is_one_c_file_and_the_block_all_its_data(self):
        why = "is not all the .data of exactly one C file"
        names = "0x02000030 end:0x02000060"
        for delinks in (NAME_DELINKS.replace("names.c", "names.cpp"), NAME_DELINKS.replace("names.c", "names.s"),
                        NAME_DELINKS.replace("0x02000060 end:0x02000070", "0x0200003d end:0x02000070"),
                        NAME_DELINKS.replace("0x02000060 end:0x02000070", "0x02000050 end:0x02000070"),
                        NAME_DELINKS.replace("0x02000020 end:0x02000030", "0x02000020 end:0x02000034"),
                        NAME_DELINKS.replace(names, "0x0200002c end:0x02000060"),
                        NAME_DELINKS.replace(names, "0x02000030 end:0x02000040"),
                        NAME_DELINKS.replace(f".data start:{names}", f".rodata start:{names}")):
            with self.subTest(delinks=delinks):
                self._no_verdict(why, delinks=delinks)
        self._no_verdict("leaves the .data section", delinks=NAME_DELINKS.replace("kind:data", "kind:code"))

    def test_a_false_range_gives_no_verdict(self):
        one_file = NAME_DELINKS.replace("end:0x02000060", "end:0x02000070")
        cases = {
            "expected start and end": ("0x02000030",),
            "expected start and end ": ("0x02000030\t0x2000043",),
            "ends at or before its start": ("0x02000030\t0x02000030",),
            "overlaps 0x02000030-0x02000043": (NAME_BLOCK, NAME_BLOCK),
            "leaves the .data section": ("0x02000030\t0x02000080",),
            "leaves the .data section ": ("0x02000010\t0x02000043",),
            "is not all the .data of exactly one C file": ("0x02000030\t0x02000064",),
            "is not all the .data of exactly one C file ": ("0x02000032\t0x02000043",),
            "is not all the .data of exactly one C file  ": ("0x02000036\t0x02000043",),
            "ends in the middle of a text": ("0x02000030\t0x02000041",),
        }
        for why, blocks in cases.items():
            with self.subTest(why=why, blocks=blocks):
                self._no_verdict(why.strip(), blocks=blocks)
        self._no_verdict("leaves the .data section", blocks=("0x02000030\t0x02000080",), delinks=one_file)


if __name__ == "__main__":
    unittest.main()
