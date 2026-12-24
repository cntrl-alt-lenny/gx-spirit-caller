"""Unit tests for tools/rename_symbol.py.

Covers the two pure functions (IDENT_RE validation, rewrite_first_token)
and the find_symbol search against a synthetic config tree. Does not
invoke main() — argparse + sys.exit paths are exercised by the smoke
tests baked into the tool's PR description.
"""

from __future__ import annotations

import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

_TOOLS = Path(__file__).resolve().parent.parent / "tools"
sys.path.insert(0, str(_TOOLS))

import rename_symbol  # noqa: E402
from rename_symbol import (  # noqa: E402
    IDENT_RE,
    cascade_rename,
    cascade_rename_many,
    find_symbol,
    read_batch,
    rewrite_first_token,
)


def _write_symbols(path: Path, lines: list[str]) -> Path:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("\n".join(lines) + "\n")
    return path


class TestIdentValidation(unittest.TestCase):
    def test_valid_names(self):
        for name in ("Entry", "main", "_underscore", "Duel_DrawCard",
                     "FX_MulFx", "__register_global_object", "a0"):
            self.assertIsNotNone(IDENT_RE.match(name), f"should accept {name!r}")

    def test_rejects_leading_digit(self):
        self.assertIsNone(IDENT_RE.match("0foo"))

    def test_rejects_dots(self):
        self.assertIsNone(IDENT_RE.match(".L_02021008"))

    def test_rejects_dashes(self):
        self.assertIsNone(IDENT_RE.match("bad-name"))

    def test_rejects_spaces(self):
        self.assertIsNone(IDENT_RE.match("has space"))

    def test_rejects_empty(self):
        self.assertIsNone(IDENT_RE.match(""))


class TestRewriteFirstToken(unittest.TestCase):
    """The rewrite_first_token function is the one place we actually
    mutate a symbols.txt — if it miscounts columns, every downstream
    line in the file shifts by N bytes and the whole config corrupts."""

    def _run(self, content: str, line_no: int, old: str, new: str) -> str:
        with tempfile.NamedTemporaryFile("w", suffix=".txt", delete=False) as f:
            f.write(content)
            path = Path(f.name)
        try:
            rewrite_first_token(path, line_no, old, new)
            return path.read_text()
        finally:
            path.unlink(missing_ok=True)

    def test_simple_first_token_replacement(self):
        out = self._run(
            "Entry kind:function(arm,size=0x4) addr:0x02000800\n",
            line_no=1, old="Entry", new="CRT_Entry",
        )
        self.assertEqual(
            out,
            "CRT_Entry kind:function(arm,size=0x4) addr:0x02000800\n",
        )

    def test_leading_whitespace_preserved(self):
        # dsd sometimes indents continuation lines; the leading
        # whitespace must survive the rewrite exactly.
        out = self._run(
            "    Entry kind:function(arm,size=0x4) addr:0x02000800\n",
            line_no=1, old="Entry", new="Foo",
        )
        self.assertEqual(
            out,
            "    Foo kind:function(arm,size=0x4) addr:0x02000800\n",
        )

    def test_trailing_content_preserved(self):
        # After the first token, everything else is byte-for-byte
        # identical — including any inline comments or spacing quirks.
        out = self._run(
            "Entry  kind:function(arm,size=0x4)  addr:0x02000800  # noqa\n",
            line_no=1, old="Entry", new="F",
        )
        self.assertEqual(
            out,
            "F  kind:function(arm,size=0x4)  addr:0x02000800  # noqa\n",
        )

    def test_other_lines_untouched(self):
        out = self._run(
            "Halt kind:function(thumb,size=0x4) addr:0x02000584\n"
            "Entry kind:function(arm,size=0x4) addr:0x02000800\n"
            "main kind:function(arm,size=0x10) addr:0x02000c34\n",
            line_no=2, old="Entry", new="CRT_Entry",
        )
        self.assertEqual(
            out,
            "Halt kind:function(thumb,size=0x4) addr:0x02000584\n"
            "CRT_Entry kind:function(arm,size=0x4) addr:0x02000800\n"
            "main kind:function(arm,size=0x10) addr:0x02000c34\n",
        )

    def test_assertion_fires_on_mismatch(self):
        # Wrong `old` argument should trip the assertion, not silently
        # corrupt the file.
        with self.assertRaises(AssertionError):
            self._run(
                "Entry kind:function(arm,size=0x4) addr:0x02000800\n",
                line_no=1, old="NotEntry", new="Foo",
            )


class TestFindSymbol(unittest.TestCase):
    def _make_tree(self, tmp: Path, files: dict[str, str]) -> Path:
        """Build a synthetic config/ tree. Keys are paths relative to the
        fake config root (e.g. 'eur/arm9/symbols.txt')."""
        root = tmp / "config-fake"
        for rel, content in files.items():
            p = root / rel
            p.parent.mkdir(parents=True, exist_ok=True)
            p.write_text(content)
        return root

    def _patch_config_root(self, fake_root: Path):
        # find_symbol walks `rename_symbol.CONFIG`, which is set from
        # a module-level constant. Temporarily redirect it.
        self._orig = rename_symbol.CONFIG
        rename_symbol.CONFIG = fake_root

    def _restore(self):
        rename_symbol.CONFIG = self._orig

    def test_single_match(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = self._make_tree(Path(tmp), {
                "eur/arm9/symbols.txt":
                    "Entry kind:function(arm,size=0x4) addr:0x02000800\n"
                    "main kind:function(arm,size=0x10) addr:0x02000c34\n",
            })
            self._patch_config_root(root)
            try:
                hits = find_symbol("Entry", version_filter=None)
                self.assertEqual(len(hits), 1)
                path, line = hits[0]
                self.assertEqual(line, 1)
                self.assertEqual(path.name, "symbols.txt")
            finally:
                self._restore()


class TestCascadeRename(unittest.TestCase):
    def _make_tree(self, tmp: Path, files: dict[str, str]) -> Path:
        root = tmp / "config-fake"
        for rel, content in files.items():
            path = root / rel
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(content)
        return root

    def _patch_config_root(self, fake_root: Path):
        self._orig = rename_symbol.CONFIG
        rename_symbol.CONFIG = fake_root

    def _setup(self, root: Path) -> None:
        self._old_root = rename_symbol.ROOT
        self._old_config = rename_symbol.CONFIG
        rename_symbol.ROOT = root
        rename_symbol.CONFIG = root / "config"
        self.addCleanup(self._restore)

    def _restore(self) -> None:
        if hasattr(self, "_old_root"):
            rename_symbol.ROOT = self._old_root
            rename_symbol.CONFIG = self._old_config
        else:
            rename_symbol.CONFIG = self._orig

    def test_all_regions_update_symbols_content_and_filenames(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self._setup(root)
            for region, source_dir in (
                ("eur", root / "src" / "main"),
                ("usa", root / "src" / "usa" / "main"),
                ("jpn", root / "src" / "jpn" / "main"),
            ):
                _write_symbols(
                    root / "config" / region / "arm9" / "symbols.txt",
                    ["Task_InvokeOld kind:function(arm,size=0x2c) addr:0x0200634c"],
                )
                delink_path = root / "config" / region / "arm9" / "delinks.txt"
                source_name = "src/main/Task_InvokeOld.c" if region == "eur" else f"src/{region}/main/Task_InvokeOld.c"
                _write_symbols(delink_path, [source_name + ":"])
                source_dir.mkdir(parents=True, exist_ok=True)
                (source_dir / "Task_InvokeOld.c").write_text(
                    "void Task_InvokeOld(void) { Task_InvokeOld(); }\n",
                )
                if region == "usa":
                    (source_dir / "Task_InvokeOld.s").write_text(".word 0\n")

            messages = cascade_rename(
                "Task_InvokeOld", "Task_InvokeLockedIrq",
            )

            self.assertIn("3 symbol table(s)", messages[0])
            for region, source_dir in (
                ("eur", root / "src" / "main"),
                ("usa", root / "src" / "usa" / "main"),
                ("jpn", root / "src" / "jpn" / "main"),
            ):
                symbols = (root / "config" / region / "arm9" / "symbols.txt").read_text()
                self.assertIn("Task_InvokeLockedIrq kind:function", symbols)
                renamed = source_dir / "Task_InvokeLockedIrq.c"
                self.assertTrue(renamed.exists())
                self.assertNotIn("Task_InvokeOld", renamed.read_text())
                delinks = (root / "config" / region / "arm9" / "delinks.txt").read_text()
                self.assertIn("Task_InvokeLockedIrq.c:", delinks)
                self.assertNotIn("Task_InvokeOld.c:", delinks)
            self.assertTrue((root / "src" / "usa" / "main" / "Task_InvokeLockedIrq.s").exists())

    def test_cascade_is_atomic_on_region_collision(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self._setup(root)
            _write_symbols(
                root / "config" / "eur" / "arm9" / "symbols.txt",
                ["Task_InvokeOld kind:function(arm,size=0x2c) addr:0x0200634c"],
            )
            _write_symbols(
                root / "config" / "usa" / "arm9" / "symbols.txt",
                ["Task_InvokeOld kind:function(arm,size=0x2c) addr:0x0200634c",
                 "Taken kind:function(arm,size=0x4) addr:0x02001000"],
            )
            _write_symbols(
                root / "config" / "jpn" / "arm9" / "symbols.txt",
                ["Task_InvokeOld kind:function(arm,size=0x2c) addr:0x0200634c"],
            )
            with self.assertRaisesRegex(ValueError, "already in use in usa"):
                cascade_rename("Task_InvokeOld", "Taken")
            self.assertIn("Task_InvokeOld", (root / "config" / "eur" / "arm9" / "symbols.txt").read_text())

    def test_region_cascade_does_not_touch_shared_source_tree(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            self._setup(root)
            for region in ("eur", "usa", "jpn"):
                _write_symbols(
                    root / "config" / region / "arm9" / "symbols.txt",
                    ["func_02018b70 kind:function(arm,size=0x20) addr:0x02018b70"],
                )
            _write_symbols(
                root / "config" / "eur" / "arm9" / "delinks.txt",
                ["src/main/func_02018b70.c:"],
            )
            _write_symbols(
                root / "config" / "usa" / "arm9" / "delinks.txt",
                ["src/usa/main/func_02018b70.c:"],
            )
            _write_symbols(
                root / "config" / "jpn" / "arm9" / "delinks.txt",
                ["src/jpn/main/func_02018b70.c:"],
            )
            for _region, directory in (
                ("eur", root / "src" / "main"),
                ("usa", root / "src" / "usa" / "main"),
                ("jpn", root / "src" / "jpn" / "main"),
            ):
                directory.mkdir(parents=True, exist_ok=True)
                (directory / "func_02018b70.c").write_text(
                    "void func_02018b70(void) { func_02018b70(); }\n",
                )
            (root / "src" / "main" / "SysWork_ClearField0x810.c").write_text(
                "void SysWork_ClearField0x810(void) {}\n",
            )

            cascade_rename(
                "func_02018b70", "SysWork_ClearField0x810", "usa",
            )

            self.assertTrue(
                (root / "src" / "usa" / "main" / "SysWork_ClearField0x810.c").exists()
            )
            self.assertTrue(
                (root / "src" / "main" / "func_02018b70.c").exists()
            )
            self.assertIn(
                "func_02018b70",
                (root / "src" / "main" / "func_02018b70.c").read_text(),
            )

    def _put(self, root: Path, files: dict[str, str]) -> None:
        for name, content in files.items():
            path = root / name
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(content, encoding="utf-8", newline="\n")

    def _cascade_tree(self, files: dict[str, str]) -> Path:
        """A project root with these files; every region has a symbols.txt."""
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        root = Path(tmp.name)
        self._setup(root)
        symbols = "func_02001234 kind:function(arm,size=0x20) addr:0x02001234\n"
        self._put(root, {
            **{f"config/{r}/arm9/symbols.txt": symbols for r in ("eur", "usa", "jpn")},
            **files,
        })
        return root

    def _contents(self, root: Path) -> dict[str, bytes]:
        return {
            p.relative_to(root).as_posix(): p.read_bytes()
            for p in root.rglob("*") if p.is_file()
        }

    def _assert_refused(self, root: Path, reason: str, *args) -> None:
        before = self._contents(root)
        with self.assertRaisesRegex(ValueError, reason):
            cascade_rename(*args)
        self.assertEqual(self._contents(root), before)

    def test_placeholder_needs_a_region(self):
        root = self._cascade_tree({
            "src/main/func_02001234.c": "void func_02001234(void) {}\n",
            "src/usa/main/func_02001234.c": "int func_02001234(int a) { return a; }\n",
        })
        self._assert_refused(root, "Give --version", "func_02001234", "Task_Run")

        cascade_rename("func_02001234", "Task_Run", "eur")

        usa = root / "src" / "usa" / "main" / "func_02001234.c"
        self.assertIn("func_02001234", usa.read_text())
        self.assertIn("func_02001234", (root / "config/usa/arm9/symbols.txt").read_text())
        self.assertTrue((root / "src" / "main" / "Task_Run.c").exists())

    def test_partial_name_needs_a_region(self):
        root = self._cascade_tree({
            f"config/{r}/arm9/symbols.txt": "Text_02005088 kind:function(arm,size=0x20) addr:0x02005088\n"
            for r in ("eur", "usa", "jpn")
        })
        self._assert_refused(root, "Give --version", "Text_02005088", "Text_Draw")

    def test_tier_suffixes_keep_their_tier(self):
        for tier in (".legacy.c", ".legacy_sp3.c", ".sp1p2.c", ".thumb.c", ".c", ".s"):
            with self.subTest(tier=tier):
                root = self._cascade_tree({
                    f"src/main/func_02001234{tier}": "func_02001234\n",
                    "config/eur/arm9/delinks.txt":
                        f"src/main/func_02001234{tier}:\n    complete\n"
                        "    .text start:0x02001234 end:0x02001254\n",
                })
                cascade_rename("func_02001234", "Task_Run", "eur")
                self.assertEqual(
                    (root / f"src/main/Task_Run{tier}").read_text(), "Task_Run\n")
                self.assertEqual(
                    (root / "config/eur/arm9/delinks.txt").read_text(),
                    f"src/main/Task_Run{tier}:\n    complete\n"
                    "    .text start:0x02001234 end:0x02001254\n")

    def test_file_named_by_address_only_is_renamed(self):
        for symbol, unit in (
            ("func_02001234", "src/main/main_02001234.legacy.c"),
            ("func_ov020_021ada6c", "src/overlay020/ov020_021ada6c.c"),
        ):
            with self.subTest(unit=unit):
                line = f"{symbol} kind:function(arm,size=0x8) addr:0x{symbol[-8:]}\n"
                root = self._cascade_tree({
                    unit: f"int {symbol}(void) {{ return 1; }}\n",
                    "config/eur/arm9/symbols.txt": line,
                    "config/eur/arm9/delinks.txt": f"{unit}:\n",
                })
                cascade_rename(symbol, "Task_Run", "eur")
                renamed = f"{Path(unit).parent.as_posix()}/Task_Run{''.join(Path(unit).suffixes)}"
                self.assertIn("Task_Run", (root / renamed).read_text())
                self.assertEqual(
                    (root / "config/eur/arm9/delinks.txt").read_text(), f"{renamed}:\n")

    def test_shared_unit_is_renamed_in_every_delinks_file(self):
        unit = "libs/nitro/func_02001234.legacy.c"
        root = self._cascade_tree({
            unit: "void func_02001234(void) {}\n",
            "config/usa/arm9/symbols.txt": "func_02001200 kind:function(arm,size=0x20) addr:0x02001200\n",
            **{f"config/{r}/arm9/delinks.txt": f"{unit}:\n" for r in ("eur", "usa")},
        })
        cascade_rename("func_02001234", "OS_Run", "eur")
        for region in ("eur", "usa"):
            self.assertEqual(
                (root / f"config/{region}/arm9/delinks.txt").read_text(),
                "libs/nitro/OS_Run.legacy.c:\n")

    def test_refuses_a_shared_file_another_region_needs(self):
        header = "extern void func_02001234(void);\n"
        cases = {
            "libs/ file": {
                "libs/nitro/run.c": "void f(void) { func_02001234(); }\n",
                "config/usa/arm9/delinks.txt": "libs/nitro/run.c:\n",
            },
            "header": {
                "include/game/run.h": header,
                "src/usa/main/a.c": '#include "game/run.h"\n',
            },
            "header through a header": {
                "include/game/run.h": header,
                "include/game/all.h": '#include "run.h"\n',
                "src/usa/main/a.c": '#include "game/all.h"\n',
            },
        }
        for name, files in cases.items():
            with self.subTest(case=name):
                root = self._cascade_tree(files)
                self._assert_refused(
                    root, "also used by usa", "func_02001234", "Task_Run", "eur")

    def test_a_region_copy_of_a_header_is_not_the_shared_one(self):
        header = "extern void func_02001234(void);\n"
        files = {
            "include/game/run.h": header,
            "src/usa/game/run.h": header,
            "src/usa/main/a.c": '#include "../game/run.h"\n',
        }
        root = self._cascade_tree(files)
        cascade_rename("func_02001234", "Task_Run", "eur")
        self.assertEqual(
            (root / "include/game/run.h").read_text(), "extern void Task_Run(void);\n")
        self.assertEqual((root / "src/usa/game/run.h").read_text(), header)

        # The same copy does not hide a second file that includes the shared header.
        root = self._cascade_tree({
            **files, "src/usa/main/b.c": '#include "game/run.h"\n'})
        self._assert_refused(root, "also used by usa", "func_02001234", "Task_Run", "eur")

    def test_header_only_one_region_uses_is_edited(self):
        root = self._cascade_tree({
            "include/game/run.h": "extern void func_02001234(void);\n",
            "src/main/a.c": '#include "game/run.h"\n',
        })
        cascade_rename("func_02001234", "Task_Run", "eur")
        self.assertEqual(
            (root / "include/game/run.h").read_text(), "extern void Task_Run(void);\n")

    def test_header_that_the_other_region_has_a_copy_of_is_edited(self):
        header = "extern void func_02001234(void);\n"
        root = self._cascade_tree({
            "include/game/run.h": header,
            "src/main/a.c": '#include "game/run.h"\n',
            "src/usa/game/run.h": header,
            "src/usa/main/a.c": '#include "../game/run.h"\n',
        })
        cascade_rename("func_02001234", "Task_Run", "eur")
        self.assertEqual(
            (root / "include/game/run.h").read_text(), "extern void Task_Run(void);\n")
        self.assertEqual((root / "src/usa/game/run.h").read_text(), header)

    def test_cpp_files_are_renamed(self):
        root = self._cascade_tree({
            "src/main/func_02001234.cpp": 'extern "C" void func_02001234(void) {}\n',
            "src/main/user.cpp": 'extern "C" void func_02001234(void);\n',
            "config/eur/arm9/delinks.txt": "src/main/func_02001234.cpp:\n",
        })
        cascade_rename("func_02001234", "Task_Run", "eur")
        self.assertIn("Task_Run", (root / "src/main/Task_Run.cpp").read_text())
        self.assertIn("Task_Run", (root / "src/main/user.cpp").read_text())
        self.assertEqual(
            (root / "config/eur/arm9/delinks.txt").read_text(), "src/main/Task_Run.cpp:\n")

    def test_refuses_names_the_cpp_compiler_makes(self):
        symbols = "config/eur/arm9/symbols.txt"
        base = "func_02001234 kind:function(arm,size=0x20) addr:0x02001234\n"
        root = self._cascade_tree({
            symbols: base + "_ZN6Slider4drawEv kind:function(arm,size=0x20) addr:0x02001300\n"})
        self._assert_refused(root, "C\\+\\+ compiler", "_ZN6Slider4drawEv", "Slider_Draw", "eur")
        self._assert_refused(root, "C\\+\\+ compiler", "func_02001234", "_Z3runv", "eur")

        for made in ("_Z13func_02001234v", "__sinit_func_02001234.cpp"):
            with self.subTest(made=made):
                root = self._cascade_tree({
                    symbols: base + f"{made} kind:function(arm,size=0x20) addr:0x02001300\n",
                    "src/main/func_02001234.cpp": "void func_02001234() {}\n",
                })
                self._assert_refused(
                    root, "part of the C\\+\\+ symbol", "func_02001234", "Task_Run", "eur")

    def test_proven_objects_follow_the_rename(self):
        row = "main\t{0}\t0x02100000\t0x02100010\tfunc_02001234 clears 0x10 bytes\n"
        root = self._cascade_tree({
            "config/eur/proven_objects.txt": row.format("data_02100000"),
            "config/eur/arm9/symbols.txt": "data_02100000 kind:bss addr:0x02100000\n",
        })
        cascade_rename("data_02100000", "gTasks", "eur")
        self.assertEqual(
            (root / "config/eur/proven_objects.txt").read_text(), row.format("gTasks"))

    def test_matched_pairs_corpus_follows_the_rename(self):
        row = '{{"name":"{0}","module":"main","c_path":"src/main/{0}.c","mnemonics":"mov bx"}}\n'
        root = self._cascade_tree({
            "tools/corpus/matched-pairs-eur.jsonl": row.format("func_02001234") + row.format("x"),
            "tools/corpus/matched-pairs-usa.jsonl": row.format("func_02001234"),
            "src/main/func_02001234.c": "void func_02001234(void) {}\n",
        })
        cascade_rename("func_02001234", "Task_Run", "eur")
        corpus = root / "tools/corpus"
        self.assertEqual(
            (corpus / "matched-pairs-eur.jsonl").read_text(),
            row.format("Task_Run") + row.format("x"))
        self.assertEqual(
            (corpus / "matched-pairs-usa.jsonl").read_text(), row.format("func_02001234"))

    def _failing_tree(self):
        root = self._cascade_tree({
            "src/main/func_02001234.c": "void func_02001234(void) {}\n",
            "config/eur/arm9/delinks.txt": "src/main/func_02001234.c:\r\n    complete\r\n",
        })
        return root, {p: p.read_bytes() for p in root.rglob("*") if p.is_file()}

    def test_a_failed_write_puts_every_file_back(self):
        # The last edit, then the file rename, fails after the others were done.
        for target in ("_write", "rename"):
            with self.subTest(target=target):
                root, before = self._failing_tree()
                real = rename_symbol._write

                def write(path, text, real=real):
                    if path.name == "delinks.txt":
                        path.write_bytes(b"half")
                        raise PermissionError("denied")
                    real(path, text)

                patch = (
                    mock.patch.object(rename_symbol, "_write", write) if target == "_write"
                    else mock.patch.object(Path, "rename", side_effect=PermissionError("denied")))
                with patch, self.assertRaisesRegex(ValueError, "Nothing was renamed"):
                    cascade_rename("func_02001234", "Task_Run", "eur")
                self.assertEqual(
                    {p: p.read_bytes() for p in root.rglob("*") if p.is_file()}, before)

    def test_a_failed_restore_names_the_files(self):
        root, _ = self._failing_tree()
        denied = mock.patch.object(Path, "write_bytes", side_effect=PermissionError("denied"))
        with (denied, mock.patch.object(Path, "rename", side_effect=PermissionError("denied")),
              self.assertRaisesRegex(ValueError, "half done.*config/eur/arm9/symbols.txt")):
            cascade_rename("func_02001234", "Task_Run", "eur")

    def test_updates_the_baseline_lines(self):
        def line(region: str, unit: str, target: str) -> str:
            return f"{region}\t{unit}\tmissing-reloc\t.text+0x0 original ABS32 {target}+0x0 built none\n"

        old, new = "func_02001234", "Task_Run"
        head = "# a comment\n# format: 2\n"
        root = self._cascade_tree({
            "src/main/func_02001234.c": "void func_02001234(void) {}\n",
            "tools/reference_baseline.txt": head
            + line("eur", "src/main/a.c", old) + line("eur", "src/main/b.c", f"{old}_alias")
            + line("eur", f"src/main/{old}.c", "data_1") + line("usa", "src/usa/main/a.c", old),
            "tools/fake_match_baseline.txt": head
            + f"volatile-local\tsrc/main/{old}.c\t1\tvolatile int x;\n"
            + f"volatile-local\tsrc/main/z.c\t1\tvolatile int x = {old}();\n",
        })
        before = self._contents(root)
        messages = cascade_rename(old, new, "eur", dry=True)
        self.assertIn("quotes source", messages[0])
        self.assertIn("baseline_lines=3", messages[-1])
        self.assertEqual(self._contents(root), before)

        self.assertIn("3 baseline line(s)", cascade_rename(old, new, "eur")[-1])
        self.assertEqual(
            (root / "tools/reference_baseline.txt").read_bytes().decode(),
            head + line("eur", f"src/main/{new}.c", "data_1") + line("eur", "src/main/a.c", new)
            + line("eur", "src/main/b.c", f"{old}_alias") + line("usa", "src/usa/main/a.c", old))
        self.assertEqual(
            (root / "tools/fake_match_baseline.txt").read_bytes().decode(),
            head + f"volatile-local\tsrc/main/{new}.c\t1\tvolatile int x;\n"
            + f"volatile-local\tsrc/main/z.c\t1\tvolatile int x = {old}();\n")

    def test_warns_about_a_second_name_at_the_address(self):
        old = "func_02001234"
        symbols = f"{old} kind:bss addr:0x02001234\n{old}_alias kind:bss addr:0x02001234\n"
        line = f"eur\tsrc/main/a.c\twrong-target\t.text+0x0 original ABS32 {old}+0x0 built ABS32 {old}_alias+0x0"
        self._cascade_tree({"config/eur/arm9/symbols.txt": symbols,
                            "tools/reference_baseline.txt": f"# format: 2\n{line}\n"})
        messages = cascade_rename(old, "Task_state", "eur")
        self.assertEqual(len(messages), 2)
        self.assertIn(f"'{old}' and '{old}_alias' are names of one address", messages[0])

    def test_warns_about_alias_lines(self):
        self._cascade_tree({"tools/cross_region_aliases.json": '[{"name": "func_02001234"}]'})
        messages = cascade_rename("func_02001234", "Task_Run", "eur")
        self.assertEqual(len(messages), 2)
        self.assertIn("cross_region_aliases", messages[0])

    def test_writes_lf_and_keeps_other_bytes(self):
        root = self._cascade_tree({
            "src/main/func_02001234.c": "/* \u2014 \u30c6 */\nvoid func_02001234(void) {}\n",
            "config/eur/arm9/delinks.txt": "src/main/func_02001234.c:\n    complete\n",
            "config/eur/proven_objects.txt": "main\tx\tfunc_02001234\n",
        })
        cascade_rename("func_02001234", "Task_Run", "eur")
        for name, content in self._contents(root).items():
            self.assertNotIn(b"\r", content, name)
        self.assertEqual(
            (root / "src/main/Task_Run.c").read_bytes(),
            "/* \u2014 \u30c6 */\nvoid Task_Run(void) {}\n".encode())

    def _batch_tree(self) -> Path:
        rows = "".join(
            f"func_0200{n}000 kind:function(arm,size=0x20) addr:0x0200{n}000\n" for n in (1, 2, 3))
        return self._cascade_tree({
            "config/eur/arm9/symbols.txt": rows,
            "config/eur/arm9/delinks.txt":
                "src/main/func_02001000.c:\nsrc/main/func_02002000.legacy.c:\n",
            "src/main/func_02001000.c":
                "void func_02001000(void) { func_02002000(); func_02003000(); }\n",
            "src/main/func_02002000.legacy.c": "void func_02002000(void) {}\n",
            "tools/corpus/matched-pairs-eur.jsonl":
                '{"name":"func_02001000","c_path":"src/main/func_02001000.c"}\n',
        })

    def test_batch_renames_all_at_once(self):
        root = self._batch_tree()
        messages = cascade_rename_many(
            {"func_02001000": "OS_Init", "func_02002000": "OS_InitArena"}, "eur")
        self.assertIn("Renamed 2 symbols", messages[0])
        self.assertEqual(
            (root / "src/main/OS_Init.c").read_text(),
            "void OS_Init(void) { OS_InitArena(); func_02003000(); }\n")
        self.assertTrue((root / "src/main/OS_InitArena.legacy.c").exists())
        self.assertEqual(
            (root / "config/eur/arm9/delinks.txt").read_text(),
            "src/main/OS_Init.c:\nsrc/main/OS_InitArena.legacy.c:\n")
        self.assertEqual(
            [line.split()[0] for line in
             (root / "config/eur/arm9/symbols.txt").read_text().splitlines()],
            ["OS_Init", "OS_InitArena", "func_02003000"])
        self.assertEqual(
            (root / "tools/corpus/matched-pairs-eur.jsonl").read_text(),
            '{"name":"OS_Init","c_path":"src/main/OS_Init.c"}\n')

    def test_batch_updates_the_baseline_lines(self):
        one, two = "data_02001000", "data_02001010"
        line = "eur\tsrc/main/a.c\twrong-target\t.text+0x0 original ABS32 {}+0x0 built ABS32 {}+0x4\n"
        root = self._cascade_tree({
            "config/eur/arm9/symbols.txt": "".join(
                f"{name} kind:data(any) addr:0x{address}\n" for name, address in (
                    (one, "02001000"), (two, "02001010"), (f"{two}_alias", "02001010"))),
            "tools/reference_baseline.txt": "# format: 2\n" + line.format(one, two),
        })
        names = {one: "Task_table", two: "Task_state", f"{two}_alias": "Task_state_alias"}
        messages = cascade_rename_many(names, "eur")
        self.assertEqual(
            (root / "tools/reference_baseline.txt").read_text(),
            "# format: 2\n" + line.format("Task_table", "Task_state"))
        self.assertIn("1 baseline line(s)", messages[-1])
        self.assertEqual(len(messages), 2)
        self.assertIn(f"'{two}' and '{two}_alias' are names of one address", messages[0])

    def test_one_bad_name_refuses_the_batch_and_all_are_listed(self):
        root = self._batch_tree()
        before = self._contents(root)
        with self.assertRaises(ValueError) as caught:
            cascade_rename_many({
                "func_02001000": "OS_Init", "func_02002000": "func_02003000",
                "func_02009000": "OS_Exit"}, "eur")
        self.assertIn("'func_02003000' already in use", str(caught.exception))
        self.assertIn("'func_02009000' not found", str(caught.exception))
        self.assertEqual(self._contents(root), before)

    def test_batch_refuses_file_names_that_differ_only_in_case(self):
        root = self._batch_tree()
        (root / "src/main/func_02002000.legacy.c").rename(root / "src/main/func_02002000.c")
        before = self._contents(root)
        with self.assertRaisesRegex(ValueError, "filename collision"):
            cascade_rename_many({"func_02001000": "OS_Run", "func_02002000": "OS_run"}, "eur")
        self.assertEqual(self._contents(root), before)

    def test_batch_file(self):
        root = self._batch_tree()
        path = root / "names.tsv"
        path.write_text("# comment\n\nfunc_02001000\tOS_Init\nfunc_02002000\tOS_Exit\n")
        self.assertEqual(
            read_batch(path), {"func_02001000": "OS_Init", "func_02002000": "OS_Exit"})
        for text, reason in (
            ("func_02001000\tOS_Init\nfunc_02001000\tOS_Exit\n", "renamed twice"),
            ("func_02001000\tOS_Init\nfunc_02002000\tOS_Init\n", "also the new name"),
            ("func_02001000 OS_Init\n", "line 1: not"),
            ("func_02001000\tOS Init\n", "line 1: not"),
            ("# nothing\n", "no renames"),
        ):
            with self.subTest(reason=reason):
                path.write_text(text)
                with self.assertRaisesRegex(ValueError, reason):
                    read_batch(path)

    def test_not_found(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = self._make_tree(Path(tmp), {
                "eur/arm9/symbols.txt":
                    "Entry kind:function(arm,size=0x4) addr:0x02000800\n",
            })
            self._patch_config_root(root)
            try:
                self.assertEqual(find_symbol("NotHere", None), [])
            finally:
                self._restore()

    def test_ambiguous_across_versions(self):
        # A symbol appearing in both eur/ and usa/ — the tool refuses
        # to edit in that case.
        with tempfile.TemporaryDirectory() as tmp:
            root = self._make_tree(Path(tmp), {
                "eur/arm9/symbols.txt":
                    "Entry kind:function(arm,size=0x4) addr:0x02000800\n",
                "usa/arm9/symbols.txt":
                    "Entry kind:function(arm,size=0x4) addr:0x02000800\n",
            })
            self._patch_config_root(root)
            try:
                hits = find_symbol("Entry", version_filter=None)
                self.assertEqual(len(hits), 2)
            finally:
                self._restore()

    def test_version_filter_narrows(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = self._make_tree(Path(tmp), {
                "eur/arm9/symbols.txt":
                    "Entry kind:function(arm,size=0x4) addr:0x02000800\n",
                "usa/arm9/symbols.txt":
                    "Entry kind:function(arm,size=0x4) addr:0x02000800\n",
            })
            self._patch_config_root(root)
            try:
                hits = find_symbol("Entry", version_filter="eur")
                self.assertEqual(len(hits), 1)
                self.assertIn("eur", str(hits[0][0]))
            finally:
                self._restore()

    def test_comments_and_blanks_skipped(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = self._make_tree(Path(tmp), {
                "eur/arm9/symbols.txt":
                    "# leading comment\n"
                    "\n"
                    "Entry kind:function(arm,size=0x4) addr:0x02000800\n",
            })
            self._patch_config_root(root)
            try:
                hits = find_symbol("Entry", None)
                self.assertEqual(len(hits), 1)
                self.assertEqual(hits[0][1], 3)  # line 3 (1-indexed)
            finally:
                self._restore()

    def test_only_matches_first_token(self):
        # 'main' must not match inside 'module:main' on a reloc line
        # (though relocs.txt isn't scanned — but belt-and-braces).
        with tempfile.TemporaryDirectory() as tmp:
            root = self._make_tree(Path(tmp), {
                "eur/arm9/symbols.txt":
                    "NotMain kind:function(arm,size=0x4) addr:0x02000800\n",
            })
            self._patch_config_root(root)
            try:
                # The literal first token is 'NotMain' — searching for
                # 'Main' (a substring) must miss.
                self.assertEqual(find_symbol("Main", None), [])
            finally:
                self._restore()


if __name__ == "__main__":
    unittest.main()
