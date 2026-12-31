"""
file_name_blocks.py — the blocks of file names in which "block + offset" may
stand for the label of one name.

The original stores some file names one after another without padding, and only
tables point at them. C can rebuild that as one struct, so a table reaches a
name as `block + offset` where dsd gave the name a label of its own.
`check_references.py` calls that `wrong-target`, and `proven_objects.py` cannot
list the block, because it wants a function that loads an address inside it.

`config/<region>/file_name_blocks.txt` lists these blocks, one per line: start
and end (the first address after the last name), separated by a tab, both in the
main module. The list only says where to look. Everything else is read from the
original: its image (`extract/<region>/arm9/arm9.bin`), `symbols.txt` and
`delinks.txt`.

A reference is accepted when all of this holds, and in no other case:
  * the original names a label without an addend, and the build names the symbol
    at the start of the block plus exactly the distance to that label;
  * the label lies inside the block, on the first byte of a text: that byte is
    not zero, and the byte before it is zero or outside the block;
  * the taker is data: it lies in the .data or .rodata of a file of the main
    module, in no function, and the original has the address of the label there.

A line is an error, and the check gives no verdict, when:
  * it is not two addresses, or the end is not after the start;
  * the range overlaps another one or leaves the .data section;
  * it does not lie in the .data of one C file;
  * a byte in it is neither printable ASCII nor zero;
  * it starts in the middle of a text, or its last byte is not zero.

`check_references.py` also fails on a block that no reference needs.

Plain Python 3.9+, stdlib only.
"""
from __future__ import annotations

import re
from bisect import bisect_right
from dataclasses import dataclass, field
from pathlib import Path

try:  # package import: ``from tools.file_name_blocks import ...``
    from .parsers import parse_delinks_file, parse_symbols_file
except ImportError:  # direct script import
    from parsers import parse_delinks_file, parse_symbols_file

FILE_NAME = "file_name_blocks.txt"
TAKER_SECTIONS = (".data", ".rodata")
_ADDRESS = re.compile(r"0x[0-9a-f]{8}")


class FileNameBlocksError(ValueError):
    pass


@dataclass(frozen=True)
class Block:
    start: int
    end: int

    def __str__(self) -> str:
        return f"0x{self.start:08x}-0x{self.end:08x}"


@dataclass
class FileNameBlocks:
    """The blocks of one region, with what the original says about them."""
    blocks: list[Block] = field(default_factory=list)
    base: int = 0                       # address of the first byte of the image
    image: bytes = b""
    labels: dict[str, int] = field(default_factory=dict)                    # data symbol -> address
    functions: list[tuple[int, int]] = field(default_factory=list)          # start, end; sorted
    sections: dict[tuple[str, str], tuple[int, int]] = field(default_factory=dict)  # file, section -> range

    def read(self, start: int, end: int) -> bytes:
        return self.image[start - self.base:end - self.base] if start >= self.base else b""

    def accepting(self, unit: str, section: str, offset: int, original: tuple[str, int],
                  built: tuple[str, int]) -> Block | None:
        """The block that makes `built` the name at `original` (symbol, addend each), or None."""
        label, addend = original
        address = self.labels.get(label)
        if address is None or addend != 0:
            return None
        base, distance = built
        for block in self.blocks:
            if (self.labels.get(base) == block.start and block.start + distance == address
                    and block.start <= address < block.end
                    and self._starts_a_text(address, block.start)
                    and self._pointer_in_data(unit, section, offset) == address):
                return block
        return None

    def _starts_a_text(self, address: int, first: int) -> bool:
        return (self.read(address, address + 1) != b"\0"
                and (address == first or self.read(address - 1, address) == b"\0"))

    def _pointer_in_data(self, unit: str, section: str, offset: int) -> int | None:
        """The word the original has at this place, if the place is data of the main module."""
        if section not in TAKER_SECTIONS or (unit, section) not in self.sections:
            return None
        start, end = self.sections[unit, section]
        taker = start + offset
        nearest = bisect_right(self.functions, (taker + 3, 0xFFFFFFFF)) - 1
        if taker + 4 > end or (nearest >= 0 and self.functions[nearest][1] > taker):
            return None
        return int.from_bytes(self.read(taker, taker + 4), "little")


def _range_error(found: FileNameBlocks, block: Block, data: tuple[int, int]) -> str:
    """Why the original does not have a block of texts there, or ""."""
    for other in found.blocks:
        if block.start < other.end and other.start < block.end:
            return f"overlaps {other}"
    if not data[0] <= block.start < block.end <= data[1]:
        return "leaves the .data section"
    owner = next((start for (file, section), (start, end) in found.sections.items()
                  if section == ".data" and file.endswith((".c", ".cpp"))
                  and start <= block.start and block.end <= end), None)
    if owner is None:
        return "does not lie in the .data of one C file"
    text = found.read(block.start, block.end)
    if len(text) != block.end - block.start:
        return "leaves the image of the original"
    for at, byte in enumerate(text, block.start):
        if byte and not 0x20 <= byte < 0x7F:
            return f"holds the byte 0x{byte:02x} at 0x{at:08x}, which is no text"
    if not found._starts_a_text(block.start, owner):
        return "does not start with a text"
    if text[-1]:
        return "ends in the middle of a text"
    return ""


def load(root: Path, region: str) -> FileNameBlocks:
    """Read and verify the list of one region; without a list there are no blocks."""
    config = root / "config" / region
    path = config / FILE_NAME
    lines = path.read_text(encoding="utf-8").splitlines() if path.is_file() else []
    rows = [(n, line.split("\t")) for n, line in enumerate(lines, 1) if line.strip() and not line.startswith("#")]
    if not rows:
        return FileNameBlocks()

    image = root / "extract" / region / "arm9" / "arm9.bin"
    try:
        base = re.search(r"^base_address: (\d+)", image.with_suffix(".yaml").read_text(encoding="utf-8"), re.M)
        content = image.read_bytes()
    except OSError as exc:
        raise FileNameBlocksError(f"no original image of {region}: {exc}") from exc
    if base is None:
        raise FileNameBlocksError(f"{image.with_suffix('.yaml').name} of {region} has no base_address")
    symbols = parse_symbols_file(config / "arm9" / "symbols.txt", "main")
    module_sections, units = parse_delinks_file(config / "arm9" / "delinks.txt")
    found = FileNameBlocks(
        base=int(base[1]), image=content,
        labels={s.name: s.addr for s in symbols if s.type == "data"},
        functions=sorted((s.addr, s.addr + max(s.size, 1)) for s in symbols if s.is_function),
        sections={(u["source"], name): (start, end) for u in units for name, start, end in u["sections"]})
    data = next(((start, end) for name, start, end in module_sections if name == ".data"), (0, 0))

    for number, fields in rows:
        where = f"config/{region}/{FILE_NAME}:{number}"
        if len(fields) != 2 or not all(map(_ADDRESS.fullmatch, fields)):
            raise FileNameBlocksError(f"{where}: expected start and end, each 0x and 8 lower-case digits, with one tab")
        block = Block(int(fields[0], 16), int(fields[1], 16))
        if block.end <= block.start:
            raise FileNameBlocksError(f"{where}: {block} ends at or before its start")
        if why := _range_error(found, block, data):
            raise FileNameBlocksError(f"{where}: {block} {why}")
        found.blocks.append(block)
    return found
