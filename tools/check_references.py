#!/usr/bin/env python3
"""
check_references.py — a match must reference the right things.

The ROM's SHA-1 proves the final bytes; it does not prove a function
references the right symbols. The linker resolves a relocation to an address,
so two different sources can link to the same bytes:

  * the original loads a symbol's address (dsd records `R_ARM_ABS32` against
    `data_027e0000`), but the C writes the raw number `0x027e0000`;
  * the original calls or loads one symbol and the C names another at the
    same address (an alias), or the same symbol at a different offset.

This check compares relocation tables. For every unit in a region's
`delinks.txt` whose source was built, it reads the original object dsd
delinked (`build/<ver>/delinks/<source>.o`) and the object the compiler or
assembler produced from the source (`build/<ver>/<source>.o`), and compares
each allocated section's relocations at each offset:

  missing-reloc     the original has a relocation, the build has none (a raw
                    number stands where the original referenced a symbol)
  extra-reloc       the build has a relocation the original does not
  wrong-target      both relocate the offset, to a different symbol, offset
                    or relocation type

A relocation's target is the symbol's name when it is undefined in the unit
(an external reference) and `<section>+<offset>` when it is defined in the
unit, so a local label and a section symbol that land on the same place
compare equal. Debug sections are ignored.

One spelling is accepted beyond that. dsd names every address a pool word
loads, so it splits one large object into a base symbol and inner labels, while
C with a struct says `base + offset`. For the objects listed with evidence in
`config/<region>/proven_objects.txt` (`tools/proven_objects.py` has the format and
its checks), a built `base + offset` equals the original's inner label at that
same address. The same spelling is accepted from a table to the first letter of a
file name in the blocks of packed file names that
`config/<region>/file_name_blocks.txt` lists (`tools/file_name_blocks.py` has the
rule, which reads the original's own bytes). Every other wrong-target is unchanged,
a listed object or block that no reference needs is a failure, and `--list` prints
each reference accepted so.

The owner allowed another exception. Three functions load the sizes of two stacks from
their pool and calculate with them at run time, which the compiler never does with a
number it knows. Their C takes the address of a constant that the link script defines
(`LINK_CONSTANTS` in `tools/patch_lcf_arm9_align.py`). Such an extra-reloc is accepted
only at the five pool words in `LINK_CONSTANT_SITES`, for the undefined symbol listed
there, only where the original's word is its value, and only when the region's link
script (`build/<region>/arm9.lcf`) gives the names those values. Each place counts once per
region, and only in a unit of the main module. `--list` prints each one.

The compiler calls the start-up function of a C++ file and its pointer after the file:
`__sinit_x.cpp` and `.p__sinit_x.cpp`. If symbols.txt has such a name inside a unit, the built
object must have it as a local symbol of the same kind at the same place. Otherwise the check
fails (`START-UP`), and no baseline can hold that. A placeholder such as `__sinit_ov002_022ca800`
names no file and is not checked, nor is a name that lies in no unit.

An object whose relocations overlap, share an offset or leave their section is
unreadable: no compiler makes one, and a second relocation would hide the first.
Input is missing, too, when a region registers no unit, when a module has a
`symbols.txt` but no `delinks.txt`, or when a unit's source is gone, although old objects
of it may still be there. Not checked: whether an object is older than its source. The
gate builds first.

Existing differences are listed in `tools/reference_baseline.txt`, ONE LINE PER
DIFFERENCE (format 2, `tools/baseline_file.py`): `region<TAB>unit<TAB>kind<TAB>detail`,
the detail naming the section offset and both relocations. The check fails on a
difference that is not listed and on a listed one that is gone, so fixing one
reference and breaking another in the same unit fails twice. A baseline can only
shrink: `--prune-baseline` deletes stale lines and adds nothing, and
`tools/check_baseline_growth.py` fails CI on any added line. Neither baseline
command runs while a proven object or block is unused, a block has another reader than
tables or a start-up name is wrong. It needs a built tree: run it after `ninja` (the gate
builds every region) for each region you built.

Usage:
    python tools/check_references.py --version eur [--version usa ...]
    python tools/check_references.py --version eur --list
    python tools/check_references.py --version eur --prune-baseline

Exit codes: 0 clean against the baseline, 1 new or stale differences, a wrong start-up
name, an unused proven object or block, or a block that not only tables reach, 2 missing
inputs (no build for the region, no full list of units, a source or an object missing, or
no link script where a link constant needs it) or an invalid list of proven objects or blocks.
"""
from __future__ import annotations

import argparse
import re
import struct
import sys
from collections import Counter
from dataclasses import dataclass, field
from itertools import pairwise
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import baseline_file  # noqa: E402
import file_name_blocks  # noqa: E402
import proven_objects  # noqa: E402
from patch_lcf_arm9_align import LINK_CONSTANTS, LinkScriptError, define_link_constants  # noqa: E402
from progress import parse_delinks_file  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
BASELINE = Path("tools") / "reference_baseline.txt"
REGIONS = ("eur", "usa", "jpn")
HEADER = [
    "# Reference-check baseline: relocation differences on main that CI tolerates, one per line.",
    "# region<TAB>unit<TAB>kind<TAB>detail. It may only shrink: `--prune-baseline` removes stale",
    "# lines, and tools/check_baseline_growth.py fails CI on any added line.",
]
KINDS = ("missing-reloc", "extra-reloc", "wrong-target")
SOURCE_SUFFIXES = (".c", ".cpp", ".s")

# The owner's exception, see above: function, offset of the pool word in it, name.
# Nothing may be added without the owner's word.
LINK_CONSTANT_SITES = frozenset({
    ("OS_InitThread", 0x124, "GAME_MAIN_STACK_SIZE"),
    ("OS_InitThread", 0x138, "GAME_IRQ_STACK_SIZE"),
    ("Os_GetInitialArenaHigh", 0x11c, "GAME_MAIN_STACK_SIZE"),
    ("Os_GetInitialArenaHigh", 0x120, "GAME_IRQ_STACK_SIZE"),
    ("OS_SetIrqStackChecker", 0x30, "GAME_IRQ_STACK_SIZE"),
})

SHT_PROGBITS, SHT_SYMTAB, SHT_RELA, SHT_REL = 1, 2, 4, 9
SHF_ALLOC, SHF_EXECINSTR = 0x2, 0x4
STT_OBJECT, STT_FUNC, STB_GLOBAL = 1, 2, 1
SHN_UNDEF, SHN_ABS = 0, 0xFFF1
R_ARM_ABS32 = 2
START_UP_NAME = re.compile(r"(?:\.p)?__sinit_.+\.\w+")  # after a file, see above; a placeholder has no extension
RELOC_WIDTHS = {5: 2, 8: 1} # ABS16 and ABS8; every other type counts as four bytes
RELOC_NAMES = {1: "PC24", 2: "ABS32", 10: "THM_CALL", 28: "CALL", 29: "JUMP24", 30: "THM_JUMP24"}


class ElfError(ValueError):
    pass


@dataclass(frozen=True)
class Reloc:
    type: int
    target: str
    addend: int
    external: bool = False  # the target is an undefined symbol, not a section of this unit

    def describe(self) -> str:
        sign = "+" if self.addend >= 0 else "-"
        kind = RELOC_NAMES.get(self.type, str(self.type))
        return f"{kind} {self.target}{sign}0x{abs(self.addend):x}"


@dataclass(frozen=True)
class Difference:
    region: str
    unit: str
    kind: str
    section: str
    offset: int
    function: str
    original: Reloc | None
    built: Reloc | None
    in_code: bool                   # the section has code in one of the two objects
    link_constant: bool = False  # the owner's exception covers it

    def key(self) -> tuple[str, ...]:
        """The baseline entry for this one difference (no function name: it is context)."""
        orig = self.original.describe() if self.original else "none"
        built = self.built.describe() if self.built else "none"
        return (self.region, self.unit, self.kind,
                f"{self.section}+0x{self.offset:x} original {orig} built {built}")

    def describe(self) -> str:
        where = f"{self.section}+0x{self.offset:x}" + (f" in {self.function}" if self.function else "")
        orig = self.original.describe() if self.original else "no relocation"
        built = self.built.describe() if self.built else "no relocation"
        return f"[{self.region}] {self.unit}: {self.kind} at {where}: original {orig}, built {built}"


@dataclass
class ObjectRelocs:
    relocs: dict[str, dict[int, Reloc]]         # section name -> offset -> reloc
    functions: dict[str, list[tuple[int, int, str]]]  # section name -> (start, end, name)
    contents: dict[str, list[tuple[int, bytes]]]      # section name -> (start, bytes)
    code: set[str]                              # sections that are executable or hold a function
    defined: dict[str, tuple[str, int, int]]    # global symbol -> section name, offset, size
    extent: dict[str, tuple[int, int]]          # section name -> length, alignment
    executable: set[str]                        # names of which every section is executable
    start_up: dict[str, tuple[str, int, int]] = field(default_factory=dict)  # name -> section, offset, kind and binding


def read_object(path: Path) -> ObjectRelocs:
    """Parse the allocated-section relocations of a 32-bit little-endian ELF."""
    buf = path.read_bytes()
    if buf[:4] != b"\x7fELF" or buf[4] != 1 or buf[5] != 1:
        raise ElfError(f"{path}: not a 32-bit little-endian ELF")
    e_shoff, = struct.unpack_from("<I", buf, 0x20)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", buf, 0x2E)
    sections = []
    for i in range(e_shnum):
        sections.append(struct.unpack_from("<IIIIIIIIII", buf, e_shoff + i * e_shentsize))

    def strtab(index: int) -> bytes:
        s = sections[index]
        return buf[s[4]:s[4] + s[5]]

    def cstr(table: bytes, offset: int) -> str:
        end = table.find(b"\0", offset)
        return table[offset:end if end >= 0 else None].decode("utf-8", "replace")

    shstr = strtab(e_shstrndx)
    names = [cstr(shstr, s[0]) for s in sections]

    # mwcc emits one `.text` per function; dsd's object has a single one. Lay
    # same-named sections end to end, as the linker does, so that an offset
    # means the same place in both.
    placed: list[int] = []
    contents: dict[str, list[tuple[int, bytes]]] = {}
    extent: dict[str, tuple[int, int]] = {}
    for name, s in zip(names, sections, strict=True):
        align = max(s[8], 1)
        end, widest = extent.get(name, (0, 1))
        start = (end + align - 1) // align * align
        placed.append(start)
        extent[name] = (start + s[5], max(widest, align))
        if s[1] == SHT_PROGBITS and s[2] & SHF_ALLOC:
            contents.setdefault(name, []).append((start, buf[s[4]:s[4] + s[5]]))

    symbols: list[tuple[str, int, int, int, int]] = []  # name, value, size, info, shndx
    for s in sections:
        if s[1] == SHT_SYMTAB:
            table = strtab(s[6])
            for off in range(s[4], s[4] + s[5], 16):
                st_name, st_value, st_size, st_info, _other, st_shndx = struct.unpack_from(
                    "<IIIBBH", buf, off)
                symbols.append((cstr(table, st_name), st_value, st_size, st_info, st_shndx))
            break

    functions: dict[str, list[tuple[int, int, str]]] = {}
    code = {name for name, s in zip(names, sections, strict=True) if s[2] & SHF_EXECINSTR}
    defined: dict[str, tuple[str, int, int]] = {}
    start_up: dict[str, tuple[str, int, int]] = {}
    for name, value, size, info, shndx in symbols:
        if not 0 < shndx < len(sections):
            continue
        start = placed[shndx] + value
        if START_UP_NAME.fullmatch(name):
            start_up[name] = (names[shndx], start, info)
        if info >> 4 == STB_GLOBAL:
            defined[name] = (names[shndx], start, size)
        if info & 0xF == STT_FUNC:
            code.add(names[shndx])
            if size:
                functions.setdefault(names[shndx], []).append((start, start + size, name))

    relocs: dict[str, dict[int, Reloc]] = {}
    sites: dict[int, list[tuple[int, int]]] = {}  # section index -> (start, end)
    for s in sections:
        if s[1] not in (SHT_REL, SHT_RELA):
            continue
        target_index = s[7]
        if not (0 < target_index < len(sections)) or not sections[target_index][2] & SHF_ALLOC:
            continue  # debug and other non-loaded sections
        target_name = names[target_index]
        target_sec = sections[target_index]
        entsize = 12 if s[1] == SHT_RELA else 8
        table = relocs.setdefault(target_name, {})
        for off in range(s[4], s[4] + s[5], entsize):
            if s[1] == SHT_RELA:
                r_offset, r_info, r_addend = struct.unpack_from("<IIi", buf, off)
            else:
                r_offset, r_info = struct.unpack_from("<II", buf, off)
                r_addend = 0
                if r_info & 0xFF == R_ARM_ABS32:
                    r_addend, = struct.unpack_from("<i", buf, target_sec[4] + r_offset)
            sym_index, r_type = r_info >> 8, r_info & 0xFF
            name, value, _size, info, shndx = symbols[sym_index]
            if shndx == SHN_UNDEF:
                target, addend = name, r_addend
            elif shndx == SHN_ABS:
                target, addend = "*ABS*", value + r_addend
            else:
                # Defined in this unit: compare on the place it names, since a
                # local label, a section symbol and a named symbol may all
                # denote it.
                target, addend = names[shndx], placed[shndx] + value + r_addend
            table[placed[target_index] + r_offset] = Reloc(r_type, target, addend, shndx == SHN_UNDEF)
            sites.setdefault(target_index, []).append((r_offset, r_offset + RELOC_WIDTHS.get(r_type, 4)))
    for index, spans in sites.items():
        if any(end > start for (_, end), (start, _) in pairwise([*sorted(spans), (sections[index][5], 0)])):
            raise ElfError(f"{path}: relocations in {names[index]} overlap or leave the section")
    executable = code - {name for name, s in zip(names, sections, strict=True) if not s[2] & SHF_EXECINSTR}
    return ObjectRelocs(relocs, functions, contents, code, defined, extent, executable, start_up)


def wrong_start_up_names(claimed: dict[str, tuple[str, int, int]], built: ObjectRelocs) -> list[str]:
    """The names after a C++ file that the compiler did not give there: as a local symbol, of that kind, at that place."""
    return [f"the compiler gives no start-up name {name} at {section}+0x{at:x}"
            for name, (section, at, info) in sorted(claimed.items())
            if info >> 4 or built.start_up.get(name) != (section, at, info)]


def _function_at(obj: ObjectRelocs, section: str, offset: int) -> str:
    for start, end, name in obj.functions.get(section, ()):
        if start <= offset < end:
            return name
    return ""


def _word_at(obj: ObjectRelocs, section: str, offset: int) -> int | None:
    for start, data in obj.contents.get(section, ()):
        if start <= offset and offset + 4 <= start + len(data):
            return struct.unpack_from("<I", data, offset - start)[0]
    return None


def is_link_constant(original: ObjectRelocs, built: ObjectRelocs, section: str, offset: int) -> bool:
    """Whether the build names a link constant at a listed place, where the original has its value."""
    b = built.relocs[section][offset]
    if section != ".text" or b.type != R_ARM_ABS32 or b.addend or not b.external:
        return False
    places = []
    for obj in (original, built):
        # The section's own alignment tells nothing: the build sets it to 2 for every .text.
        if section not in obj.executable or offset % 4:
            return False
        # Each function with a byte of the word: its name, the word's place in it, if it has all four.
        places.append({(name, offset - start, start <= offset <= end - 4)
                       for start, end, name in obj.functions.get(section, ())
                       if start < offset + 4 and offset < end})
    listed = [{(name, place, True)} for name, place, target in LINK_CONSTANT_SITES if target == b.target]
    return (places[0] == places[1] and places[0] in listed
            and _word_at(original, section, offset) == LINK_CONSTANTS[b.target])


def script_defines_constants(root: Path, region: str) -> bool:
    """Whether the region's link script has the names as the build writes them: once, with those values."""
    text = (root / "build" / region / "arm9.lcf").read_text(encoding="utf-8")
    try:
        return not define_link_constants(text)[1]
    except LinkScriptError:
        return False


def compare_objects(region: str, unit: str, original: ObjectRelocs,
                    built: ObjectRelocs) -> list[Difference]:
    diffs: list[Difference] = []
    for section in sorted(set(original.relocs) | set(built.relocs)):
        orig = original.relocs.get(section, {})
        new = built.relocs.get(section, {})
        for offset in sorted(set(orig) | set(new)):
            a, b = orig.get(offset), new.get(offset)
            if a == b:
                continue
            kind = "missing-reloc" if b is None else "extra-reloc" if a is None else "wrong-target"
            diffs.append(Difference(region, unit, kind, section, offset,
                                    _function_at(original, section, offset), a, b,
                                    section in original.code | built.code,
                                    a is None and is_link_constant(original, built, section, offset)))
    return diffs


def accepted_by(diff: Difference, objects: list[proven_objects.ProvenObject],
                ) -> proven_objects.ProvenObject | None:
    """The listed object that makes both sides of `diff` one address, or None."""
    a, b = diff.original, diff.built
    if a is None or b is None or a.type != R_ARM_ABS32 or b.type != R_ARM_ABS32:
        return None
    if not (a.external and b.external):
        return None  # a section with the name of a listed object
    for obj in objects:
        if obj.accepts(a.target, a.addend, b.target, b.addend):
            return obj
    return None


def names_of_block(built: ObjectRelocs, block: file_name_blocks.Block) -> set[str]:
    """The global symbols of a built C file that are the whole block: each starts the .data and is as long
    as the block or longer, in one section of loaded bytes that has no code and can start there."""
    length, (_, alignment) = block.end - block.start, built.extent.get(".data", (0, 1))
    loaded = any(start == 0 and len(data) >= length for start, data in built.contents.get(".data", ()))
    if ".data" in built.code or not loaded or block.start % alignment:
        return set()
    return {name for name, (section, start, size) in built.defined.items()
            if (section, start) == (".data", 0) and size >= length}


def block_symbols(build: Path, block: file_name_blocks.Block) -> set[str]:
    """names_of_block() for the built C file of a block; nothing if the original has code there."""
    unit = Path(block.owner).with_suffix(".o")
    original, built = read_object(build / "delinks" / unit), read_object(build / unit)
    return set() if ".data" in original.code else names_of_block(built, block)


def block_of(diff: Difference, names: file_name_blocks.FileNameBlocks,
             symbols: dict[file_name_blocks.Block, set[str]]) -> file_name_blocks.Block | None:
    """The block of file names in which both sides of `diff` are one name, or None."""
    a, b = diff.original, diff.built
    if diff.in_code or a is None or b is None or a.type != R_ARM_ABS32 or b.type != R_ARM_ABS32:
        return None
    if not (a.external and b.external):
        return None  # a section with the name of the block
    block = names.accepting(diff.unit, diff.section, diff.offset, (a.target, a.addend), (b.target, b.addend))
    return block if b.target in symbols.get(block, ()) else None


def built_units(root: Path, region: str) -> list[str]:
    units: list[str] = []
    for delinks in sorted((root / "config" / region).rglob("delinks.txt")):
        _module, tus = parse_delinks_file(delinks)
        units += [tu["source"] for tu in tus if tu["source"].endswith(SOURCE_SUFFIXES)]
    return sorted(set(units))


def unit_problems(root: Path, region: str, units: list[str]) -> list[str]:
    """What is missing of the region's list of units, or of the sources that it names."""
    folder = root / "config" / region
    problems = [] if units else [f"[{region}] config/{region} registers no unit"]
    problems += [f"[{region}] {path.parent.relative_to(root).as_posix()} has no delinks.txt"
                 for path in sorted(folder.rglob("symbols.txt")) if not path.with_name("delinks.txt").is_file()]
    return problems + [f"[{region}] {unit}: no such source" for unit in units if not (root / unit).is_file()]


def outside_tables(unit: str, original: ObjectRelocs, names: file_name_blocks.FileNameBlocks) -> list[str]:
    """Where the original reaches a listed block from anything but a table, whatever the build does there."""
    found = []
    for section, table in original.relocs.items() if names.blocks else ():
        for offset, ref in table.items():
            address = names.labels.get(ref.target, 0) + ref.addend if ref.external else 0
            block = next((b for b in names.blocks if b.start <= address < b.end), None)
            if block and (section in original.code or names.table_word(unit, section, offset) is None):
                found.append(f"{block} in {file_name_blocks.FILE_NAME}: {unit} {section}+0x{offset:x}")
    return found


def check_region(root: Path, region: str, names: file_name_blocks.FileNameBlocks,
                 ) -> tuple[list[Difference], list[str], list[str], list[str]]:
    """Return the differences, the input problems, outside_tables() and the wrong start-up names for one built region."""
    build = root / "build" / region
    diffs: list[Difference] = []
    units = built_units(root, region)
    problems = unit_problems(root, region, units)
    others: list[str] = []
    start_up: list[str] = []
    for unit in units:
        rel = Path(unit).with_suffix(".o")
        original_path, built_path = build / "delinks" / rel, build / rel
        if not original_path.is_file() or not built_path.is_file():
            missing = [p.relative_to(root).as_posix() for p in (original_path, built_path) if not p.is_file()]
            problems.append(f"[{region}] {unit}: missing {', '.join(missing)}")
            continue
        try:
            original, built = read_object(original_path), read_object(built_path)
            diffs += compare_objects(region, unit, original, built)
            others += outside_tables(unit, original, names)
            start_up += [f"[{region}] {unit}: {why}" for why in wrong_start_up_names(original.start_up, built)]
        except (ElfError, struct.error, IndexError) as exc:
            problems.append(f"[{region}] {unit}: unreadable object ({exc})")
    return diffs, problems, others, start_up


def load_baseline(path: Path, regions: tuple[str, ...]) -> set[tuple[str, ...]]:
    """The tolerated findings for `regions`: (region, unit, kind, detail) each."""
    return {e for e in baseline_file.load(path) if e[0] in regions}


def write_baseline(path: Path, found: set[tuple[str, ...]], regions: tuple[str, ...]) -> None:
    """Rewrite the entries for `regions`, keeping the other regions' entries."""
    try:
        kept = {e for e in baseline_file.load(path) if e[0] not in regions}
    except baseline_file.BaselineError:
        kept = set()  # a format-1 file is being replaced
    baseline_file.write(path, HEADER, kept | found)


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--version", action="append", choices=REGIONS, required=True,
                    help="region to check (repeatable); it must be built")
    ap.add_argument("--root", type=Path, default=ROOT)
    ap.add_argument("--baseline", type=Path)
    ap.add_argument("--list", action="store_true", help="print every difference")
    ap.add_argument("--write-baseline", action="store_true",
                    help="record today's differences as the tolerated baseline (first fill only; "
                         "CI fails a baseline that gains lines)")
    ap.add_argument("--prune-baseline", action="store_true",
                    help="delete baseline lines that are no longer found; adds nothing")
    args = ap.parse_args(argv)

    root = args.root.resolve()
    regions = tuple(dict.fromkeys(args.version))
    baseline_path = args.baseline or root / BASELINE
    objects: dict[str, list[proven_objects.ProvenObject]] = {}
    names: dict[str, file_name_blocks.FileNameBlocks] = {}
    try:
        for region in regions:
            objects[region] = proven_objects.load(root, region)
            names[region] = file_name_blocks.load(root, region)
    except (proven_objects.ProvenObjectsError, file_name_blocks.FileNameBlocksError) as exc:
        print(f"check_references: {exc}", file=sys.stderr)
        return 2
    accepted: list[tuple[Difference, proven_objects.ProvenObject]] = []
    constants: list[Difference] = []
    named: list[tuple[Difference, file_name_blocks.Block]] = []
    diffs: list[Difference] = []
    problems: list[str] = []
    unfit: list[str] = []
    start_up: list[str] = []
    for region in regions:
        if not (root / "build" / region / "delinks").is_dir():
            problems.append(f"[{region}] no build/{region}/delinks: build the region first")
            continue
        region_diffs, region_problems, others, region_start_up = check_region(root, region, names[region])
        problems += region_problems
        start_up += region_start_up
        unfit += [f"  NOT ONLY TABLES: [{region}] {place} reaches it - it may not be listed" for place in others]
        main_module = {tu["source"] for tu in parse_delinks_file(root / "config" / region / "arm9/delinks.txt")[1]}
        claimed: set[tuple[str, str]] = set()  # function and name: that is one of LINK_CONSTANT_SITES
        try:
            defined = any(d.link_constant for d in region_diffs) and script_defines_constants(root, region)
        except (OSError, UnicodeDecodeError) as exc:
            defined = False
            problems.append(f"[{region}] no readable build/{region}/arm9.lcf ({type(exc).__name__})")
        blocks = [] if region_problems else names[region].blocks  # an object may be missing: no verdict anyway
        symbols = {block: block_symbols(root / "build" / region, block) for block in blocks}
        for d in region_diffs:
            if (d.link_constant and defined and d.unit in main_module
                    and (d.function, d.built.target) not in claimed):
                claimed.add((d.function, d.built.target))
                constants.append(d)
            elif obj := accepted_by(d, objects[region]):
                accepted.append((d, obj))
            elif block := block_of(d, names[region], symbols):
                named.append((d, block))
            else:
                diffs.append(d)

    if args.list:
        for d in diffs:
            print(d.describe())
        for d, obj in accepted:
            print(f"ACCEPTED inside {obj.base}: {d.describe()}")
        for d in constants:
            print(f"ACCEPTED link constant {LINK_CONSTANTS[d.built.target]:#x}: {d.describe()}")
        for d, block in named:
            print(f"ACCEPTED file name in {block}: {d.describe()}")
    for p in problems:
        print(f"  INPUT: {p}")
    if problems:
        print("check_references: INPUT ERROR - no verdict")
        return 2

    used = {(d.region, obj.base) for d, obj in accepted}
    needed = {(d.region, block) for d, block in named}
    unused = [f"[{r}] {obj.base} in {proven_objects.FILE_NAME}"
              for r in regions for obj in objects[r] if (r, obj.base) not in used]
    unused += [f"[{r}] {block} in {file_name_blocks.FILE_NAME}"
               for r in regions for block in names[r].blocks if (r, block) not in needed]
    unfit += [f"  UNUSED: {line} - no reference needs it, delete the line" for line in unused]
    unfit += [f"  START-UP: {line}" for line in start_up]
    if unfit and (args.write_baseline or args.prune_baseline):
        print("\n".join(unfit))
        print("check_references: FAIL - the baseline is unchanged")
        return 1

    found = {d.key() for d in diffs}
    if args.write_baseline:
        write_baseline(baseline_path, found, regions)
        print(f"check_references: wrote {len(found)} baseline entries for {', '.join(regions)}")
        return 0
    try:
        baseline = load_baseline(baseline_path, regions)
    except baseline_file.BaselineError as exc:
        print(f"check_references: {exc}", file=sys.stderr)
        return 2
    new = sorted(found - baseline)
    stale = sorted(baseline - found)
    if args.prune_baseline:
        every = baseline_file.load(baseline_path)
        baseline_file.write(baseline_path, HEADER, every - set(stale))
        print(f"check_references: pruned {len(stale)} stale baseline entries")
        return 1 if new else 0
    per_kind = Counter(d.kind for d in diffs)
    units = {(r, u) for r in regions for u in built_units(root, r)}
    print(f"check_references: {', '.join(regions)}: {len(units)} units compared; "
          + ", ".join(f"{k} {per_kind.get(k, 0)}" for k in KINDS)
          + f" (baseline entries {len(baseline)})")
    described = {d.key(): d for d in diffs}
    for key in new:
        print(f"  NEW: {described[key].describe()}")
    for r, u, k, detail in stale:
        print(f"  STALE: [{r}] {u}: {k} at {detail} - delete the line, or run --prune-baseline")
    if any(objects.values()):
        print(f"  proven objects: {sum(map(len, objects.values()))} listed, "
              f"{len(accepted)} references accepted as base + offset")
    if constants:
        print(f"  link constants: {len(constants)} references accepted")
    if any(n.blocks for n in names.values()):
        print(f"  file name blocks: {sum(len(n.blocks) for n in names.values())} listed, "
              f"{len(named)} references from tables accepted as block + offset")
    for line in unfit:
        print(line)
    if new or stale or unfit:
        print("check_references: FAIL")
        return 1
    print("check_references: OK")
    return 0


if __name__ == "__main__":
    sys.exit(main())
