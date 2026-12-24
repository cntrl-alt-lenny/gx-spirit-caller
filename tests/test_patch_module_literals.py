"""Unit tests for tools/patch_module_literals.py (brief 134
companion tool — generic post-link load-literal rewriter).

Used to un-shift the 10 cascade-affected load-literal pointers
in EUR ARM9 main after the ov004 veneer patcher splices ov004.
A regression here would re-FAIL main on EUR.

Pinned behaviour:

- Per-reloc `kind:load` filter (skips arm_call / thumb_call)
- Writes `to_va` at file offset `from_va - base_va`
- No-op when current value already matches
- Out-of-range relocs silently skipped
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

_TOOLS = Path(__file__).resolve().parent.parent / "tools"
sys.path.insert(0, str(_TOOLS))

from patch_module_literals import (  # noqa: E402
    _load_load_relocs,
    main,
    patch_literals,
)


class TestPatchLiterals(unittest.TestCase):

    def test_rewrites_shifted_pointer(self) -> None:
        # main base 0x02000000, reloc from VA 0x02000010 → 0x0220b500
        # Current binary has shifted value 0x0220b900 — patch
        # rewrites to 0x0220b500.
        data = bytearray(0x100)
        struct.pack_into("<I", data, 0x10, 0x0220b900)
        relocs = [(0x02000010, 0x0220b500)]
        patched, n = patch_literals(data, relocs, base_va=0x02000000)
        self.assertEqual(n, 1)
        self.assertEqual(
            struct.unpack_from("<I", patched, 0x10)[0], 0x0220b500,
        )

    def test_idempotent_when_correct(self) -> None:
        data = bytearray(0x100)
        struct.pack_into("<I", data, 0x10, 0x0220b500)
        relocs = [(0x02000010, 0x0220b500)]
        patched, n = patch_literals(data, relocs, base_va=0x02000000)
        self.assertEqual(n, 0)
        self.assertEqual(
            struct.unpack_from("<I", patched, 0x10)[0], 0x0220b500,
        )

    def test_out_of_range_reloc_skipped(self) -> None:
        data = bytearray(0x100)
        # Reloc points past end of binary — should silently skip.
        relocs = [(0x02001000, 0x0220b500)]
        patched, n = patch_literals(data, relocs, base_va=0x02000000)
        self.assertEqual(n, 0)

    def test_handles_multiple_relocs(self) -> None:
        data = bytearray(0x100)
        struct.pack_into("<I", data, 0x10, 0xdead0000)
        struct.pack_into("<I", data, 0x20, 0xbeef0000)
        struct.pack_into("<I", data, 0x30, 0xcafe0000)
        relocs = [
            (0x02000010, 0x11111111),
            (0x02000020, 0x22222222),
            (0x02000030, 0x33333333),
        ]
        patched, n = patch_literals(data, relocs, base_va=0x02000000)
        self.assertEqual(n, 3)
        self.assertEqual(
            struct.unpack_from("<I", patched, 0x10)[0], 0x11111111,
        )
        self.assertEqual(
            struct.unpack_from("<I", patched, 0x20)[0], 0x22222222,
        )
        self.assertEqual(
            struct.unpack_from("<I", patched, 0x30)[0], 0x33333333,
        )


class TestLoadLoadRelocs(unittest.TestCase):

    def test_filters_to_load_kind_only(self) -> None:
        body = (
            "from:0x02000010 kind:load to:0x0220b500 module:overlay(4)\n"
            "from:0x02000020 kind:arm_call to:0x021d8640 module:overlay(4)\n"
            "from:0x02000030 kind:load to:0x021c9d60 module:overlay(4)\n"
            "from:0x02000040 kind:thumb_call to:0x021d4000 module:overlay(4)\n"
            "\n"
            "# comments and blank lines ignored\n"
        )
        with tempfile.NamedTemporaryFile(
            mode="w", suffix=".txt", delete=False,
        ) as f:
            f.write(body)
            path = Path(f.name)
        try:
            relocs = _load_load_relocs(path)
            self.assertEqual(len(relocs), 2)
            self.assertEqual(relocs[0], (0x02000010, 0x0220b500))
            self.assertEqual(relocs[1], (0x02000030, 0x021c9d60))
        finally:
            path.unlink()

    def test_an_offset_is_part_of_the_address(self) -> None:
        line = "from:0x02000010 kind:load to:0x0220b500 add:{} module:overlay(4)\n"
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "relocs.txt"
            for add, address in (("-0x11", 0x0220b4ef), ("0x4", 0x0220b504)):
                path.write_text(line.format(add))
                self.assertEqual(_load_load_relocs(path), [(0x02000010, address)])
            for add in ("+0x11", "17", "0x1 add:0x2"):
                path.write_text(line.format(add))
                with self.assertRaisesRegex(ValueError, "add:"):
                    _load_load_relocs(path)
            binary = Path(folder) / "arm9.bin"
            binary.write_bytes(bytes(32))
            argv = ["x", "--binary", str(binary), "--relocs", str(path), "--base-va", "0x02000000"]
            with mock.patch.object(sys, "argv", argv), contextlib.redirect_stderr(io.StringIO()) as said:
                self.assertEqual(main(), 1)
            self.assertIn("add:", said.getvalue())
            self.assertEqual(binary.read_bytes(), bytes(32))


if __name__ == "__main__":
    unittest.main()
