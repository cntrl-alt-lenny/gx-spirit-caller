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

A block is all the data of one C file, and nothing but file names. A line is an
error, and the check gives no verdict, when:
  * it is not two addresses, or the end is not after the start;
  * the range is listed twice or leaves the module's .data section;
  * it does not start where the .data of one `.c` file starts, or leaves it, or
    another file claims a part of that .data;
  * a function or code label touches that .data;
  * a text in it is no file name: letters, digits and underscores with an
    extension, after folders or not. So no two zeroes stand together;
  * it ends inside a text, or anything but zeroes follows it in the file.
So is a line of the main module's `symbols.txt` or `delinks.txt` that the strict
reader of `baseline_renames.py` does not know, because the parsers here would
skip it, and a section that the module or one file has twice.

A reference is accepted when all of this holds, and in no other case:
  * the original names a label without an addend, and the build names the symbol
    at the start of the block plus exactly the distance to that label, which is
    not zero. Each of the two names has one address in `symbols.txt`;
  * a name of the block starts at the label;
  * the taker is data: the whole word lies in the .data or .rodata of its file
    and of the main module, no code and no other file touches it, and the
    original has the address of the label there;
  * in the built object of the C file, the symbol is global, stands at the
    start of .data and is as long as the block or longer. That .data has all
    those bytes in the file, is loaded, and its alignment lets it start there.
    No object of that file or of the taker's, original or built, has code in the
    section (`check_references.py` reads the objects);
  * both names are symbols that another file defines, not sections.

`check_references.py` also fails on a block that no reference needs, and on one
that anything but data of the main module reaches in the original, also where the
build says the same. It knows a reference by the label's one address in
`symbols.txt`, so it does not see one through a label that stands there twice.

Plain Python 3.9+, stdlib only.
"""
from __future__ import annotations

import re
from collections import Counter
from dataclasses import dataclass, field
from pathlib import Path

try:  # package import: ``from tools.file_name_blocks import ...``
    from . import baseline_renames
    from .parsers import parse_delinks_file, parse_symbols_file
except ImportError:  # direct script import
    import baseline_renames
    from parsers import parse_delinks_file, parse_symbols_file

FILE_NAME = "file_name_blocks.txt"
DATA_KINDS = {".data": "data", ".rodata": "rodata"}
_ADDRESS = re.compile(r"0x[0-9a-f]{8}")
_MODULE_SECTION = re.compile(r"^ +(\.\w+) +start:0x([0-9a-f]+) end:0x([0-9a-f]+) kind:(\w+)", re.M)
_NAME = re.compile(rb"/?(?:\w+/)*\w+(?:\.\w+)+")

Range = tuple[int, int]


class FileNameBlocksError(ValueError):
    pass


@dataclass(frozen=True)
class Block:
    start: int
    end: int
    owner: str = field(default="", compare=False)                      # the C file whose .data it is
    names: frozenset[int] = field(default=frozenset(), compare=False)  # where each name starts

    def __str__(self) -> str:
        return f"0x{self.start:08x}-0x{self.end:08x}"


@dataclass
class FileNameBlocks:
    """The blocks of one region, with what the original says about them."""
    blocks: list[Block] = field(default_factory=list)
    base: int = 0                                                      # address of the first byte of the image
    image: bytes = b""
    labels: dict[str, int] = field(default_factory=dict)               # data symbol with one address -> address
    data: dict[str, Range] = field(default_factory=dict)               # the module's .data and .rodata
    code: list[Range] = field(default_factory=list)                    # code that touches them
    claims: list[tuple[str, str, Range]] = field(default_factory=list)  # file, section, range
    sections: dict[tuple[str, str], Range] = field(default_factory=dict)  # the same by file and section

    def read(self, start: int, end: int) -> bytes:
        return self.image[start - self.base:end - self.base] if start >= self.base else b""

    def accepting(self, unit: str, section: str, offset: int, original: tuple[str, int],
                  built: tuple[str, int]) -> Block | None:
        """The block that makes `built` the name at `original` (symbol, addend each), or None."""
        label, addend = original
        base, distance = built
        start, address = self.labels.get(base), self.labels.get(label)
        for block in self.blocks:
            if (block.start == start and address in block.names and addend == 0
                    and distance == address - start > 0
                    and self._pointer_in_data(unit, section, offset) == address):
                return block
        return None

    def table_word(self, unit: str, section: str, offset: int) -> int | None:
        """The address of this word, if it is data of the main module and no code touches it."""
        if section not in self.data or (unit, section) not in self.sections:
            return None
        word = self.sections[unit, section][0] + offset
        inside = all(start <= word and word + 4 <= end
                     for start, end in (self.data[section], self.sections[unit, section]))
        return word if inside and not _touching((word, word + 4), self.code) else None

    def _pointer_in_data(self, unit: str, section: str, offset: int) -> int | None:
        """What the original has at a table_word() that no other file claims."""
        word = self.table_word(unit, section, offset)
        if word is None or len(_touching((word, word + 4), [there for *_, there in self.claims])) != 1:
            return None
        return int.from_bytes(self.read(word, word + 4), "little")


def _touching(place: Range, ranges: list[Range]) -> list[Range]:
    return [(start, end) for start, end in ranges if start < place[1] and place[0] < end]


def _verified(found: FileNameBlocks, start: int, end: int) -> Block:
    """The block at this range; a ValueError says why the original does not have one there."""
    for other in found.blocks:
        if _touching((start, end), [(other.start, other.end)]):
            raise ValueError(f"overlaps {other}")
    first, last = found.data.get(".data", (0, 0))
    if not first <= start < end <= last:
        raise ValueError("leaves the .data section")
    owner, last = next(((file, there[1]) for file, section, there in found.claims
                        if section == ".data" and file.endswith(".c") and there[0] == start and end <= there[1]),
                       ("", end))
    if not owner or len(_touching((start, last), [there for *_, there in found.claims])) != 1:
        raise ValueError("is not all the .data of exactly one C file")
    if _touching((start, last), found.code):
        raise ValueError("shares its file with code")
    content = found.read(start, last)
    if len(content) != last - start:
        raise ValueError("leaves the image of the original")
    if content[end - start - 1]:
        raise ValueError("ends in the middle of a text")
    if any(content[end - start:]):
        raise ValueError(f"leaves out data of {owner}")
    names, at = set(), start
    for text in content[:end - start - 1].split(b"\0"):
        if not _NAME.fullmatch(text):
            raise ValueError(f"holds {text!r} at 0x{at:08x}, which is no file name")
        names.add(at)
        at += len(text) + 1
    return Block(start, end, owner, frozenset(names))


def load(root: Path, region: str) -> FileNameBlocks:
    """Read and verify the list of one region; without a list there are no blocks."""
    config = root / "config" / region
    path = config / FILE_NAME
    lines = path.read_text(encoding="utf-8").splitlines() if path.is_file() else []
    rows = [(n, line.split("\t")) for n, line in enumerate(lines, 1) if line.strip() and not line.startswith("#")]
    if not rows:
        return FileNameBlocks()

    image = root / "extract" / region / "arm9" / "arm9.bin"
    names, delinks = config / "arm9" / "symbols.txt", config / "arm9" / "delinks.txt"
    strict = baseline_renames.Region()
    try:
        strict.add_symbols("arm9", names.read_text(encoding="utf-8"), names.relative_to(root).as_posix())
        strict.add_units("arm9", delinks.read_text(encoding="utf-8"), delinks.relative_to(root).as_posix())
        base = re.search(r"^base_address: (\d+)", image.with_suffix(".yaml").read_text(encoding="utf-8"), re.M)
        content = image.read_bytes()
        module = [(name, (int(start, 16), int(end, 16)), kind) for name, start, end, kind
                  in _MODULE_SECTION.findall(delinks.read_text(encoding="utf-8"))]
    except OSError as exc:
        raise FileNameBlocksError(f"no original of {region}: {exc}") from exc
    except ValueError as exc:  # a line in no known form, or no text at all
        raise FileNameBlocksError(str(exc)) from exc
    if base is None:
        raise FileNameBlocksError(f"{image.with_suffix('.yaml').name} of {region} has no base_address")
    symbols = parse_symbols_file(names, "main")
    times = Counter(s.name for s in symbols)
    data = {name: there for name, there, kind in module if DATA_KINDS.get(name) == kind}
    code = [there for _name, there, kind in module if kind == "code"]
    code += [(s.addr, s.addr + max(s.size, 1)) for s in symbols if s.type in ("function", "label")]
    claims = [(u["source"], name, (start, end)) for u in parse_delinks_file(delinks)[1]
              for name, start, end in u["sections"]]
    placed = Counter([("the module", name) for name, *_ in module] + [claim[:2] for claim in claims])
    for (holder, section), count in placed.items():
        if count > 1:
            raise FileNameBlocksError(f"{delinks.relative_to(root).as_posix()}: {holder} has {section} twice")
    found = FileNameBlocks(
        base=int(base[1]), image=content, data=data, claims=claims,
        labels={s.name: s.addr for s in symbols if s.type == "data" and times[s.name] == 1},
        code=[there for there in code if _touching(there, list(data.values()))],
        sections={(file, section): there for file, section, there in claims})

    for number, fields in rows:
        where = f"config/{region}/{FILE_NAME}:{number}"
        if len(fields) != 2 or not all(map(_ADDRESS.fullmatch, fields)):
            raise FileNameBlocksError(f"{where}: expected start and end, each 0x and 8 lower-case digits, with one tab")
        start, end = (int(text, 16) for text in fields)
        if end <= start:
            raise FileNameBlocksError(f"{where}: {Block(start, end)} ends at or before its start")
        try:
            found.blocks.append(_verified(found, start, end))
        except ValueError as exc:
            raise FileNameBlocksError(f"{where}: {Block(start, end)} {exc}") from exc
    return found
