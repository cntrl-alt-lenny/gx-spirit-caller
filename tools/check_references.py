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
same address. Every other wrong-target is unchanged, a listed object that no
reference needs is a failure, and `--list` prints each reference accepted so.

The owner allowed one exception. Three functions load the sizes of two stacks from
their pool and calculate with them at run time, which the compiler never does with a
number it knows. Their C takes the address of a constant that the link script defines
(`LINK_CONSTANTS` in `tools/patch_lcf_arm9_align.py`). Such an extra-reloc is accepted
only at the five pool words in `LINK_CONSTANT_SITES`, for the undefined symbol listed
there, and only where the original's word is its value. `--list` prints each one.

An object whose relocations overlap, share an offset or leave their section is
unreadable: no compiler makes one, and a second relocation would hide the first.

Existing differences are listed in `tools/reference_baseline.txt`, ONE LINE PER
DIFFERENCE (format 2, `tools/baseline_file.py`): `region<TAB>unit<TAB>kind<TAB>detail`,
the detail naming the section offset and both relocations. The check fails on a
difference that is not listed and on a listed one that is gone, so fixing one
reference and breaking another in the same unit fails twice. A baseline can only
shrink: `--prune-baseline` deletes stale lines and adds nothing, and
`tools/check_baseline_growth.py` fails CI on any added line. It needs a built tree: run it after `ninja` (the gate
builds every region) for each region you built.

Usage:
    python tools/check_references.py --version eur [--version usa ...]
    python tools/check_references.py --version eur --list
    python tools/check_references.py --version eur --prune-baseline

Exit codes: 0 clean against the baseline, 1 new or stale differences or an
unused proven object, 2 missing inputs (no build for the region, or a delinked
object missing) or an invalid proven-objects list.
"""
from __future__ import annotations

import argparse
import struct
import sys
from collections import Counter
from dataclasses import dataclass
from itertools import pairwise
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import baseline_file  # noqa: E402
import proven_objects  # noqa: E402
from patch_lcf_arm9_align import LINK_CONSTANTS  # noqa: E402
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
SHF_ALLOC = 0x2
SHN_UNDEF, SHN_ABS = 0, 0xFFF1
R_ARM_ABS32 = 2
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
    ends: dict[str, int] = {}
    contents: dict[str, list[tuple[int, bytes]]] = {}
    for name, s in zip(names, sections, strict=True):
        align = max(s[8], 1)
        start = (ends.get(name, 0) + align - 1) // align * align
        placed.append(start)
        ends[name] = start + s[5]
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
    for name, value, size, info, shndx in symbols:
        if info & 0xF == 2 and 0 < shndx < len(sections) and size:  # STT_FUNC
            start = placed[shndx] + value
            functions.setdefault(names[shndx], []).append((start, start + size, name))

    relocs: dict[str, dict[int, Reloc]] = {}
    sites: dict[int, list[int]] = {}  # section index -> offsets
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
            sites.setdefault(target_index, []).append(r_offset)
    for index, offsets in sites.items():
        if any(b - a < 4 for a, b in pairwise([*sorted(offsets), sections[index][5]])):
            raise ElfError(f"{path}: relocations in {names[index]} overlap or leave the section")
    return ObjectRelocs(relocs, functions, contents)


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
    for obj in (original, built):  # the whole word lies in the listed function on both sides
        if not any(start <= offset <= end - 4 and (name, offset - start, b.target) in LINK_CONSTANT_SITES
                   for start, end, name in obj.functions.get(section, ())):
            return False
    return _word_at(original, section, offset) == LINK_CONSTANTS[b.target]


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


def built_units(root: Path, region: str) -> list[str]:
    units: list[str] = []
    for delinks in sorted((root / "config" / region).rglob("delinks.txt")):
        _module, tus = parse_delinks_file(delinks)
        units += [tu["source"] for tu in tus if tu["source"].endswith(SOURCE_SUFFIXES)]
    return sorted(set(units))


def check_region(root: Path, region: str) -> tuple[list[Difference], list[str]]:
    """Return the differences and the input problems for one built region."""
    build = root / "build" / region
    diffs: list[Difference] = []
    problems: list[str] = []
    for unit in built_units(root, region):
        rel = Path(unit).with_suffix(".o")
        original_path, built_path = build / "delinks" / rel, build / rel
        if not original_path.is_file() or not built_path.is_file():
            missing = [p.relative_to(root).as_posix() for p in (original_path, built_path) if not p.is_file()]
            problems.append(f"[{region}] {unit}: missing {', '.join(missing)}")
            continue
        try:
            diffs += compare_objects(region, unit, read_object(original_path), read_object(built_path))
        except (ElfError, struct.error, IndexError) as exc:
            problems.append(f"[{region}] {unit}: unreadable object ({exc})")
    return diffs, problems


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
    try:
        for region in regions:
            objects[region] = proven_objects.load(root, region)
    except proven_objects.ProvenObjectsError as exc:
        print(f"check_references: {exc}", file=sys.stderr)
        return 2
    accepted: list[tuple[Difference, proven_objects.ProvenObject]] = []
    constants: list[Difference] = []
    diffs: list[Difference] = []
    problems: list[str] = []
    for region in regions:
        if not (root / "build" / region / "delinks").is_dir():
            problems.append(f"[{region}] no build/{region}/delinks: build the region first")
            continue
        region_diffs, region_problems = check_region(root, region)
        for d in region_diffs:
            if d.link_constant:
                constants.append(d)
                continue
            obj = accepted_by(d, objects[region])
            if obj is None:
                diffs.append(d)
            else:
                accepted.append((d, obj))
        problems += region_problems

    if args.list:
        for d in diffs:
            print(d.describe())
        for d, obj in accepted:
            print(f"ACCEPTED inside {obj.base}: {d.describe()}")
        for d in constants:
            print(f"ACCEPTED link constant {LINK_CONSTANTS[d.built.target]:#x}: {d.describe()}")
    for p in problems:
        print(f"  INPUT: {p}")
    if problems:
        print("check_references: INPUT ERROR - no verdict")
        return 2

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
    used = Counter((d.region, obj.base) for d, obj in accepted)
    unused = [(r, obj.base) for r in regions for obj in objects[r] if not used[(r, obj.base)]]
    if any(objects.values()):
        print(f"  proven objects: {sum(map(len, objects.values()))} listed, "
              f"{len(accepted)} references accepted as base + offset")
    if constants:
        print(f"  link constants: {len(constants)} references accepted")
    for r, base in unused:
        print(f"  UNUSED: [{r}] {base} in {proven_objects.FILE_NAME} - no reference needs it, delete the line")
    if new or stale or unused:
        print("check_references: FAIL")
        return 1
    print("check_references: OK")
    return 0


if __name__ == "__main__":
    sys.exit(main())
