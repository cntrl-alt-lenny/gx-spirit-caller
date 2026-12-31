"""Tests for tools/check_fake_matches.py. The round 005 report records the
refused spellings that passed round 004's lint. Later cases also check
which declarations and functions the lint should accept."""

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

import check_fake_matches as cfm  # noqa: E402


# The trees here have none of the files the owner's exceptions name, and an entry that
# nothing needs is a failure.
_NO_EXCEPTIONS = mock.patch.multiple(cfm, ALLOWED_VOLATILE_LOCALS=frozenset(), ALLOWED_INLINE_ASM=frozenset())


def setUpModule():
    _NO_EXCEPTIONS.start()


def tearDownModule():
    _NO_EXCEPTIONS.stop()


def rules_of(source: str, aliases=None) -> set[str]:
    return {f.rule for f in cfm.scan_source("x.c", source, aliases)}


class TestRawDirectiveSpellings(unittest.TestCase):
    """mwcc accepts only `dcd`, but behind a label, a macro alias, a
    function-like macro or token pasting; each compiled to a raw word."""

    def test_after_a_label(self):
        self.assertIn("raw-data-directive", rules_of(
            "asm void f(void) {\nlbl: dcd 0xe12fff1e\n}\n"))
        self.assertIn("raw-data-directive", rules_of(
            "asm void f(void) {\nnop\na: b: dcd 0xe12fff1e\n}\n"))

    def test_through_a_define_alias(self):
        self.assertIn("raw-data-directive", rules_of(
            "#define W dcd\nasm void f(void) {\n    W 0xe12fff1e\n}\n"))

    def test_through_an_alias_of_an_alias(self):
        self.assertIn("raw-data-directive", rules_of(
            "#define W dcd\n#define V W\nasm void f(void) {\n    V 0xe12fff1e\n}\n"))

    def test_through_a_macro_that_carries_the_operand(self):
        self.assertIn("raw-data-directive", rules_of(
            "#define RET dcd 0xe12fff1e\nasm void f(void) {\n    RET\n}\n"))
        self.assertIn("raw-data-directive", rules_of(
            "#define I(x) dcd x\nasm void f(void) {\n    I(0xe12fff1e)\n}\n"))

    def test_alias_defined_in_a_header(self):
        aliases = cfm.collect_aliases(["#define W dcd\n"])
        self.assertIn("raw-data-directive", rules_of(
            "asm void f(void) {\n    W 0xe12fff1e\n}\n", aliases))

    def test_split_over_two_lines_with_a_continuation(self):
        self.assertIn("raw-data-directive", rules_of(
            "asm void f(void) {\n    dc\\\nd 0xe12fff1e\n}\n"))

    def test_after_a_semicolon_or_brace(self):
        self.assertIn("raw-data-directive", rules_of("asm void f(void) { nop; dcd 0x1 }\n"))

    def test_an_alias_name_used_as_plain_c_member_is_clean(self):
        aliases = cfm.collect_aliases(["#define W dcd\n"])
        self.assertEqual(rules_of("int g(struct S *s) { return s->W + s.W; }\n", aliases), set())

    def test_designated_initialiser_named_like_a_directive_is_clean(self):
        self.assertEqual(rules_of("struct P { int word; } q = { .word = 1 };\n"), set())


class TestSectionOverrides(unittest.TestCase):
    HEADER = '#pragma define_section fileTable ".data" RW\n'

    def test_a_prefixed_macro_is_still_seen(self):
        self.assertIn("section-override", rules_of(
            '#define MY__attribute__(x) __attribute__(x)\nMY__attribute__((section(".mine"))) int x;'))

    def test_declspec_alias(self):
        header = self.HEADER + "#define D __declspec\n"
        self.assertEqual(rules_of(header + "D(align(4)) int x;"), set())
        self.assertIn("section-override", rules_of(header + "D(fileTable) int x;"))

    def test_attribute_macro(self):
        self.assertIn("section-override", rules_of(
            '#define SEC section(".data")\n__attribute__((SEC)) int x;'))
        self.assertEqual(rules_of(self.HEADER + "__attribute__((fileTable)) int x;"), set())

    def test_named_section(self):
        for decl in ("__declspec(fileTable) __declspec(align(16)) int x = 1;",
                     "__declspec(align(16), fileTable) void f(void) {}",
                     "__declspec(fileTable align(4)) int x;",
                     "__declspec(align(4) section \".data\") int x;",
                     '__attribute__((used, __section__(".data"))) int x;'):
            with self.subTest(decl=decl):
                self.assertIn("section-override", rules_of(self.HEADER + decl))

    def test_header_and_macros(self):
        aliases = cfm.collect_aliases([
            "#define PLACE __declspec(TABLE)\n#define HERE PLACE\n"
            "#define TABLE fileTable\n#define ATTR(x) __declspec(x)\n", self.HEADER])
        for attr in ("__declspec(fileTable)", "__declspec(TABLE)", "HERE", "ATTR(TABLE)"):
            with self.subTest(attr=attr):
                self.assertIn("section-override", rules_of(attr + " int x;", aliases))
        self.assertEqual(rules_of("ATTR(align(16)) int fileTable;", aliases), set())

    def test_other_attributes_and_unused_names(self):
        self.assertEqual(rules_of(self.HEADER + """
#define UNUSED __declspec(fileTable)
/* #pragma define_section other ".data" RW */
__declspec(other) __declspec(align(fileTable)) int fileTable;
__attribute__((used, aligned(4))) int y;
const char *s = "__declspec(fileTable)";
"""), set())

    def test_macro_in_pragma_and_attribute_list(self):
        source = ('#define TABLE fileTable\n#pragma define_section TABLE ".data" RW\n'
                  '#define OPTIONS align(16), fileTable\n#define PLACE(x) __declspec( x )\n')
        for attr in ("__declspec(fileTable)", "__declspec(OPTIONS)", "PLACE(TABLE)"):
            with self.subTest(attr=attr):
                self.assertIn("section-override", rules_of(source + attr + " int x;"))

    def test_section_type(self):
        for kind in ("data_type", "code_type"):
            with self.subTest(kind=kind):
                self.assertIn("section-override", rules_of(f'#pragma section {kind} ".mine"\n'))

    def test_named_block(self):
        for decl in ("int x = 1;", "static int x[4] = { 1 };", 'extern "C" { int x = 1; }',
                     "enum { RET = 1 } w = RET;", "#if 0\ntypedef struct { int a; }\n#endif\nconst int w[1] = { 1 };",
                     "struct S { static int *f(void) { static int w[1] = { 1 }; return w; } };"):
            with self.subTest(decl=decl):
                self.assertIn("data-in-pragma-section", rules_of(
                    self.HEADER + "#pragma section fileTable begin\n" + decl
                    + "\n#pragma section fileTable end\n"))

    def test_init_functions_and_declarations(self):
        self.assertEqual(rules_of(
            '#pragma define_section INIT ".init" abs32 RX\n#pragma section INIT begin\n'
            'extern int x; typedef int T; void g(void);\n'
            'struct S { int member; };\n'
            'static void f(void) { int i = 1; x = i; }\n#pragma section INIT end\n'), set())


class TestOtherSpellings(unittest.TestCase):
    def test_while_zero_variants(self):
        for cond in ("0", "0U", "0u", "0L", "0x0", "((0))", "false", "FALSE", "!1", " 0 "):
            with self.subTest(cond=cond):
                self.assertIn("do-while-zero", rules_of(
                    f"void f(int *p) {{\n    do {{ p[0] = 1; }} while ({cond});\n}}\n"))

    def test_while_zero_through_a_macro(self):
        self.assertIn("do-while-zero", rules_of(
            "#define ZERO 0\nvoid f(int *p) {\n    do { p[0] = 1; } while (ZERO);\n}\n"))

    def test_real_loops_are_clean(self):
        self.assertEqual(rules_of(
            "void f(int *p, int n) {\n    do { p[0] = 1; } while (n);\n"
            "    do { p[1] = 1; } while (n > 0);\n    do { p[2] = 1; } while (10);\n}\n"), set())

    def test_volatile_local_spellings(self):
        for decl in ("volatile int x;", "int volatile x;", "const volatile int x;",
                     "int * volatile p;", "int *const volatile p;", "volatile int a[4];",
                     "static volatile int x;", "volatile struct S s;", "volatile int x = 1;"):
            with self.subTest(decl=decl):
                self.assertIn("volatile-local", rules_of(
                    f"struct S {{ int a; }};\nvoid f(int *q) {{\n    {decl}\n    *q = 1;\n}}\n"))

    def test_volatile_beside_a_pointer_or_in_brackets(self):
        for decl in ("volatile int *p, x;", "volatile int *p = &g, x;", "volatile int *p = h(1, 2), x;",
                     "volatile int *a[2] = { &g, &g }, x;", "volatile int (*r)[2], x;", "int *p, *volatile q;",
                     "volatile int (x);", "volatile int ((x)) = 1;", "volatile int (x[2]);", "vint *p, (x);",
                     "volatile int (*fp)(int, int), x;", "void (*volatile fp)(int);", "int volatile *p, x;"):
            with self.subTest(decl=decl):
                self.assertEqual(rules_of(
                    f"typedef volatile int vint;\nvoid f(int c) {{\n    {decl}\n}}\n"), {"volatile-local"})
                [finding] = [f for f in cfm.scan_source(
                    "x.c", f"typedef volatile int vint;\nvoid f(int c) {{\n    if (c * 2) {{\n    {decl}\n    }}\n}}\n")]
                self.assertEqual(finding.line, 4)

    def test_only_pointers_to_volatile_are_clean(self):
        for decl in ("volatile int *p, *q;", "volatile int *p = h(1, 2), *q = &g;", "volatile int (*p);",
                     "volatile int *(p), **q;", "volatile int *a[2] = { &g, &g };", "volatile int (*fp)(int, int);",
                     "void (*fp)(volatile int);", "h((volatile int)c, c);", "if (c * 2) { volatile int *p, *q; }",
                     "if (*(volatile int *)c) { c = 1; }", "extern volatile int *p, x;",
                     "int vint = 1;"):
            with self.subTest(decl=decl):
                self.assertEqual(rules_of(
                    f"typedef volatile int vint;\nvoid f(int c) {{\n    {decl}\n}}\n"), set())

    def test_volatile_through_a_typedef_or_macro(self):
        self.assertIn("volatile-local", rules_of(
            "typedef volatile int vint;\nvoid f(void) {\n    vint x;\n    x = 1;\n}\n"))
        self.assertIn("volatile-local", rules_of(
            "typedef volatile unsigned int vu32;\nvoid f(void) {\n    vu32 x = 0;\n}\n"))
        self.assertIn("volatile-local", rules_of(
            "#define VOL volatile\nvoid f(void) {\n    VOL int x;\n    x = 1;\n}\n"))
        aliases = cfm.collect_aliases(["typedef volatile unsigned short vu16;\n"])
        self.assertIn("volatile-local", rules_of("void f(void) {\n    vu16 x;\n}\n", aliases))

    def test_every_name_of_a_typedef_and_a_pointer_macro_count(self):
        for alias, use in (("typedef int * volatile Ptr;", "Ptr y;"), ("typedef volatile int X, Y;", "Y y;"),
                           ("typedef volatile int X, Y;", "X y;"), ("typedef int X, * volatile Y;", "Y y;"),
                           ("typedef volatile int A[4];", "A y;"), ("typedef volatile int *P, V;", "V y;"),
                           ("typedef int (*volatile F)(int);", "F y;"), ("typedef volatile int (X);", "X y;"),
                           ("typedef volatile struct T { int x; } S;", "S y;"),
                           ("typedef struct { int x[2]; union { int a; } u; } volatile S;", "S y;"),
                           ("typedef volatile int X, Y;\ntypedef Y Z;", "Z y;"),
                           ("#define P int * volatile", "P y;"), ("#define D(t, n) volatile t n", "D(int, y);")):
            with self.subTest(alias=alias, use=use):
                self.assertEqual(rules_of(f"{alias}\nvoid f(void) {{\n    {use}\n}}\n"), {"volatile-local"})
        for alias, use in (("typedef volatile int *P, V;", "P y;"), ("typedef int * volatile Ptr;", "Ptr *y;"),
                           ("typedef int X, * volatile Y;", "X y;"), ("#define P volatile int *", "P y;"),
                           ("typedef struct { volatile int x; } S;", "S y;"),
                           ("typedef struct { volatile int x; } S, *T;", "T y;"),
                           ("#define REG (*(volatile int *)0x04000000)", "REG = 1;")):
            with self.subTest(alias=alias, use=use):
                self.assertEqual(rules_of(f"{alias}\nvoid f(void) {{\n    {use}\n}}\n"), set())

    def test_volatile_in_a_loop_after_a_label_or_with_its_struct(self):
        for text in ("for (volatile int i = 0; i < 3; ++i) {}", "for(vint i = 0; i < 3; ++i) {}",
                     "for (int * volatile p = 0; p; ) {}", "volatile struct { int x; } y;",
                     "volatile int y(0);", "volatile int y(c);", "volatile int y(*p);", "volatile int y(c * 3);",
                     "volatile Item y(*p);", "vint y(*p);", "int *const (*volatile y)[4] = p;",
                     "int * volatile (*volatile y)[4] = p;",
                     "int VOL (y) = c;", "int *volatile vint(*p);", "VOL int y(h(c, (3)));", "volatile int a, y(*p);", "volatile unsigned int (y);", "volatile int y = (0);",
                     "volatile struct T { int x; struct { int z; } u; } y;", "struct { int x; } volatile y;",
                     "volatile union { int x; } y, *z;", "volatile enum { A, B } y;",
                     "switch (c) { case 1: volatile int y; }", "while (c) volatile int y = c;",
                     "if (c) {} else volatile int y = c;"):
            with self.subTest(text=text):
                self.assertEqual(rules_of(
                    f"#define VOL volatile\ntypedef volatile int vint;\nvoid f(int c) {{\n    {text}\n}}\n"), {"volatile-local"})
        for text in ("for (volatile int *p = &g; c; ++p) {}", "for (vint *p = &g, *q = p; c; ++p) {}",
                     "volatile struct { int x; } *y;", "vint (*y)[4] = p;", "const vint (*y)[4] = p;",
                     "volatile unsigned int (*y)[4] = p;", "volatile Item (*y)[4] = p;", "VOL Item (*y)[4] = p;", "struct { volatile int x; } y;",
                     "struct T { struct { volatile int x; } u; volatile int z; } y;",
                     "for (; c; ) { *(vint *)c = 1; }", "switch (c) { case 1: c = *(vint *)c; }"):
            with self.subTest(text=text):
                self.assertEqual(rules_of(
                    f"#define VOL volatile\ntypedef volatile int vint;\nvoid f(int c) {{\n    {text}\n}}\n"), set())

    def test_inline_assembly_spellings(self):
        for text in ("asm { nop }", "asm\n    {\n nop\n }", '__asm("nop");', '__asm__ volatile ("nop");', "asm nop"):
            with self.subTest(text=text):
                self.assertIn("inline-asm", rules_of(f"void f(int c) {{\n    {text}\n}}\n"))
        self.assertEqual(rules_of("#define CLZ(x) asm { \\\n clz x, x }\nvoid f(int c) {\n    CLZ(c)\n}\n"),
                         {"inline-asm"})
        self.assertEqual(rules_of('/* asm { nop } */\nasm void f(void) {\n    nop\n}\n'
                                  'void g(void) {\n    h("asm { nop }", s.asm_flags);\n}\n'), set())

    def test_pointer_to_volatile_and_hardware_access_are_clean(self):
        aliases = cfm.collect_aliases(["typedef volatile unsigned short vu16;\n"])
        source = (
            "extern volatile int g_reg;\n"
            "void f(vu16 *hw, volatile int *p) {\n"
            "    volatile int *q = p;\n"
            "    vu16 *r = hw;\n"
            "    extern volatile int other;\n"
            "    *(volatile int *)0x04000000 = 1;\n"
            "    *q = (int)*r + other;\n"
            "}\n")
        self.assertEqual(rules_of(source, aliases), set())

    def test_section_override_through_a_macro(self):
        self.assertIn("section-override", rules_of(
            '#define IN_TEXT __declspec(section ".text")\n'
            "IN_TEXT const unsigned int w[] = {0xe12fff1e};\n"))

    def test_register_pin_through_a_macro(self):
        self.assertIn("register-pin", rules_of(
            '#define PIN register int x asm("r4")\nint f(int a) {\n    PIN = a;\n    return x;\n}\n'))
        self.assertIn("register-pin", rules_of(
            '#define R4 asm("r4")\nint f(int a) {\n    register int x R4 = a;\n    return x;\n}\n'))


class TestCxxBlocks(unittest.TestCase):
    """A function inside `extern "C" {}` or a namespace is a file-scope function."""

    WRAPPERS = ('extern "C" {\n%s}\n', 'extern "C"\n{\nint g(void);\n%s}\n',
                "namespace {\n%s}\n", 'namespace a {\nextern "C" {\n%s}\n}\n')

    def test_body_rules_see_inside_a_block(self):
        for wrapper in self.WRAPPERS:
            for rule in ("volatile-local", "do-while-zero"):
                body = {"volatile-local": "volatile int x = 1;",
                        "do-while-zero": "do { *p = 1; } while (0);"}[rule]
                with self.subTest(wrapper=wrapper, rule=rule):
                    self.assertIn(rule, rules_of(wrapper % f"void f(int *p) {{\n    {body}\n}}\n"))

    def test_code_after_a_block_is_still_seen(self):
        self.assertIn("volatile-local", rules_of(
            'extern "C" {\nvoid g(void);\n}\nvoid f(void) {\n    volatile int x;\n}\n'))

    def test_a_block_with_a_function_defines_a_function(self):
        self.assertTrue(cfm.defines_function('extern "C" {\nint f(void) { return 1; }\n}\n'))
        self.assertFalse(cfm.defines_function('extern "C" {\nint f(void);\n}\n'))

    def test_declarations_and_struct_members_are_clean(self):
        self.assertEqual(rules_of(
            'extern "C" {\nextern volatile int g;\nstruct S { volatile int a; };\n'
            "int f(struct S *s) { return s->a + g; }\n}\n"), set())

    def test_data_in_a_pragma_section_inside_a_block_is_still_flagged(self):
        self.assertIn("data-in-pragma-section", rules_of(
            'extern "C" {\n#pragma section INIT begin\nconst int w[1] = { 1 };\n'
            "#pragma section INIT end\n}\n"))


def make_object(text: bytes, marks, relocs=()) -> bytes:
    """A little-endian ARM ELF with one executable `.text`, `$a`/`$t`/`$d`
    mapping symbols at the given offsets, and REL relocations at `relocs`."""
    strtab = bytearray(b"\0")
    syms = [struct.pack("<IIIBBH", 0, 0, 0, 0, 0, 0)]
    for name, offset in marks:
        syms.append(struct.pack("<IIIBBH", len(strtab), offset, 0, 0, 0, 1))
        strtab += name.encode() + b"\0"
    syms.append(struct.pack("<IIIBBH", len(strtab), 0, 0, 0x10, 0, 0))
    strtab += b"extern_sym\0"
    rel = b"".join(struct.pack("<II", off, ((len(syms) - 1) << 8) | 2) for off in relocs)
    shstr = b"\0.text\0.symtab\0.strtab\0.rel.text\0.shstrtab\0"
    names = {".text": 1, ".symtab": 7, ".strtab": 15, ".rel.text": 23, ".shstrtab": 33}
    body = bytearray(52)
    where = {}
    for key, data in ((".text", text), (".symtab", b"".join(syms)), (".strtab", bytes(strtab)),
                      (".rel.text", rel), (".shstrtab", shstr)):
        while len(body) % 4:
            body.append(0)
        where[key] = (len(body), len(data))
        body += data
    while len(body) % 4:
        body.append(0)
    shoff = len(body)
    body += struct.pack("<IIIIIIIIII", *([0] * 10))
    body += struct.pack("<IIIIIIIIII", names[".text"], 1, 0x6, 0, *where[".text"], 0, 0, 4, 0)
    body += struct.pack("<IIIIIIIIII", names[".symtab"], 2, 0, 0, *where[".symtab"], 3, 1, 4, 16)
    body += struct.pack("<IIIIIIIIII", names[".strtab"], 3, 0, 0, *where[".strtab"], 0, 0, 1, 0)
    body += struct.pack("<IIIIIIIIII", names[".rel.text"], 9, 0, 0, *where[".rel.text"], 2, 1, 4, 8)
    body += struct.pack("<IIIIIIIIII", names[".shstrtab"], 3, 0, 0, *where[".shstrtab"], 0, 0, 1, 0)
    body[:52] = b"\x7fELF\x01\x01\x01" + b"\0" * 9 + struct.pack(
        "<HHIIIIIHHHHHH", 1, 40, 1, 0, 0, shoff, 0, 52, 0, 0, 40, 6, 5)
    return bytes(body)


def words(*values: int) -> bytes:
    return b"".join(struct.pack("<I", v) for v in values)


def data_words(data: bytes) -> list:
    with tempfile.TemporaryDirectory() as directory:
        path = Path(directory) / "x.o"
        path.write_bytes(data)
        return cfm.data_words_in_code(path)


class TestDataInText(unittest.TestCase):
    """The object check catches a raw word however its source spelled it."""

    def test_a_dcd_word_is_flagged(self):
        # mov r0,#1 ; dcd 0xe12fff1e  ($d at 4, loaded by nothing)
        self.assertEqual(data_words(make_object(words(0xE3A00001, 0xE12FFF1E),
                                                [("$a", 0), ("$d", 4)])), [(".text", 4)])

    def test_a_literal_pool_word_is_clean(self):
        # ldr r0,[pc,#0] loads offset 8; bx lr; the pool word
        self.assertEqual(data_words(make_object(words(0xE59F0000, 0xE12FFF1E, 0x12345678),
                                                [("$a", 0), ("$d", 8)])), [])

    def test_a_pool_word_before_its_load_is_clean(self):
        # the word at 0 is loaded by `ldr r0,[pc,#-12]` at 4: 4 + 8 - 12 = 0
        self.assertEqual(data_words(make_object(words(0x12345678, 0xE51F000C, 0xE12FFF1E),
                                                [("$d", 0), ("$a", 4)])), [])

    def test_adr_style_add_pc_is_clean(self):
        # add r0,pc,#0 at 0 references offset 8
        self.assertEqual(data_words(make_object(words(0xE28F0000, 0xE12FFF1E, 0xCAFEBABE),
                                                [("$a", 0), ("$d", 8)])), [])

    def test_thumb_pool_word_is_clean_and_thumb_data_is_flagged(self):
        # ldr r0,[pc,#0] (0x4800) at 0 loads ((0+4)&~3)+0 = 4
        clean = struct.pack("<HH", 0x4800, 0x4770) + words(0x11223344)
        self.assertEqual(data_words(make_object(clean, [("$t", 0), ("$d", 4)])), [])
        fake = struct.pack("<HH", 0x2001, 0x4770) + words(0x11223344)
        self.assertEqual(data_words(make_object(fake, [("$t", 0), ("$d", 4)])), [(".text", 4)])

    def test_a_relocated_word_is_clean(self):
        self.assertEqual(data_words(make_object(words(0xE12FFF1E, 0), [("$a", 0), ("$d", 4)],
                                                relocs=(4,))), [])

    def test_a_word_no_load_reaches_is_flagged_even_beside_a_pool(self):
        # the pool word at 8 is loaded; the extra word at 12 is not
        self.assertEqual(data_words(make_object(words(0xE59F0000, 0xE12FFF1E, 1, 0xE12FFF1E),
                                                [("$a", 0), ("$d", 8)])), [(".text", 12)])

    def test_plain_code_has_no_findings(self):
        self.assertEqual(data_words(make_object(words(0xE3A00001, 0xE12FFF1E), [("$a", 0)])), [])

    def test_not_an_elf_is_an_error(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "x.o"
            path.write_bytes(b"not an elf at all")
            with self.assertRaises(cfm.ObjectError):
                cfm.data_words_in_code(path)


class TestObjectCheckInATree(unittest.TestCase):
    DELINKS = (".text start:0x02000000 end:0x02100000 kind:code align:32\n\n"
               "src/main/func_02000000.c:\n    complete\n"
               "    .text start:0x02000000 end:0x02000008\n")

    def _tree(self, obj: bytes | None) -> Path:
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        root = Path(tmp.name)
        (root / "src/main").mkdir(parents=True)
        (root / "src/main/func_02000000.c").write_text(
            "asm void func_02000000(void) {\n    mov r0, #1\n    lbl: dcd 0xe12fff1e\n}\n",
            encoding="utf-8")
        (root / "config/eur/arm9").mkdir(parents=True)
        (root / "config/eur/arm9/delinks.txt").write_text(self.DELINKS, encoding="utf-8")
        (root / "build/eur/delinks").mkdir(parents=True)
        if obj is not None:
            target = root / "build/eur/src/main/func_02000000.o"
            target.parent.mkdir(parents=True)
            target.write_bytes(obj)
        return root

    def _main(self, *args):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            code = cfm.main(list(args))
        return code, out.getvalue()

    def test_object_finding_fails_even_when_the_source_lint_is_blind(self):
        # Token pasting hides `dcd` from the lexical rules; the object shows it.
        root = self._tree(make_object(words(0xE3A00001, 0xE12FFF1E), [("$a", 0), ("$d", 4)]))
        (root / "src/main/func_02000000.c").write_text(
            "#define CAT(a, b) a##b\nasm void func_02000000(void) {\n    mov r0, #1\n"
            "    CAT(d, cd) 0xe12fff1e\n}\n", encoding="utf-8")
        code, out = self._main("--root", str(root))
        self.assertEqual(code, 0, out)  # source lint alone is blind to it
        code, out = self._main("--root", str(root), "--version", "eur")
        self.assertEqual(code, 1)
        self.assertIn("NEW: data-in-text src/main/func_02000000.c: eur .text+0x4", out)

    def test_clean_object_passes(self):
        root = self._tree(make_object(words(0xE3A00001, 0xE12FFF1E), [("$a", 0)]))
        code, out = self._main("--root", str(root), "--version", "eur")
        self.assertEqual(code, 1, out)  # the source still has the lexical `dcd`
        self.assertIn("raw-data-directive", out)
        self.assertNotIn("data-in-text src", out)

    def test_unbuilt_version_is_an_input_error(self):
        root = self._tree(None)
        code, out = self._main("--root", str(root), "--version", "usa")
        self.assertEqual(code, 2)
        self.assertIn("build the region first", out)

    def test_missing_object_is_an_input_error(self):
        root = self._tree(None)
        code, out = self._main("--root", str(root), "--version", "eur")
        self.assertEqual(code, 2)
        self.assertIn("missing build/eur/src/main/func_02000000.o", out)


class TestBaselineIdentity(unittest.TestCase):
    """Round 005: a baseline line is one finding, so swapping one for another
    in the same file fails, and pruning only ever removes lines."""

    def _tree(self, source: str) -> Path:
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        root = Path(tmp.name)
        (root / "src").mkdir()
        (root / "src/a.c").write_text(source, encoding="utf-8")
        return root

    def _main(self, *args):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            code = cfm.main(list(args))
        return code, out.getvalue()

    TWO = ("void f(int *p) {\n    do { p[0] = 1; } while (0);\n}\n"
           "void g(int *p) {\n    volatile int spill;\n    spill = *p;\n}\n")

    def test_swapping_one_finding_for_another_in_the_same_file_fails(self):
        root = self._tree(self.TWO)
        self.assertEqual(self._main("--root", str(root), "--write-baseline")[0], 0)
        self.assertEqual(self._main("--root", str(root))[0], 0)
        # Fix the volatile local, add a different one in the same file.
        (root / "src/a.c").write_text(
            self.TWO.replace("volatile int spill;", "int spill;")
            + "void h(int *p) {\n    volatile int other;\n    other = *p;\n}\n", encoding="utf-8")
        code, out = self._main("--root", str(root))
        self.assertEqual(code, 1)
        self.assertIn("NEW: volatile-local src/a.c: volatile int other;", out)
        self.assertIn("STALE: volatile-local src/a.c: volatile int spill;", out)

    def test_prune_removes_a_stale_line_and_adds_nothing(self):
        root = self._tree(self.TWO)
        self._main("--root", str(root), "--write-baseline")
        baseline = root / "tools/fake_match_baseline.txt"
        before = baseline.read_text(encoding="utf-8").splitlines()
        (root / "src/a.c").write_text(self.TWO.replace("volatile int spill;", "int spill;"),
                                      encoding="utf-8")
        code, out = self._main("--root", str(root), "--prune-baseline")
        self.assertEqual(code, 0, out)
        after = baseline.read_text(encoding="utf-8").splitlines()
        self.assertEqual([line for line in before if line not in after],
                         [line for line in before if line.startswith("volatile-local")])
        self.assertEqual([line for line in after if line not in before], [])
        self.assertEqual(self._main("--root", str(root))[0], 0)

    def test_prune_never_records_a_new_finding(self):
        root = self._tree(self.TWO)
        self._main("--root", str(root), "--write-baseline")
        baseline = root / "tools/fake_match_baseline.txt"
        before = baseline.read_text(encoding="utf-8")
        (root / "src/a.c").write_text(self.TWO + "void h(int *p) {\n    volatile int other;\n}\n",
                                      encoding="utf-8")
        code, _ = self._main("--root", str(root), "--prune-baseline")
        self.assertEqual(code, 1)  # the new finding still fails
        self.assertEqual(baseline.read_text(encoding="utf-8"), before)

    def test_two_identical_lines_are_two_entries(self):
        root = self._tree("void f(int *p) {\n    do { p[0] = 1; } while (0);\n}\n"
                          "void g(int *p) {\n    do { p[0] = 1; } while (0);\n}\n")
        self._main("--root", str(root), "--write-baseline")
        lines = [ln for ln in (root / "tools/fake_match_baseline.txt")
                 .read_text(encoding="utf-8").splitlines() if ln.startswith("do-while-zero")]
        self.assertEqual([ln.split("\t")[2] for ln in lines], ["1", "2"])

    def test_format_one_baseline_is_refused(self):
        root = self._tree("int x;\n")
        (root / "tools").mkdir()
        (root / "tools/fake_match_baseline.txt").write_text(
            "do-while-zero\tsrc/a.c\t1\n", encoding="utf-8")
        with contextlib.redirect_stderr(io.StringIO()):
            code, _ = self._main("--root", str(root))
        self.assertEqual(code, 2)


if __name__ == "__main__":
    unittest.main()
