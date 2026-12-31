"""What the tests of region_sync.py and check_references.py share: made-up regions and ARM objects."""

from __future__ import annotations

import struct
import sys
from pathlib import Path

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
    out.sections = {"main": {".text": (BASE, at), ".data": (at, 0x02400000)}}
    out.units = units or {}
    return out


def code(seed: int, words: int = 2) -> bytes:
    return struct.pack(f"<{words}I", *(seed + i for i in range(words)))


def mapped(eur: rs.Region, other: rs.Region) -> rs.Names:
    return rs.Names(eur, other, rs.map_addresses(eur, other)[0])


def small_elf(text: bytes, name: str, target: str | tuple[str, int] | None, section: str = ".text",
              second: tuple[str, int] | None = None, private=False) -> bytes:
    """A made-up ARM object with one or two definitions and an optional R_ARM_ABS32 at +4."""
    other, addend = (target or "", 0) if not isinstance(target, tuple) else target
    names = f"\0{name}\0{other}\0".encode()
    function = section == ".text"
    size = second[1] if second else len(text)
    info = 0x12 if function else 0x01 if private else 0x11
    symbols = bytes(16) + struct.pack("<IIIBBH", 1, 0, size, info, 0, 1)
    symbols += struct.pack("<IIIBBH", len(name) + 2, 0, 0, 0x10, 0, 0)
    if second:
        symbols += struct.pack("<IIIBBH", len(names), size, len(text) - size, 0x11, 0, 1)
        names += second[0].encode() + b"\0"
    relocs = struct.pack("<IIi", 4, 2 << 8 | 2, addend) if target else b""
    titles = f"\0{section}\0.symtab\0.strtab\0.rela{section}\0".encode()
    symtab = len(section) + 2
    # name, type, flags, content, link, info, align, entry size
    rows = [(1, 1, 6 if function else 2, text, 0, 0, 4, 0), (symtab, 2, 0, symbols, 3, 1, 4, 16),
            (symtab + 8, 3, 0, names, 0, 0, 1, 0), (symtab + 16, 4, 0, relocs, 2, 1, 4, 12),
            (symtab + 8, 3, 0, titles, 0, 0, 1, 0)]
    return pack_elf(rows)


def start_up_elf(file: str, pointer: str = "", info=(2, 1), at: int = 0, draw: bytes = bytes(8),
                 init: bytes = bytes(8)) -> bytes:
    """What the compiler makes of a C++ file: Draw, the start-up function and its pointer, both named after the file.

    `pointer` gives the second another file, `info` holds the kinds and bindings, `at` shifts both within their sections."""
    first, second = f"__sinit_{file}", f".p__sinit_{pointer or file}"
    names, titles = f"\0Draw\0{first}\0{second}\0", "\0.text\0.init\0.ctor\0.rela.ctor\0.symtab\0.strtab\0"
    symbols = bytes(16) + b"".join(
        struct.pack("<IIIBBH", names.index(f"\0{name}\0") + 1, value, size, kind, 0, section)
        for name, value, size, kind, section in ((first, at, 8, info[0], 2), (second, at, 4, info[1], 3), ("Draw", 0, 8, 0x12, 1)))
    rows = [(".text", 1, 6, draw, 0, 0, 4, 0), (".init", 1, 6, init, 0, 0, 4, 0), (".ctor", 1, 2, bytes(4), 0, 0, 4, 0),
            (".rela.ctor", 4, 0, struct.pack("<IIi", 0, 1 << 8 | 2, -at), 5, 3, 4, 12),
            (".symtab", 2, 0, symbols, 6, 3, 4, 16), (".strtab", 3, 0, names.encode(), 0, 0, 1, 0),
            (".strtab", 3, 0, titles.encode(), 0, 0, 1, 0)]
    return pack_elf([(titles.index(f"\0{title}\0") + 1, *rest) for title, *rest in rows])


def pack_elf(rows: list[tuple]) -> bytes:
    """An ARM object with these sections; the last one holds their names."""
    body, headers = b"", bytes(40)
    for title, kind, flags, content, link, info, align, entry in rows:
        body += bytes(-len(body) % 4)
        headers += struct.pack("<10I", title, kind, flags, 0, 52 + len(body), len(content), link, info, align, entry)
        body += content
    body += bytes(-len(body) % 4)
    return (b"\x7fELF\1\1\1" + bytes(9) + struct.pack("<HHIIIIIHHHHHH", 1, 40, 1, 0, 0, 52 + len(body), 0, 52, 0, 0,
                                                       40, len(rows) + 1, len(rows)) + body + headers)
