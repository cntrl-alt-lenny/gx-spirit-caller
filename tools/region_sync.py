#!/usr/bin/env python3
"""region_sync.py — carry the EUR C source over to the USA or JPN tree.

EUR is the source for proposed changes to one regional tree per run:

    python tools/region_sync.py --version usa                  # show what would change
    python tools/region_sync.py --version usa --write          # change it
    python tools/region_sync.py --version usa --module ov002 --report left.json

How it finds counterparts:

  1. Align functions in each module by size and masked bytes. Mask four bytes at a relocation,
     except for ARM kinds without "thumb", which keep the last byte. Unique aligned code can
     start a pair. Repeated functions can pair by reference or by equal position and counts
     between unique neighbours, counting the ends of the function list too.
  2. Pairs with matching relocation offsets and kinds vote for the corresponding targets in
     common modules. Require the same section and kind of target. Conflicting votes in either
     direction rule out the address, even in later rounds. Functions aligned by size alone
     can object to a match if their references suggest only other targets. CALLS_ANOTHER
     names the calls known to go elsewhere in another region: only these have no vote.
     A single such call can use the regional target if another call in the same
     matched function independently proves it.
     In a referenced ARM caller, two independently proven calls can bound a matching
     prefix with a moved literal pool. The loads must use the same registers. Also
     recognise whole callers with the session fields eight bytes earlier and at
     least two proven calls. One extra load record for the same raw constant is
     ignored only where everything else matches. This case needs no minimum
     call count, but every call must be proven. These callers are not equal pairs.
  3. Data rule 1 is a unanimous reference from a proven pair. Rule 2 uses order within a
     module and section. Between consecutive referenced objects the entire run must match
     in count and, object by object, size, masked bytes and relocation sites, kinds and
     addends. A pair by order cannot cross another pair. Unique bytes alone prove nothing.
     Objects run from one symbol to the next or the section end. Only matching initialised
     data can vote. For a referenced table, read through a label splitting a relocated
     pointer to the next boundary. Compare trailing zeroes too, even at the section end.
     A whole single-section data file can also vote if
     references prove both its start and the first address beyond it. Require equal size,
     masked bytes and relocation sites, kinds and addends throughout. This places no inner
     label by offset. Uninitialised storage needs a reference. Order cannot distinguish
     two identical neighbours that swapped places. Functions have the same limitation.
     Only references reached again in this pass split a run. Old votes still veto
     conflicts, including crossings, even when their source has lost its proof.
     A matching run with different inner labels can still place EUR file starts
     that have regional symbols. Proven code can bound the start of .rodata. A
     last .data file can vote with up to 31 more zero bytes in the region if both
     outer pointers already match. A constructor slot can follow its own initialiser.
  4. Compile candidate C and C++ files separately. Check alignment and claimed sizes, allowing
     up to 31 trailing bytes in .bss and three in other data sections (see below). Compare masked bytes
     after zero padding outside .bss. Check references by name, section offset or an accepted
     proven object. Unclaimed .rodata can be ignored if unused. Check known global definitions
     in claimed sections against their addresses, ignoring the low bit for code. A data-only
     file must define its recorded names except for unused inner data placeholders or
     ambiguous labels, and inner names whose original readers all port without using them. Inside
     a proven object a C reader of the chosen modules may also stay, if neither its text nor its
     object has the name.
     An unused label inside a relocated pointer also needs no definition. If a
     private object needs a global label, compile and check the new definition too.
     Check again after refusals. Keep names at the start and aliases. EUR assembly can
     supply votes but is not ported. These checks do not prove a full build.

With --write, accepted ports replace whole entries or take part of a splittable .bss listing.
New files can contain data alone. The tool updates delinks.txt and can rename files. Baselines
can hold back a rename. A mapped EUR name can replace a placeholder (including an address
ending in _unk), or a real function name for an equal pair. Even with --module, symbol
renames apply throughout the region. File replacements are limited to the selected modules.
A rename changes code and comments, never a string: assembly files are not compared afterwards.

An entry can be up to 31 bytes longer than its data if these are zero, have no label, and the
file that follows starts on a border that leads exactly there. A start-up function and its
pointer get the name the compiler gives them after the C++ file, in the module of that file only.
The compiled object must have both names, or the file is refused; check_references.py looks again.
A link constant counts only where is_link_constant() in check_references.py accepts it.

Tables can point into one C file of packed file names (config/eur/file_name_blocks.txt). The
region's block runs from the proven place of the first name to the end of the last text in its
own original. The tool writes the region's file_name_blocks.txt only after file_name_blocks.py
has read that list, with the planned names and entries, and accepted every use. The .inc lists
of the names stay in include/game: they name no symbol, so all regions share them.

The tool copies module headers and game headers that name EUR symbols or include such headers
through recognised includes, and those of which the region has its own. A byte pointer macro
into a proven EUR array can use an
independently mapped inner label when the base is unknown. This does not place the base.
It adjusts "game/..." includes of regional copies relative
to the source directory, including nested directories and comments before the path, also in
files that stay, however the path is written ("game/./x.h"). An include that still reaches the
European header of which the region has its own stops the run, also in a header that only the
region has. So do an include through a macro and a header that needs a name without a proven
place. The path of an include that is continued over two lines may stay as it is: write it on
one. The includes of assembly files are not checked. An own header in the folder of a module
takes the place of include/game/x.h.

A word that is no symbol but carries an EUR address (a type, a static name, a file name) gets
the region's address, from the map or from the start of the file. That holds for each address in
it. Overlays share addresses: a word that names an overlay (ov002_) means that one, and else the
file's own module comes first; if several others have the address, they must agree. A short address
(21a0004) in a comment always goes by the file's own module. Without a place the file is refused. Comments stay whole. A name or address in them without a place here
is marked as EUR's, and a path leads to the region's file. The run lists each new comment that
names a region or a path that is not there: a person has to read these.

Only accepted ports replace regional implementations. Files that stay can still get
new names, also of types and of fields in records that are otherwise the same, and
declarations lost from their old headers. The tool checks compiled section
images of staying regional C and C++ files in scope. If it suppresses a new declaration to
avoid a local conflict, it gives the declaration to proposed sources that need it
and also checks consumers it finds outside the selected modules.
If a new C file covers a name without defining it, or a symbol gets another name, a run for
some modules compiles the staying files of all of them, which can take longer than a run
without --module. The C files that all versions share (libs/) are compiled then too, but never changed.
Nothing is written if one of these files, through a header that all versions share, still uses
or defines a name that is gone after the run. The same holds for a listing, by the words it will
have: only .s files of the region get new names, no .S file and no listing that all versions share.
After refusals, restore regional prototypes for definitions that stay with other
types and check the affected ports again. A private header can supply older field
spellings if its record layout agrees, without changing that header.
Replacement headers are written before sources. Only removal of obsolete headers comes last,
after another check for uses. A header marked "region_sync: this region's own header" is
protected from replacement and removal. Writes are not atomic.

--report lists refusals. Data-only sizes include all EUR sections, even .bss. The tool renames
symbols in config/<region>/proven_objects.txt but adds no entries. --propose-objects suggests
mapped EUR entries for review. --pending-objects takes extra lines for this run, leaving
proven_objects.txt untouched. A pending range can cross old C file boundaries only if
one accepted EUR port replaces those files and defines the whole object.

It needs EUR and target extracts from configured builds and the compilers in tools/mwccarm.
Start --write from a clean git tree. Check for new files as well as changes to tracked files.
After --write: configure, `ninja sha1`, check_references.py, check_delink_dupes.py, and once both
regions are done `cross_region_aliases.py --write`. `port_to_region.py` ports one file by fingerprint
and stays for that; this tool does not use it.

Limits. The tool does not look for these. No file in the tree has one of the first three:

  - A comment or a continued line between `#include` and <game/x.h>: the path can get a new name,
    and // in it hides its end. Write the path in quotes, or directly after #include.
  - "game/x.h" in a file next to a folder game of its own: the tool takes it for include/game/x.h.
  - A folder below include/game: its headers are neither copied nor checked.
  - Two records with a field of the same name, where one is a plain `struct U` or both get other
    names: a file that stays, or one that needs an older private header, can get the wrong field.
    The compiler or the comparison of bytes then refuses it, unless both fields lie at the same place.
"""
from __future__ import annotations

import argparse
import ast
import json
import os
import posixpath
import re
import shlex
import struct
import subprocess
import sys
import tempfile
from bisect import bisect_left
from collections import Counter, defaultdict
from collections.abc import Callable, Iterable
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass, field, replace
from difflib import SequenceMatcher
from functools import lru_cache
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import file_name_blocks  # noqa: E402
import proven_objects  # noqa: E402
from check_references import (  # noqa: E402
    R_ARM_ABS32, STT_FUNC, STT_OBJECT, ObjectRelocs, is_link_constant, names_of_block, read_object, wrong_start_up_names)
from parsers import parse_delinks_file  # noqa: E402
from routing_suffixes import split_routing_suffix  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
Key = tuple[str, int]                  # module, address
Ranges = dict[str, tuple[int, int]]    # section -> start, end

SECURE_AREA_END = 0x02000800           # BIOS thunks in a different order per region, all hand-written
PLACEHOLDER = re.compile(r"^(?:func|data)_(?:ov\d+_)?[0-9a-f]{8}(?:_alias|_unk)?$")
HAS_ADDRESS = re.compile(r"(?<![0-9a-f])0[12][0-9a-f]{6}(?![0-9a-f])")
NAME_ADDRESS = re.compile(r"(?<![0-9])0[12][0-9a-fA-F]{6}(?![0-9])")     # also Data021aa0d0_t, between letters
SHORT_ADDRESS = re.compile(   # 21e2818, 0x21e2818; cf17c only counts if an EUR address ends with it; f2270 is a field
    r"(?:^0x|(?<![0-9A-Za-z]))(?:(2[0-9a-f]{6})|(?!f\d+(?![0-9a-z]))(?=[a-f]*\d)(?=\d*[a-f])([0-9a-f]{5,6}))"
    r"(?![0-9A-Za-z])")
CALLS_ANOTHER = {("Ov009_LayOutDialog", "sprintf")}     # one call: USA and JPN use OS_SPrintf there
WORD = re.compile(r"\b[A-Za-z_]\w*\b")


# --------------------------------------------------------------------------- the original

@dataclass
class Region:
    """Names, relocations, bytes and source files of one region."""
    name: str
    symbol_at: dict[Key, str] = field(default_factory=dict)
    address_of: dict[str, Key] = field(default_factory=dict)
    functions: dict[str, list[tuple[int, int]]] = field(default_factory=dict)      # address, size
    relocs: dict[str, list[tuple[int, str, int, int, str]]] = field(default_factory=dict)
    images: dict[str, tuple[int, bytes]] = field(default_factory=dict)
    units: dict[str, tuple[str, Ranges]] = field(default_factory=dict)             # source -> module
    sections: dict[str, Ranges] = field(default_factory=dict)
    ambiguous: set[Key] = field(default_factory=set)

    def relocs_in(self, module: str, start: int, end: int) -> list[tuple[int, str, int, int, str]]:
        rows = self.relocs.get(module, [])
        return rows[bisect_left(rows, (start,)):bisect_left(rows, (end,))]

    def original(self, module: str, start: int, end: int, mask: bool = True) -> bytes:
        base, data = self.images[module]
        out = bytearray(data[start - base:end - base])
        for at, kind, *_ in self.relocs_in(module, start, end) if mask else ():
            blank(out, at - start, kind)
        return bytes(out)


def blank(data: bytearray, at: int, kind: str) -> None:
    """Mask a relocated word, keeping the opcode byte for ARM kinds without 'thumb'."""
    size = 3 if kind.startswith("arm") and "thumb" not in kind else 4
    if at + 4 <= len(data):
        data[at:at + size] = bytes(size)


def module_dirs(root: Path, region: str) -> dict[str, Path]:
    config = root / "config" / region / "arm9"
    found = {"main": config, "itcm": config / "itcm", "dtcm": config / "dtcm"}
    found.update({p.name: p for p in sorted((config / "overlays").glob("ov*"))})
    return {m: p for m, p in found.items() if (p / "symbols.txt").is_file()}


SYMBOL_LINE = re.compile(r"(\S+) kind:(\w+)(?:\(([^)]*)\))?.* addr:0x([0-9a-f]+)")
RELOC_LINE = re.compile(r"from:0x([0-9a-f]+) kind:(\S+) to:0x([0-9a-f]+)(?: add:(\S+))? module:(\S+)")


def load_region(root: Path, name: str) -> Region:
    region = Region(name)
    extract = root / "extract" / name
    overlays = (extract / "arm9_overlays/overlays.yaml").read_text(encoding="utf-8")
    bases = {f"ov{int(i):03d}": int(base) for i, base in
             re.findall(r"- id: (\d+)\n(?:(?!- id:).*\n)*?\s+base_address: (\d+)", overlays)}
    for module, directory in module_dirs(root, name).items():
        labels = {}
        sizes = {}
        for line in (directory / "symbols.txt").read_text(encoding="utf-8").splitlines():
            m = SYMBOL_LINE.match(line)
            if not m:
                continue
            key = (module, int(m[4], 16))
            (labels if m[2] == "label" or m[1].endswith("_alias") else region.symbol_at)[key] = m[1]
            region.address_of.setdefault(m[1], key)
            if line.endswith(" ambiguous"):
                region.ambiguous.add(key)
            if m[2] == "function":
                sizes[key[1]] = int(re.search(r"size=0x([0-9a-f]+)", m[3])[1], 16)
        for key, label in labels.items():
            region.symbol_at.setdefault(key, label)
        region.functions[module] = sorted(sizes.items())
        relocs = directory / "relocs.txt"
        rows = map(RELOC_LINE.match, relocs.read_text(encoding="utf-8").splitlines()) if relocs.is_file() else ()
        region.relocs[module] = sorted(
            (int(m[1], 16), m[2], int(m[3], 16), int(m[4] or "0", 0),
             re.sub(r"^overlay\((\d+)\)$", lambda n: f"ov{int(n[1]):03d}", m[5])) for m in rows if m)
        if module in bases:
            image, base = extract / f"arm9_overlays/{module}.bin", bases[module]
        else:
            image = extract / f"arm9/{'arm9' if module == 'main' else module}.bin"
            base = int(re.search(r"base_address: (\d+)", image.with_suffix(".yaml").read_text(encoding="utf-8"))[1])
        region.images[module] = (base, image.read_bytes())
        sections, units = parse_delinks_file(directory / "delinks.txt")
        region.sections[module] = {s: (a, b) for s, a, b in sections}
        for unit in units:
            region.units[unit["source"]] = (module, {s: (a, b) for s, a, b in unit["sections"]})
    return region


# --------------------------------------------------------------------------- the map

Code = dict[Key, tuple[int, bytes]]    # function -> size, original bytes without the relocated words


def function_code(region: Region) -> Code:
    return {(m, at): (size, region.original(m, at, at + size)) for m, rows in region.functions.items()
            for at, size in rows if m != "main" or at >= SECURE_AREA_END}


def data_code(region: Region) -> Code:
    """Each initialised object reaches to the next name or the end of its section."""
    code = {}
    keys = sorted(region.symbol_at)
    for module, (base, image) in region.images.items():
        for section, (start, stop) in region.sections.get(module, {}).items():
            if section not in (".data", ".rodata", ".ctor") or start < base or stop > base + len(image):
                continue
            here = keys[bisect_left(keys, (module, start)):bisect_left(keys, (module, stop))]
            for (_, at), (_, end) in zip(here, [*here[1:], (module, stop)], strict=False):
                code[module, at] = (end - at, region.original(module, at, end))
    for module, rows in region.functions.items():
        for at, _ in rows:
            code.pop((module, at), None)
    return code


def data_sites(region: Region, module: str, start: int, end: int) -> tuple:
    return tuple((f - start, kind, add) for f, kind, _, add, _ in region.relocs_in(module, start, end))


def data_groups(region: Region, data: Code) -> dict[tuple[str, str], dict]:
    """Keep relocation sites distinct from ordinary zeroes, even when the masked bytes agree."""
    groups = defaultdict(dict)
    for (module, at), (size, content) in data.items():
        section = next((s for s, (a, b) in region.sections.get(module, {}).items() if a <= at < b), ".data")
        sites = data_sites(region, module, at, at + size)
        groups[module, section][module, at] = (size, content, sites)
    return groups


def table_signatures(region: Region, groups: dict) -> dict:
    """A second comparison for referenced tables only. Never change the runs used for order."""
    tables = {}
    for (module, _section), objects in groups.items():
        for key, (size, content, sites) in objects.items():
            if not sites:
                continue
            start = key[1]
            # A symbol in the middle of a pointer cannot end the table. Read through
            # the word to the next symbol, masking the complete relocation this time.
            end = start + size
            while sites[-1][1] == "load" and sites[-1][0] + 4 > end - start and (module, end) in objects:
                end += objects[module, end][0]
                sites = data_sites(region, module, start, end)
            if sites[-1][0] + 4 > end - start:
                continue
            if end != start + size:
                content = region.original(module, start, end)
            tables[key] = (end - start, content, sites)
    return tables


def bounded_tables(eur: Region, other: Region, direct: dict[Key, Key], data: Code, other_data: Code):
    """Two references can bound a whole EUR data file despite different inner labels."""
    for module, ranges in eur.units.values():
        if len(ranges) != 1:
            continue
        section, (a, b) = next(iter(ranges.items()))
        key, end = (module, a), (module, b)
        target = direct.get(key)
        if (section not in (".data", ".rodata", ".ctor") or key not in data
                or target not in other_data or end not in direct):
            continue
        start = target[1]
        stop = start + b - a
        low, high = eur.sections[module].get(section, (0, 0))
        first, last = other.sections[module].get(section, (0, 0))
        if direct[end] != (module, stop) or not (low <= a < b <= high and first <= start < stop <= last):
            continue
        if data[key][0] == other_data[target][0] == b - a:
            continue
        ours = data_sites(eur, module, a, b)
        theirs = data_sites(other, module, start, stop)
        if (ours and ours == theirs and ours[-1][0] + 4 <= b - a
                and eur.original(module, a, b) == other.original(module, start, stop)):
            yield key, end


def final_tables(eur: Region, other: Region, mapping: dict[Key, Key], reached: set[Key],
                 data: Code, other_data: Code):
    """A longer regional section can contain the whole last EUR file followed by zero fill.

    Never trim the EUR file. Require independent matches for the first and last pointers,
    and check every byte and relocation between and outside them.
    """
    for module, ranges in eur.units.values():
        if len(ranges) != 1 or ".data" not in ranges:
            continue
        a, b = ranges[".data"]
        key = (module, a)
        if (key not in reached or key not in data or data[key][0] != b - a
                or b != eur.sections[module][".data"][1]):
            continue
        target = mapping[key]
        end = other.sections[module][".data"][1]
        start = target[1]
        stop = start + b - a
        if (target not in other_data or other_data[target][0] != end - start or end % 32
                or not 0 < end - stop < 32 or any(other.original(module, stop, end, mask=False))):
            continue
        sites = data_sites(eur, module, a, b)
        if (len(sites) < 3 or sites[-1][0] + 4 > b - a or sites != data_sites(other, module, start, end)
                or eur.original(module, a, b) != other.original(module, start, stop)):
            continue
        pairs = parallel_targets(eur, other, key, target, b - a)
        if (len(pairs) == len(sites) and pairs[0] != pairs[-1]
                and all(mapping.get(x) == y for x, y in (pairs[0], pairs[-1]))):
            yield key, b - a


def data_places(ours: dict, theirs: dict, mapping: dict[Key, Key], reached: set[Key] | None = None,
                files: set[Key] | None = None, regions: tuple[Region, Region] | None = None,
                equal: dict[Key, Key] | None = None
                ) -> list[tuple[Key, Key, list[tuple[Key, Key]]]]:
    """Whole runs between consecutive anchors. No earlier or later anchor may cross the run."""
    gaps = []
    for group, a in ours.items():
        b = theirs.get(group, {})
        keys, targets = list(a), list(b)
        indices = {k: i for i, k in enumerate(targets)}
        anchors = [(i, indices[mapping[k]]) for i, k in enumerate(keys) if mapping.get(k) in indices]
        # The target interval must also be empty of anchors, including out-of-order ones.
        low = len(b)
        following = {}
        for i, j in reversed(anchors):
            low = min(low, j)
            following[i] = low
        high = -1
        left = None
        # The very first file in .rodata can follow the last proven function
        # without a gap. Compare right through to the next referenced object.
        module, section = group
        if anchors and files and keys[0] in files and section == ".rodata" and regions and equal:
            eur, other = regions
            i, j = anchors[0]
            start, end = keys[0][1], keys[i][1]
            there, stop = targets[0][1], targets[j][1]
            code = [(module, at) for at, size in eur.functions[module] if at + size == start]
            twin = [(module, at) for at, size in other.functions[module] if at + size == there]
            if (i and j and following[i] == j and (reached is None or keys[i] in reached)
                    and len(code) == len(twin) == 1 and equal.get(code[0]) == twin[0]
                    and start == eur.sections[module][section][0] and there == other.sections[module][section][0]
                    and end - start == stop - there
                    and eur.original(module, start, end) == other.original(module, there, stop)
                    and data_sites(eur, module, start, end) == data_sites(other, module, there, stop)):
                gaps.append((code[0], keys[i], [(keys[0], targets[0])]))
        for i, j in anchors:
            high = max(high, j)
            if reached is not None and keys[i] not in reached:
                continue
            if left is not None and following[i] == j:
                x, y = left
                if i - x == j - y and i - x > 1:
                    run = list(zip(keys[x + 1:i], targets[y + 1:j], strict=True))
                    if all(a[k] == b[t] for k, t in run):
                        gaps.append((keys[x], keys[i], run))
                        left = (i, j) if high == j else None
                        continue
                # A stray inner label can divide an otherwise identical run. Only
                # match actual file starts, never invent an inner label by offset.
                if files and regions and i > x + 1 and j > y + 1:
                    module, start = keys[x]
                    end, there, stop = keys[i][1], targets[y][1], targets[j][1]
                    eur, other = regions
                    run = [(k, (module, there + k[1] - start)) for k in keys[x + 1:i]
                           if k in files and (module, there + k[1] - start) in b]
                    if (run and end - start == stop - there
                            and eur.original(module, start, end) == other.original(module, there, stop)
                            and data_sites(eur, module, start, end) == data_sites(other, module, there, stop)):
                        gaps.append((keys[x], keys[i], run))
            left = (i, j) if high == j else None
    return gaps


def align_functions(ours: Code, theirs: Code) -> tuple[dict[Key, Key], dict[Key, Key]]:
    """Align each module's functions in order: (equal code, only the same size at the same place)."""
    equal: dict[Key, Key] = {}
    similar: dict[Key, Key] = {}
    for module in {m for m, _ in ours}:
        a = [k for k in ours if k[0] == module]
        b = [k for k in theirs if k[0] == module]
        for op, i1, i2, j1, j2 in SequenceMatcher(
                None, [ours[k] for k in a], [theirs[k] for k in b], autojunk=False).get_opcodes():
            if op == "equal":
                equal.update(zip(a[i1:i2], b[j1:j2], strict=True))
            elif op == "replace":
                for i, j, n in SequenceMatcher(None, [ours[k][0] for k in a[i1:i2]], [theirs[k][0] for k in b[j1:j2]],
                                               autojunk=False).get_matching_blocks():
                    similar.update(zip(a[i1 + i:i1 + i + n], b[j1 + j:j1 + j + n], strict=True))
    return equal, similar


def parallel_targets(eur: Region, other: Region, at: Key, there: Key, size: int) -> list[tuple[Key, Key]]:
    """What a pair says about the targets of its relocations, one by one.

    A target in another module than its twin is a mistake of dsd (overlays share addresses): no evidence.
    """
    out = []
    ours = eur.relocs_in(at[0], at[1], at[1] + size)
    theirs = other.relocs_in(there[0], there[1], there[1] + size)
    if [(r[0] - at[1], r[1]) for r in ours] != [(r[0] - there[1], r[1]) for r in theirs]:
        return out
    for (_f, _k, x, _a, module), (_g, _l, y, _b, target) in zip(ours, theirs, strict=True):
        out += [((m, x), (m, y)) for m in modules_of(module) if m in modules_of(target)]
    return out


def modules_of(module: str) -> list[str]:
    """dsd writes overlays(0,5) where the original does not show which of them is meant."""
    if not module.startswith("overlays("):
        return [module]
    return [f"ov{int(i):03d}" for i in re.findall(r"\d+", module)]


def in_place(aligned: dict[Key, Key], once: set[Key], ours: Code, theirs: Code) -> dict[Key, Key]:
    """The aligned pairs whose place is evidence: unique code, or the same place between two unique neighbours.

    Where the regions have a different number of functions between those neighbours, the order says nothing.
    """
    out = {}
    for module in {m for m, _ in aligned}:
        a, b = ({k: i for i, k in enumerate(k for k in code if k[0] == module)} for code in (ours, theirs))
        fixed = sorted((a[k], b[v]) for k, v in aligned.items() if k in once and k[0] == module)
        fixed = [(-1, -1), *fixed, (len(a), len(b))]
        for key, there in aligned.items():
            if key[0] == module:
                n = bisect_left(fixed, (a[key], b[there]))
                (i, j), (after, behind) = fixed[n - 1], fixed[n]
                if key in once or (after - i == behind - j and a[key] - i == b[there] - j):
                    out[key] = there
    return out


def literal_targets(eur: Region, other: Region, key: Key, target: Key, ours: bytes, theirs: bytes,
                    anchors: dict[Key, Key], known: dict[Key, Key]) -> list[tuple[Key, Key]]:
    """An independently located ARM caller can still pass the same pointers to known functions.

    A moved pool needs a matching prefix through two distinct proven calls. A shift
    of the session fields needs those calls and a whole-function comparison.
    Separately, one extra load record is harmless if the raw word is identical,
    the rest matches and all non-load targets are proven. No calls are required
    in this case and the extra word never votes.
    """
    if key[1] % 4 or target[1] % 4 or len(ours) % 4 or len(theirs) % 4:
        return []

    def sites(region: Region, k: Key, size: int) -> dict:
        return {at - k[1]: (kind, add, (module, to))
                for at, kind, to, add, module in region.relocs_in(*k, k[1] + size)}

    a, b = sites(eur, key, len(ours)), sites(other, target, len(theirs))
    whole = len(ours) == len(theirs)
    if whole and {i: v[:2] for i, v in a.items()} != {i: v[:2] for i, v in b.items()}:
        # A constant can have a load record in only one region. Compare its
        # actual bytes and never use it as evidence for a target.
        extra = a.keys() ^ b.keys()
        if len(extra) != 1 or any(a[i][:2] != b[i][:2] for i in a.keys() & b.keys()):
            return []
        at = extra.pop()
        if (a.get(at) or b[at])[:2] != ("load", 0):
            return []
        if (ours[:at] != theirs[:at] or ours[at + 4:] != theirs[at + 4:]
                or eur.original(key[0], key[1] + at, key[1] + at + 4, False)
                != other.original(target[0], target[1] + at, target[1] + at + 4, False)):
            return []
        common = a.keys() & b.keys()
        if any(known.get(a[i][2]) != b[i][2] for i in common if a[i][0] != "load"):
            return []
        return [(a[i][2], b[i][2]) for i in common if a[i][:2] == ("load", 0)]
    # In a whole caller even a single known disagreement rules out its loads.
    if whole:
        for i, (kind, _, left) in a.items():
            right = b[i][2]
            if kind != "load" and anchors.get(left) != right and (left in anchors or right in anchors.values()):
                return []
    calls, shifted, loads, unconfirmed = set(), set(), [], []
    through = 0
    complete = False
    for i in range(0, min(len(ours), len(theirs)), 4):
        x, y = struct.unpack_from("<I", ours, i)[0], struct.unpack_from("<I", theirs, i)[0]
        if i in a or i in b:
            if i not in a or i not in b or a[i][:2] != b[i][:2] or x != y:
                break
            if a[i][:2] == ("arm_call", 0) and x == 0xeb000000 and anchors.get(a[i][2]) == b[i][2]:
                calls.add(a[i][2])
                through = i
            elif not whole:
                break
            elif a[i][:2] == ("arm_call", 0) and x == 0xeb000000:
                unconfirmed.append((a[i][2], b[i][2]))
        elif x & 0xffff0000 == y & 0xffff0000 == 0xe59f0000 and (x >> 12) == (y >> 12):
            # ldr Rd, [pc, #offset], with the same register and an actual relocated word.
            left, right = i + 8 + (x & 4095), i + 8 + (y & 4095)
            if (left not in a or right not in b or a[left][:2] != ("load", 0)
                    or b[right][:2] != ("load", 0) or whole and left != right):
                break
            loads.append((i, a[left][2], b[right][2]))
        elif x != y:
            if not whole:
                break
            if (x >> 12 == y >> 12 and x & 0xffe00000 == 0xe5800000 and x - y == 8
                    and (x >> 16) & 15 not in (13, 15)):
                shifted.add(x & 4095)
            elif not (x & 0xfff00f00 == 0xe2800f00 and x >> 8 == y >> 8 and x - y == 2):
                return []
    else:
        complete = True
    if len(calls) < 2 or whole and (not complete or len(shifted) < 2):
        return []
    targets = [(x, y) for at, x, y in loads if at < through]
    if whole and len(unconfirmed) == 1:
        targets.extend(unconfirmed)
    return targets


def map_addresses(eur: Region, other: Region, by_order: set[Key] | None = None
                  ) -> tuple[dict[Key, Key], dict[Key, Key], dict[Key, Key]]:
    """Return the map, equal pairs and similar functions. Keep every relocation claim as a veto.

    Each pass starts again from functions. An old vote can still block a match, but cannot
    prove it: the pair that cast it must be reached again. This also cuts off tables whose
    only proof was a neighbour or pointer that a later round disproved.
    """
    ours, theirs = function_code(eur), function_code(other)
    aligned, similar = align_functions(ours, theirs)
    counts = [Counter((k[0], c) for k, c in code.items()) for code in (ours, theirs)]
    once = {k for k in aligned if all(count[(k[0], ours[k])] == 1 for count in counts)}
    data, other_data = data_code(eur), data_code(other)
    files = {(m, next(iter(r.values()))[0]) for path, (m, r) in eur.units.items()
             if len(r) == 1 and path.endswith((".c", ".cpp"))}
    groups, other_groups = data_groups(eur, data), data_groups(other, other_data)
    tables, other_tables = table_signatures(eur, groups), table_signatures(other, other_groups)
    signatures, other_signatures = ({key: value for rows in table.values() for key, value in rows.items()}
                                    for table in (groups, other_groups))

    def kinds(region: Region) -> dict[Key, tuple[str, bool]]:
        functions = {(m, a) for m, rows in region.functions.items() for a, _ in rows}
        return {(m, a): (section, (m, a) in functions) for m, a in region.symbol_at
                for section, (start, end) in region.sections.get(m, {}).items() if start <= a < end}

    here, there = kinds(eur), kinds(other)
    votes: dict[Key, set[Key]] = defaultdict(set)
    claims: dict[Key, set[Key]] = defaultdict(set)
    objections: dict[Key, set[Key]] = defaultdict(set)
    for k, t in similar.items():
        for x, y in parallel_targets(eur, other, k, t, ours[k][0]):
            objections[x].add(y)

    def allowed(x: Key, y: Key) -> bool:
        return (x in here and here[x] == there.get(y) and (x not in objections or y in objections[x])
                and (x not in votes or votes[x] == {y}) and (y not in claims or claims[y] == {x}))

    no_vote = {tuple(eur.address_of.get(name) for name in call) for call in CALLS_ANOTHER}
    says = {}
    while True:
        # Only unanimous references can mark either end of a gap. Order alone never
        # overrides a reference, even if it points at a different kind of object.
        direct = {x: y for x, targets in votes.items() for y in targets if allowed(x, y)}
        bounded = dict(bounded_tables(eur, other, direct, data, other_data))
        final = set()
        sure = {k for k in once if allowed(k, aligned[k])}
        anchors = {k: aligned[k] for k in sure}
        placed = in_place(aligned, sure, ours, theirs)
        mapping = {k: t for k, t in placed.items() if allowed(k, t)}
        pairs = {}
        independent = None
        reached = set()
        before = len(says)
        pending = [(k, 0) for k in mapping]
        deferred = []
        known = None
        while pending:
            while pending:
                k, span = pending.pop()
                t = mapping[k]
                literals = None
                if span:
                    size = span
                elif k in ours and ours[k] == theirs.get(t):
                    size = ours[k][0]
                elif k in signatures and signatures[k] == other_signatures.get(t):
                    size = data[k][0]
                elif k in reached and k in tables and tables[k] == other_tables.get(t):
                    size = tables[k][0]
                elif k in reached and k in ours and t in theirs:
                    if known is None:
                        deferred.append((k, 0))
                        continue
                    literals = literal_targets(eur, other, k, t, ours[k][1], theirs[t][1], anchors, known)
                    if not literals:
                        continue
                    size = 0
                else:
                    continue
                if size:
                    pairs[k] = t
                # Literal evidence depends on which independent calls still hold.
                proof = k, t, size, tuple(literals or ())
                if proof not in says:
                    targets = literals or parallel_targets(eur, other, k, t, size)
                    says[proof] = [v for v in targets if (k, v[0]) not in no_vote and v[0][0] == v[1][0]]
                    for x, y in says[proof]:
                        votes[x].add(y)
                        claims[y].add(x)
                for x, y in says[proof]:
                    if direct.get(x) == y and x not in reached:
                        reached.add(x)
                        if x in mapping:
                            continue
                        mapping[x] = y
                        pending.append((x, 0))
            for left, right in list(bounded.items()):
                if left in reached and right in reached:
                    del bounded[left]
                    pending.append((left, right[1] - left[1]))
            for key, size in final_tables(eur, other, mapping, reached, data, other_data):
                if key not in final:
                    final.add(key)
                    pending.append((key, size))
            # Finish ordinary reference chains before using any literal votes as evidence.
            if known is None and not pending:
                known = {x: mapping[x] for x in sure | reached}
                pending = deferred
            # Finish all reference chains, including bounded tables, before
            # admitting order. Later votes may depend on order even through a cycle.
            if independent is None:
                if pending:
                    continue
                independent = set(mapping)
            # A table placed by order may point back into its own run. Those
            # votes must not break the run before we have proved it again.
            for _left, _right, run in data_places(groups, other_groups, direct, reached, files, (eur, other), pairs):
                if all(allowed(k, t) for k, t in run):
                    for k, t in run:
                        if k not in mapping:
                            mapping[k] = t
                            pending.append((k, 0))
        if len(says) == before:
            break
    if by_order is not None:
        by_order.update(mapping.keys() - (independent or set()))
    back = {y: x for x, y in mapping.items()}
    similar = {x: y for x, y in similar.items() if mapping.get(x, y) == y and back.get(y, x) == x}
    return mapping, pairs, similar


Near = Iterable[tuple[int, int, int]]       # EUR start and end of a file's sections, and the start in the region


def overlay_in(word: str) -> str:
    """The overlay that a name gives, such as ov002 in data_ov002_021a0004 or gOv002_Table: the last one, or nothing."""
    named = re.findall(r"(?:(?<![A-Za-z])o|O)[vV](\d{3})(?!\d)", word)
    return f"ov{named[-1]}" if named else ""


@dataclass
class Names:
    """Translation of names and addresses from EUR to one region."""
    eur: Region
    other: Region
    map: dict[Key, Key]
    tails: dict[tuple[str, str], set[int]] = field(default_factory=lambda: defaultdict(set))
    types: dict[str, str] = field(default_factory=dict)
    elsewhere: dict[str, str] = field(default_factory=dict)     # see own_headers_elsewhere()

    def __post_init__(self) -> None:
        for module, address in self.eur.symbol_at:
            for digits in (5, 6):
                self.tails[(module, f"{address:08x}"[-digits:])].add(address)

    def name(self, eur_name: str) -> str | None:
        """The region's name for an EUR symbol; None when there is no proven counterpart."""
        there = self.map.get(self.eur.address_of[eur_name])
        name = self.other.symbol_at.get(there, "") if there else ""
        return name if re.fullmatch(r"[A-Za-z_]\w*", name) else None       # not a label such as .L_02020fb4

    def holders(self, address: int) -> list[str]:
        return [m for m, rows in self.eur.sections.items() if any(a <= address < b for a, b in rows.values())]

    def address(self, address: int, module: str, named: bool = False) -> int | None:
        """The region's address for an EUR one in a file of `module`, or in a word that names this module.

        Overlays share addresses. So a named module is the only one that counts, and so is the file's own if it
        has the address. Otherwise all modules that have it must agree.
        """
        holders = self.holders(address)
        found = {self.map.get((m, address), ("", None))[1]
                 for m in ([module] if named or module in holders else holders)}
        return found.pop() if len(found) == 1 else None

    def placed(self, word: str, module: str, near: Near = ()) -> str | None:
        """A word that is no symbol, with the region's address for each EUR one in it; None if one is unknown.

        `near` are the ranges of the file it stands in: an address in there counts from their start, unless the
        word names another overlay. A number that lies in no section of EUR is no address and stays as it is.
        """
        if word in self.types:
            return self.types[word]
        found: list[int | None] = []

        def place(m: re.Match) -> str:
            address = int(m[0], 16)
            if not self.holders(address):
                return m[0]
            named = overlay_in(word[:m.start()]) or overlay_in(word)
            there = next((start + address - a for a, b, start in near if a <= address < b), None)
            if there is None or named not in ("", module):
                there = self.address(address, named or module, bool(named))
            found.append(there)
            return m[0] if there is None else f"{there:08x}"

        new = NAME_ADDRESS.sub(place, word)
        return None if None in found else new

    def short(self, m: re.Match, module: str) -> str | None:
        """The region's form of an address written without its first digits; as it is if it is no EUR address."""
        digits = m[1] or m[2]
        if m[1]:
            found = {int(digits, 16)}
            ends = [(min(a), max(a)) for part in (module, "main") if (a := [a for p, a in self.eur.symbol_at if p == part])]
            if not any(max(low, SECURE_AREA_END) <= a <= high for a in found for low, high in ends):
                return m[0]
        else:
            found = set() if m[0].startswith("0x") else self.tails[(module, digits)] or self.tails[("main", digits)]
            if not found:
                return m[0]
        there = self.address(next(iter(found)), module) if len(found) == 1 else None
        return None if there is None else m[0].replace(digits, f"{there:08x}"[-len(digits):])


# --------------------------------------------------------------------------- the text

# Comments, strings and characters, and <game//x.h> after an include, where the slashes begin no comment.
# Such a path has no space, and include<T> without # is a template of C++. The directive is a piece with its path.
PIECES = re.compile(r"""(/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|'(?:\\.|[^'\\\n])*'|#[ \t]*include[ \t]*<[^>\s]*>)""", re.S)
REGION_NOTE = re.compile(r"\b(?:EUR|Europe|European|USA|American|JPN|Japan|Japanese)\b", re.I)
SOURCE_PATH = re.compile(r"\bsrc/(?:(?:usa|jpn)/)?(?:main|overlay\d{3})/(?:\w+/)*\w+(?:\.\w+)*\.(?:cpp|c|s|h)\b")
EXTERN = re.compile(r"^[ \t]*extern\b[^;{}]*;[ \t]*(?:(?:/\*[^\n]*?\*/|//[^\n]*)[ \t]*)?\n", re.M)
EXTERN_ANYWHERE = re.compile(r"\bextern\b[^;{}]*;")
IN_EUR = " (in EUR)"


def translate_comment(comment: str, names: Names, module: str, near: Near = ()) -> str:
    """Translate the names and addresses in one comment, which stays whole.

    A name or an address without a known place in the region is said to be EUR's. Paths are for
    comment_paths(), and comment_notes() tells which files a person has to look at.
    """
    def word(m: re.Match) -> str:
        w = m[0]
        if "/" in w:
            return w
        if w in names.eur.address_of:
            # Without a proven twin the region can still have a function of that name, with other code.
            new = names.name(w) or (w if w in names.other.address_of and not NAME_ADDRESS.search(w) else None)
        else:
            new = names.placed(w, module, near)
            if new == w and (short := SHORT_ADDRESS.search(w)):
                there = names.short(short, module)
                new = None if there is None else w[:short.start()] + there + w[short.end():]
        return new or w + IN_EUR

    return re.sub(SOURCE_PATH.pattern + r"|\w+", word, comment)


def comment_paths(text: str, region: str, moved: dict[str, str], there: Callable[[str], bool]) -> str:
    """Lead a path in a comment to the file of the region: where the port of it went, or the same path there."""
    def path(m: re.Match) -> str:
        new = moved.get(m[0], m[0].replace("src/", f"src/{region}/", 1))
        return new if there(new) else m[0]

    pieces = PIECES.split(text)
    pieces[1::2] = [SOURCE_PATH.sub(path, p) if p.startswith("/") else p for p in pieces[1::2]]
    return "".join(pieces)


def comment_notes(text: str, old: str, there: Callable[[str], bool]) -> list[str]:
    """What a person has to look at in the comments. What the region's file says already has been seen."""
    known, found = " ".join(old.split()), []
    for piece in PIECES.split(text)[1::2]:
        if piece.startswith("/") and " ".join(piece.split()) not in known:
            found += [f"names {m[0]}" for m in SOURCE_PATH.finditer(piece) if not there(m[0])]
            found += ["names a region"] if REGION_NOTE.search(SOURCE_PATH.sub("", piece)) else []
    return list(dict.fromkeys(found))


DECLARATOR = re.compile(r"(?P<type>.*?)(?P<own>[*\s]*\b(?P<name>[A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*|\([^()]*\)\s*)*)", re.S)


def declarator_ranges(plain: str) -> list[tuple[int, int]]:
    """Split at commas outside parameter lists and array bounds."""
    end, depth, edges = plain.index(";"), 0, [-1]
    for at, c in enumerate(plain[:end]):
        depth += (c in "([") - (c in ")]")
        if c == "," and not depth:
            edges.append(at)
    return [(a + 1, b) for a, b in zip(edges, [*edges[1:], end], strict=True)]


def without_declarators(declaration: str, gone: set[str]) -> str:
    """An extern declaration without the names in gone; empty if it needs them or nothing is left."""
    # Comments and strings become blanks of the same length, so that places in both texts agree.
    plain = "".join(" " * len(p) if i % 2 else p for i, p in enumerate(PIECES.split(declaration)))
    end = plain.index(";")
    parts = declarator_ranges(plain)
    found = [DECLARATOR.fullmatch(plain, a, b) for a, b in parts]
    if None in found or any(set(WORD.findall(plain[a:b])) & gone - {m["name"]}
                            for (a, b), m in zip(parts, found, strict=True) if m):
        return ""
    first = found[0].start("own") if found[0] else 0
    kept = [declaration[first if not i else a:b] for i, ((a, b), m) in enumerate(zip(parts, found, strict=True))
            if m and m["name"] not in gone]
    return declaration[:first] + ",".join(kept) + declaration[end:] if kept else ""


def uncommented(text: str) -> str:
    """Leave strings and offsets intact when looking for includes."""
    return PIECES.sub(lambda m: " " * len(m[0]) if m[0].startswith("/") else m[0], text)


def attached_comments(text: str) -> dict[int, int]:
    """Start of the standalone comments immediately above each declaration."""
    attached = {}
    for m in PIECES.finditer(text):
        start = text.rfind("\n", 0, m.start()) + 1
        end = text.find("\n", m.end())
        if (m[0].startswith("/") and end >= 0 and not text[start:m.start()].strip()
                and not text[m.end():end].strip()):
            attached[end + 1] = attached.get(start, start)
    return attached


def edit_declarations(text: str, edits: list[tuple[int, int, str]]) -> str:
    attached = attached_comments(text) if any(not replacement for _, _, replacement in edits) else {}
    for start, end, replacement in reversed(edits):
        if not replacement:
            start = attached.get(start, start)
        text = text[:start] + replacement + text[end:]
    return text


def script_types(names: Names, header: str) -> dict[str, str]:
    """Name a shared script shape after the effect at its EUR address."""
    types = {}
    for m in re.finditer(r"}\s*(SpriteScript_([0-9a-f]{8}));\s*extern\s+\1\s+(gEffect(\w+)Script);",
                         uncommented(header)):
        if (names.eur.address_of.get(m[3]) == ("main", int(m[2], 16)) and names.name(m[3]) == m[3]
                and f"SpriteScript_{m[4]}" not in header):
            types[m[1]] = f"SpriteScript_{m[4]}"
    return types


def translate(text: str, names: Names, module: str, own_headers: set[str],
              header: bool = False, depth: int = 1, near: Near = ()) -> tuple[str, list[str]]:
    """Translate one source or header; returns the text and the names without a counterpart."""
    symbols = names.eur.address_of

    def code_words(source: str) -> Counter:
        return Counter(w for i, p in enumerate(PIECES.split(source)) if not i % 2 for w in WORD.findall(p))

    def new_word(w: str) -> str | None:
        if w in symbols:
            return names.name(w)
        new = names.placed(w, module, near)
        if new and new != w and PLACEHOLDER.match(w):       # the region may have a real name there
            label = names.other.symbol_at.get((overlay_in(w) or module, int(NAME_ADDRESS.search(new)[0], 16)), "")
            return label if WORD.fullmatch(label) else new
        return new

    count = code_words(text)
    new = {w: new_word(w) for w in count}
    unknown = {w for w in count if new[w] is None}
    stale = {w for w in unknown if w in symbols or PLACEHOLDER.match(w)}
    if stale:       # a declaration nobody uses is no reason to refuse the file
        def drop(m: re.Match) -> str:
            here = code_words(m[0])
            gone = [w for w in here if w in stale and (header or here[w] == count[w])]
            return without_declarators(m[0], set(gone)) if gone else m[0]
        text = edit_declarations(text, [(m.start(), m.end(), drop(m)) for m in EXTERN.finditer(text)])
        unknown &= set(code_words(text))
    pieces = PIECES.split(reach_own(text, own_headers, names, depth))
    pieces[::2] = [WORD.sub(lambda m: new.get(m[0]) or m[0], piece) for piece in pieces[::2]]
    pieces[1::2] = [translate_comment(p, names, module, near) if p[0] == "/" else p for p in pieces[1::2]]
    return "".join(pieces).lstrip("\n"), sorted(unknown)


def reach_own(text: str, own_headers: set[str], names: Names, depth: int) -> str:
    """Lead `#include "game/x.h"` to the region's own x.h; `depth` folders lie between the file and src/<region>.

    <game/x.h> becomes "../game/x.h": the compiler looks for a name in angle brackets only in include/.
    """
    if "include" in text:
        for m in reversed(list(INCLUDE.finditer(uncommented(text)))):
            if own := own_include(m[1], own_headers):
                text = (text[:m.start(1) - 1] + '"' + "../" * depth + names.elsewhere.get(own, own) + '"'
                        + text[m.end(1) + 1:])
    return text


def own_include(name: str, own_headers: set[str]) -> str:
    """The one of `own_headers` in include/ that this include reaches, as "game/x.h", or nothing.

    However the path is written: with a dot, two slashes, backslashes, capitals, or up and down again.
    """
    plain = re.sub(r"^(?:\.\./)+include/", "", posixpath.normpath(name.replace("\\", "/")).lower())
    return plain if plain in own_headers else next((own for own in own_headers if own.lower() == plain), "")


def european_includes(files: dict[str, str], own_headers: set[str]) -> list[str]:
    """The files of the region that still reach a header of EUR of which the region has its own, or that hide it."""
    macro = re.compile(r"^[ \t]*#[ \t]*include\b(?![ \t]*[\"<])", re.M)
    hint = re.compile(r"include\b(?![ \t]*[\"<])")          # quick; a comment may stand before the directive
    return [f"{path}: {own}" for path, text in sorted(files.items())
            for name in includes(text) if (own := own_include(name, own_headers))] + [
        f"{path}: an include through a macro, which perhaps" for path, text in sorted(files.items())
        if hint.search(text) and macro.search(uncommented(text.replace("\\\n", "")))]


def follow_types(text: str, old: str, new: str, names: Names, module: str) -> str:
    """A file that stays takes over the new address in the name of a type.

    `old` and `new` are the headers it includes, before and after. Only a word counts that they no
    longer have, and only if they have the one that takes its place.
    """
    known = set(WORD.findall(new))
    gone = {w for w in WORD.findall(old) if NAME_ADDRESS.search(w) and w not in known
            and not PLACEHOLDER.match(w) and w not in names.other.address_of}
    moved = {w: there for w in gone if (there := names.placed(w, module)) in known}
    if not moved:
        return text
    pieces = PIECES.split(text)
    pieces[::2] = [substitute(p, moved) for p in pieces[::2]]
    return "".join(pieces)


RECORD = re.compile(r"typedef\s+struct(?:\s+\w+)?\s*\{([^{}]+)\}\s*(\w+)\s*;")


def follow_members(text: str, old: str, new: str) -> str:
    """A file that stays takes over the new names of fields, if nothing else changed in their record.

    `old` and `new` are the headers it includes, before and after. A variable whose name also stands in a
    declaration with another record that has the old field stays as it is. That search goes by a pattern and can
    miss a declaration. The caller's comparison of the bytes and of what they refer to is the safeguard: a field
    taken for one of another record is mostly unknown to the compiler or lies elsewhere. It does not see a wrong
    name that leaves the code as it is, as in `sizeof p->count`.
    """
    records = {m[2]: re.findall(r"\w+|\S", m[1]) for m in RECORD.finditer(uncommented(new))}
    pieces = PIECES.split(text)
    code = re.sub(r"\b(?:const|volatile|restrict)\b", " ", "\n".join([*pieces[::2], uncommented(new)]))
    every, typed = {m[2]: set(WORD.findall(m[1])) for m in RECORD.finditer(code)}, defaultdict(set)
    for record, other in re.findall(r"\btypedef\s+(\w+)[\s*]+(\w+)\s*;", code):     # typedef U *UPtr;
        if record in every:
            every[other] = every[record]
    for m in re.finditer(r"\b(\w+)(?=[\s*]+(\w+)\b)", code):
        typed[m[2]].add(m[1])
    for m in re.finditer(r"\b(\w+)(?=[\s*]+\w+\b((?:=\s*(?:\([^()]*\)\s*)?\{(?:[^{}]|\{[^{}]*\})*\}|[^;{])*))", code):
        if m[1] in every:
            for name in re.findall(r",[\s*]*(\w+)\b(?![\s*]+\w)", m[2]):
                typed[name].add(m[1])
    moved = {}
    for m in RECORD.finditer(uncommented(old)):
        before, after = re.findall(r"\w+|\S", m[1]), records.get(m[2], [])
        fields = {a: b for a, b in zip(before, after, strict=False) if a != b}
        if len(before) == len(after) and all(WORD.fullmatch(w) for pair in fields.items() for w in pair):
            for pointer, name in re.findall(rf"\b{m[2]}\s+(\*?)\s*(\w+)\b", code):
                moved |= {(name, "->" if pointer else ".", a): b for a, b in fields.items()
                          if not any(a in every.get(other, ()) for other in typed[name] - {m[2]})}
    pieces[::2] = [re.sub(r"\b(\w+)(->|\.)(\w+)\b", lambda m: m[1] + m[2] + moved.get(m.groups(), m[3]), p)
                   for p in pieces[::2]]
    return "".join(pieces)


# --------------------------------------------------------------------------- compile and compare

def compiler_setup(root: Path) -> tuple[list[str], dict[str, tuple[str, str]]]:
    """The flags and the compiler of each source suffix, read from configure.py (it has no importable form)."""
    text = (root / "tools/configure.py").read_text(encoding="utf-8")
    values: dict[str, object] = {}
    for node in ast.parse(text).body:
        if isinstance(node, ast.Assign) and isinstance(node.targets[0], ast.Name):
            value = node.value
            if isinstance(value, ast.Call) and getattr(value.func, "attr", "") == "join" and value.args:
                value = value.args[0]
            try:
                values[node.targets[0].id] = ast.literal_eval(value)
            except ValueError:
                continue
    tiers = {values[f"{t}_C_SUFFIX"]: values[f"{t}_MWCC_VERSION"] for t in ("LEGACY_SP3", "THUMB", "LEGACY", "SP1P2")}
    tiers = {suffix: (version, "-lang=c99") for suffix, version in tiers.items()}
    tiers[".cpp"] = (values["MWCC_VERSION"], "-lang=c++")
    tiers[".c"] = (values["MWCC_VERSION"], "-lang=c99")
    return shlex.split(" ".join(values["CC_FLAGS"])), tiers


def compile_unit(root: Path, shadow: Path, region: str, path: str, text: str | None) -> Path | str:
    """Compile `text` as `path` inside the shadow tree; returns the object or the compiler's message.

    Without a text, compile the file where it lies, so that it finds its headers as in the build.
    """
    if root not in SETUP:
        SETUP[root] = compiler_setup(root)
    flags, tiers = SETUP[root]
    source = shadow / path
    source.parent.mkdir(parents=True, exist_ok=True)
    built = source.with_name(source.name + ".o")
    if text is None:
        source = root / path
    else:
        source.write_text(text, encoding="utf-8", newline="\n")
    built.unlink(missing_ok=True)
    version, language = next(v for suffix, v in tiers.items() if path.endswith(suffix))
    includes = [root / "include", *(p for p in sorted((root / "libs").glob("*/include")))]
    command = [*shlex.split(os.environ.get("WINE", "")), str(root / "tools/mwccarm" / version / "mwccarm.exe"),
               *flags, *(x for i in includes for x in ("-i", str(i))), language, "-d", region,
               "-c", str(source), "-o", str(built)]
    done = subprocess.run(command, capture_output=True, text=True, errors="replace", cwd=root, check=False)
    return built if built.is_file() else (done.stdout + done.stderr).strip()[:600] or "no output"


SETUP: dict[Path, tuple[list[str], dict[str, tuple[str, str]]]] = {}


@dataclass
class Built:
    images: dict[str, bytearray] = field(default_factory=dict)
    align: dict[str, int] = field(default_factory=dict)
    defines: list[tuple[str, str, int, int]] = field(default_factory=list)  # name, section, offset, data size
    locals: list[tuple[str, str, int, int]] = field(default_factory=list)


def read_built(path: Path) -> Built:
    """Bytes of the allocated sections, laid out as check_references.read_object lays out its offsets."""
    buf = path.read_bytes()
    table, = struct.unpack_from("<I", buf, 0x20)
    entry, count, names_at = struct.unpack_from("<HHH", buf, 0x2E)
    sections = [struct.unpack_from("<10I", buf, table + i * entry) for i in range(count)]

    def text(strings: int, at: int) -> str:
        start = sections[strings][4] + at
        return buf[start:buf.index(b"\0", start)].decode("latin1")

    built = Built()
    places = []
    names = [text(names_at, s[0]) for s in sections]
    for name, (_n, kind, flags, _a, offset, size, _l, _i, align, _e) in zip(names, sections, strict=True):
        place = 0
        if flags & 2 and size:
            image = built.images.setdefault(name, bytearray())
            image.extend(bytes(-len(image) % max(align, 1)))
            place = len(image)
            image.extend(buf[offset:offset + size] if kind == 1 else bytes(size))
            built.align[name] = max(built.align.get(name, 1), align)
        places.append(place)
    for section in sections:
        if section[1] == 2:
            for at in range(section[4], section[4] + section[5], 16):
                name, value, size, info, _other, index = struct.unpack_from("<IIIBBH", buf, at)
                if info >> 4 in (0, 1) and 0 < index < count:
                    data = info & 15 == 1 and sections[index][2] & 2 and value + size <= sections[index][5]
                    if info >> 4 == 1 or data:
                        entries = built.defines if info >> 4 else built.locals
                        entries.append((text(section[6], name), names[index], places[index] + value, size if data else 0))
    return built


NameUse = tuple[str, int, tuple[str, int], tuple[str, int]]    # section, offset, original and built symbol + addend


def name_uses(region: Region, module: str, ranges: Ranges, built: ObjectRelocs,
              blocks: list[tuple[int, int]]) -> dict[tuple[str, int], tuple[NameUse, tuple[int, int]]]:
    """Where a table says "block + offset" for the label of a packed file name, and in which block.

    This only finds the places. Whether they hold is for file_name_blocks.py to say, see list_names().
    """
    found = {}
    for section, (start, end) in ranges.items() if module == "main" else ():
        if section not in file_name_blocks.DATA_KINDS or section in built.code:
            continue
        refs = built.relocs.get(section, {})
        for at, kind, to, add, target in region.relocs_in(module, start, end):
            ref, label = refs.get(at - start), region.symbol_at.get(("main", to))
            if ref is None or ref.type != R_ARM_ABS32 or not ref.external or (kind, add, target) != ("load", 0, "main"):
                continue
            for first, last in blocks:
                if (label and first < to < last and region.address_of.get(ref.target) == ("main", first)
                        and first + ref.addend == to):
                    found[section, at - start] = ((section, at - start, (label, 0), (ref.target, ref.addend)),
                                                  (first, last))
    return found


def differences(region: Region, objects: list, module: str, ranges: Ranges, built_path: Path,
                blocks: list[tuple[int, int]] = ()) -> list[str]:
    """Everything that sets a compiled file apart from the original at `ranges`."""
    built = read_built(built_path)
    compiled = read_object(built_path)
    relocs = compiled.relocs
    names_used = name_uses(region, module, ranges, compiled, blocks)
    aims = {ref.target for s in ranges for ref in relocs.get(s, {}).values()}
    out = [f"section {s} is not registered" for s in built.images      # unused constants are not linked
           if s not in ranges and (s != ".rodata" or s in aims)]
    for section, (start, end) in ranges.items():
        image = built.images.get(section)
        if image is None:
            out.append(f"no section {section}")
            continue
        slack = {".text": 0, ".init": 0, ".bss": 31}.get(section, 3)      # up to the alignment of what follows
        if slack == 3 and not any((module, i) in region.symbol_at for i in range(start + len(image), end)):
            slack = 31          # if it is all zero; check_gaps() looks at what follows
        if not 0 <= end - start - len(image) <= slack:
            out.append(f"{section} has 0x{len(image):x} bytes, the original 0x{end - start:x}")
            continue
        if start % built.align[section]:
            out.append(f"{section} at 0x{start:08x} is not aligned to {built.align[section]}")
        if section == ".bss":
            continue
        image.extend(bytes(end - start - len(image)))
        original = bytearray(region.original(module, start, end, mask=False))
        wanted = {r[0] - start: r for r in region.relocs_in(module, start, end)}
        have = relocs.get(section, {})
        # What is_link_constant() reads of the original object: its functions and its bytes.
        inside = [(a - start, a - start + size, region.symbol_at.get((module, a), ""))
                  for a, size in region.functions.get(module, ()) if start <= a < end]
        code = ObjectRelocs({}, {section: inside}, {section: [(0, bytes(original))]}, set(), {}, {},
                            executable={section} if inside else set())
        for at in sorted(set(wanted) | set(have)):
            if at not in wanted and is_link_constant(code, compiled, section, at):
                for data in (image, original):
                    data[at:at + 4] = bytes(4)
                continue
            if at not in have or at not in wanted:
                out.append(f"{section}+0x{at:x}: missing reference to {wanted[at][4]} 0x{wanted[at][2]:08x}"
                           if at in wanted else f"{section}+0x{at:x}: extra reference to {have[at].target}")
                continue
            _from, kind, to, add, target_module = wanted[at]
            built_ref = have[at]
            modules = modules_of(target_module)
            if (modules[0], to) not in region.symbol_at and (modules[0], to - 1) in region.symbol_at:
                to -= 1             # a pointer to Thumb code is odd, its symbol is not
            names = {n for m in modules[:1] if (n := region.symbol_at.get((m, to)))}    # dsd takes the first too
            loads = built_ref.type == R_ARM_ABS32
            if built_ref.target in ranges:
                there = ranges[built_ref.target][0] + built_ref.addend
                same = there == to + add if loads else there & ~1 in (to & ~1, (to & ~1) - 8)
            else:
                same = built_ref.target in names and (built_ref.addend == add or not loads)
            if not same:
                base = region.address_of.get(built_ref.target)
                original_name = next(iter(names), f"{target_module} 0x{to:08x}")
                if (section, at) in names_used or any(
                        o.accepts(original_name, add, built_ref.target, built_ref.addend) for o in objects):
                    pass
                elif base and loads and base[1] + built_ref.addend == to + add:
                    out.append(f"object {built_ref.target}+0x{built_ref.addend:x} is {original_name}")
                else:
                    out.append(f"{section}+0x{at:x}: refers to {built_ref.describe()}, the original to {original_name}")
            for data in (image, original):
                blank(data, at, kind)
        if image != original:
            words = sum(image[i:i + 4] != original[i:i + 4] for i in range(0, len(image), 4))
            out.append(f"{section}: {words} words differ")
    for name, section, offset, _size in built.defines:
        if section in ranges and name in region.address_of:
            mask = ~1 if section in (".text", ".init") else -1
            if region.address_of[name][1] & mask != (ranges[section][0] + offset) & mask:
                out.append(f"defines {name} at the wrong place")
        elif section in ranges and (there := region.symbol_at.get((module, ranges[section][0] + offset))):
            out.append(f"defines {name}, which the region calls {there}")
    return out


# --------------------------------------------------------------------------- planning

@dataclass
class Port:
    source: str                         # EUR path
    module: str
    size: int                           # bytes of code
    target: str = ""
    ranges: Ranges = field(default_factory=dict)
    text: str = ""
    refers: set[str] = field(default_factory=set)        # names it takes from other files
    defines: set[str] = field(default_factory=set)
    same_code: bool = False             # the original code of both regions is equal
    problems: list[str] = field(default_factory=list)
    replaces: list[str] = field(default_factory=list)
    data_size: int = 0                  # all EUR sections of a data-only file, even if it has no place
    data_objects: Ranges = field(default_factory=dict)  # global data name -> compiled extent in the region
    name_uses: list[tuple[NameUse, tuple[int, int]]] = field(default_factory=list)  # and the block of file names
    aligned: dict[str, int] = field(default_factory=dict)       # section -> its alignment
    ends: dict[str, int] = field(default_factory=dict)          # section -> where it ends, if that is far from the entry's end


def check_gaps(good: list[Port]) -> None:
    """More than 3 empty bytes at the end of an entry are only there because the next file starts on a border."""
    starts = {(p.module, section, a): p.aligned.get(section, 1) for p in good for section, (a, _) in p.ranges.items()}
    for port in good:
        for section, end in port.ends.items():
            border = starts.get((port.module, section, port.ranges[section][1]), 1)
            if end + -end % border != port.ranges[section][1]:
                port.problems.append(f"what follows its {section} does not start on the border that explains the gap")


def regional_blocks(root: Path, names: Names) -> list[tuple[int, int]]:
    """The blocks of packed file names: those the region lists, and EUR's at their proven places.

    The first and the last name must have a proven twin. The end is where the last text ends in the
    region's own original, never EUR's length. list_names() has them verified before they count.
    """
    base, image = names.other.images.get("main", (0, b""))
    found = [(b.start, b.end) for b in file_name_blocks.load(root, names.other.name).blocks]
    for block in file_name_blocks.load(root, "eur").blocks:
        first, last = (names.map.get(("main", at), ("", 0)) for at in (block.start, max(block.names)))
        if first[0] != "main" or last[0] != "main" or first[1] > last[1]:
            continue
        start, end = first[1], base + image.find(b"\0", last[1] - base) + 1
        if start < end and not any(start < b and a < end for a, b in found):
            found.append((start, end))
    return sorted(found)


def block_list(root: Path, names: Names, wanted: set[tuple[int, int]]) -> str:
    """The region's file_name_blocks.txt with these blocks. Its own lines stay; new ones get EUR's remarks."""
    path = root / "config" / names.other.name / file_name_blocks.FILE_NAME
    eur = (root / "config/eur" / file_name_blocks.FILE_NAME)
    source = eur.read_text(encoding="utf-8") if eur.is_file() else ""
    text = path.read_text(encoding="utf-8") if path.is_file() else ""
    listed = {tuple(int(a, 16) for a in line.split("\t")) for line in text.splitlines() if line.startswith("0x")}
    remarks = {}
    lines: list[str] = []
    for line in source.splitlines():
        if line.startswith("0x"):
            there = names.map.get(("main", int(line.split("\t")[0], 16)))
            remarks[there[1] if there else 0] = lines
            lines = []
        elif line.strip():
            lines.append(line)
        else:
            if not remarks and lines and not text:
                text = "\n".join(lines) + "\n\n"        # the general words at the top
            lines = []
    for start, end in sorted(wanted - listed):
        note = [WORD.sub(lambda m: (names.name(m[0]) or m[0]) if m[0] in names.eur.address_of else m[0], line)
                for line in remarks.get(start, ())]
        text += "\n".join([*note, f"0x{start:08x}\t0x{end:08x}"]) + "\n"
    return text


def list_names(root: Path, names: Names, good: list[Port], renames: dict[str, str], shadow: Path) -> str | None:
    """The region's list of blocks for the ports that need one, or None; a port that may not use its block falls out.

    file_name_blocks.py itself reads the list, the new names and the planned entries in a tree of their
    own, and judges each reference. Beyond that, the C file of a block must define it as one object, as
    names_of_block() in check_references.py wants it.
    """
    region = names.other.name
    users = [p for p in good if p.name_uses]
    if not users:
        return None
    main = root / "config" / region / "arm9"
    planned = planned_delinks({"main": main}, good, names)
    with tempfile.TemporaryDirectory() as temporary:
        tree = Path(temporary)
        config, image = tree / "config" / region, tree / "extract" / region / "arm9"
        for folder in (config / "arm9", image):
            folder.mkdir(parents=True)
        for name in ("arm9.bin", "arm9.yaml"):
            (image / name).write_bytes((root / "extract" / region / "arm9" / name).read_bytes())
        symbols = (main / "symbols.txt").read_text(encoding="utf-8")
        (config / "arm9/symbols.txt").write_text(renamed_symbols(symbols, renames), encoding="utf-8", newline="\n")
        delinks = planned.get(main / "delinks.txt") or (main / "delinks.txt").read_text(encoding="utf-8")
        (config / "arm9/delinks.txt").write_text(delinks, encoding="utf-8", newline="\n")
        for block in sorted({block for p in users for _use, block in p.name_uses}):
            # Alone, so that a block that fails takes only its own tables along.
            (config / file_name_blocks.FILE_NAME).write_text("0x{:08x}\t0x{:08x}\n".format(*block), encoding="utf-8")
            try:
                verified = file_name_blocks.load(tree, region)
                why = block_owner_problem(verified.blocks[0], good, shadow)
            except file_name_blocks.FileNameBlocksError as error:
                verified, why = None, str(error)
            for port in users:
                for (section, at, original, built), there in port.name_uses:
                    if there == block and (why or not verified.accepting(port.target, section, at, original, built)):
                        port.problems.append(f"the file names at 0x{block[0]:08x} do not allow {built[0]}+0x{built[1]:x}"
                                             f" for {original[0]}: {why or 'this is no name or no table'}")
                        break
        if any(p.problems for p in users):
            return None
        text = block_list(root, names, {block for p in users for _use, block in p.name_uses})
        (config / file_name_blocks.FILE_NAME).write_text(text, encoding="utf-8", newline="\n")
        try:
            file_name_blocks.load(tree, region)         # with the lines that the region had before
        except file_name_blocks.FileNameBlocksError as error:
            for port in users:
                port.problems.append(f"the new list of file names is wrong: {error}")
            return None
    return text


def block_owner_problem(block: file_name_blocks.Block, good: list[Port], shadow: Path) -> str:
    """Why the new C file of a block does not define it as check_references.py wants, or nothing."""
    owner = next((p for p in good if p.target == block.owner), None)
    if owner is None or not (shadow / (owner.target + ".o")).is_file():
        return f"{block.owner} is no port of this run"
    names = names_of_block(read_object(shadow / (owner.target + ".o")), block)
    if any(use[3][0] not in names for p in good for use, there in p.name_uses if there == (block.start, block.end)):
        return f"{block.owner} does not define all of it as one object"
    return ""


def target_path(source: str, region: Region, names: Names, module: str, renames: dict[str, str],
                existing: str | None, ranges: Ranges | None = None) -> str:
    folder, _, file = source.removeprefix("src/").rpartition("/")
    stem, extension = os.path.splitext(file)
    stem, routing = split_routing_suffix(stem)
    # The region's file keeps its name, unless it is only a part of an EUR file with a name of its own.
    part = (ranges is not None and existing in region.units and region.units[existing][1] != ranges
            and stem not in names.eur.address_of and not NAME_ADDRESS.search(stem))
    if existing and not existing.endswith(".s") and not part:
        old, _ = split_routing_suffix(os.path.splitext(os.path.basename(existing))[0])
        new = renames.get(old, old)
    else:
        new = names.name(stem) if stem in names.eur.address_of else None
        new = new or names.placed(stem, module, near_ranges(names.eur.units.get(source, (module, {}))[1], ranges or {}))
    return f"src/{region.name}/{folder}/{new}{routing}{extension}" if new else ""


def near_ranges(ranges: Ranges, there: Ranges) -> list[tuple[int, int, int]]:
    """For Names.placed(): where the sections of an EUR file lie in the region."""
    return [(a, b, there[section][0]) for section, (a, b) in ranges.items() if section in there]


def regional_call(text: str, names: Names, key: Key, there: Key, size: int) -> str:
    """Translate a known exception only where the same caller also makes the ordinary call."""
    def calls(region: Region, start: Key) -> dict[int, Key]:
        return {i - start[1]: (m, target) for i, kind, target, add, m in
                region.relocs_in(*start, start[1] + size) if kind == "arm_call" and not add}

    caller = names.eur.symbol_at.get(key)
    for function, callee in CALLS_ANOTHER:
        if caller != function or callee not in names.eur.address_of:
            continue
        ours, theirs = calls(names.eur, key), calls(names.other, there)
        sites = [i for i, target in ours.items() if target == names.eur.address_of[callee]]
        if ours.keys() != theirs.keys() or len(sites) != 1:
            continue
        target = theirs[sites[0]]
        if not any(i != sites[0] and names.map.get(k) == theirs[i] == target for i, k in ours.items()):
            continue
        old, new = names.name(callee), names.other.symbol_at.get(target)
        if old and new and WORD.fullmatch(new):
            pattern = re.compile(r"\b" + old + r"(?=\s*\()")
            pieces = PIECES.split(text)
            if sum(len(pattern.findall(piece)) for piece in pieces[::2]) == 1:
                pieces[::2] = [pattern.sub(new, piece) for piece in pieces[::2]]
                return "".join(pieces)
    return text


def separate_path(port: Port, region: Region, label: str, name: str, size: int) -> str:
    """Pull one path out of a packed group. The model lists build their strings with macros."""
    text = port.text
    start = port.ranges[".data"][0]

    def original(path: str) -> bool:
        data = path.encode() + b"\0"
        return len(data) < size and region.original(port.module, start, start + len(data), False) == data

    pair = re.search(r'^static char ' + name + r'\[\]\[sizeof\("([^"\\]+)"\)\] = \{\s*"\1",\s*"([^"\\]+)",\s*};',
                     text, re.M)
    if pair:
        width = len(pair[1].encode()) + 1
        second = region.symbol_at.get((port.module, start + width))
        if (not original(pair[1]) or size != 2 * width or not second or not WORD.fullmatch(second)
                or len(pair[2].encode()) + 1 != width or second in WORD.findall(text)):
            return text
        lines = f'char {label}[] = "{pair[1]}";\nchar {second}[] = "{pair[2]}";'
        first = text.index("static char ")
        result = text[:first] + lines + "\n" + text[first:pair.start()] + text[pair.end():]
        return result.replace(name + "[0]", label).replace(name + "[1]", second)

    group = re.search(r"^static struct \{\n([^{}]*)\} " + name + r" = \{\n([^{}]*)\};", text, re.M)
    if not group:
        return text
    direct = re.match(r'    MODEL_PATHS\("(\w+)"\) (\w+);\n', group[1])
    if direct:
        files = re.search(r'#define MODEL_FILES\(name\) \{ "([^"]*)" name "([^"]*)", name "([^"]+)" \}', text)
        initial = f'    MODEL_FILES("{direct[1]}"),\n'
        if not files or not group[2].startswith(initial):
            return text
        path = files[1] + direct[1] + files[2]
        fields = {"model": direct[1] + files[3]}
        body = group[1][direct.end():]
        values = group[2][len(initial):]
        member = name + "." + direct[2]
        result = text.replace(member + ".archive", label).replace(member + ".model", name + ".model")
    else:
        # Expand just the first ordinary MODEL row in the list of popup models.
        use = re.fullmatch(r"    (\w+)\(PATHS, EXTRA_PATH, EXTRA_PATH\)\n", group[1])
        if not use or group[2] != f"    {use[1]}(FILES, COLOUR_FILES, MATRIX_FILES)\n":
            return text
        row = re.search(r"#define " + use[1] + r"\(MODEL, COLOUR, MATRIX\) \\\n(    MODEL\(" + name
                        + r", (\w+)\) \\\n)", text)
        files = re.search(r'#define FILES\(group, id\) \{ "([^"]*)" #id "([^"]*)", #id "([^"]+)", #id "([^"]+)" \},', text)
        entry = re.search(r"#define ENTRY\(paths, colour, matrix\) \\\n    \{ paths.archive, paths.model, paths.nodes,"
                          r" colour, matrix(.*)\n", text)
        if not row or not files or not entry:
            return text
        path = files[1] + row[2] + files[2]
        fields = {"model": row[2] + files[3], "nodes": row[2] + files[4]}
        body, values = group[1], group[2]
        use_line = f"    {use[1]}(MODEL, COLOUR, MATRIX)\n"
        first = f"    {{ {label}, {name}.model, {name}.nodes, 0, 0{entry[1]}\n"
        result = text.replace(row[1], "", 1).replace(use_line, first + use_line, 1)
    if not original(path):
        return text
    members = "".join(f'    char {field}[sizeof("{value}")];\n' for field, value in fields.items())
    strings = "".join(f'    "{value}",\n' for value in fields.values())
    replacement = (f'char {label}[] = "{path}";\nstatic struct {{\n{members}{body}}} {name} = {{\n'
                   f'{strings}{values}}};')
    return result.replace(group[0], replacement, 1)


def export_base(port: Port, region: Region, built: Built) -> str:
    """Give the first private object its required global name, then compile and check again.

    A path name can be given to one string, never to a group containing it.
    """
    if set(port.ranges) != {".data"}:
        return port.text
    start, end = port.ranges[".data"]
    label = region.symbol_at.get((port.module, start))
    first = [(name, size) for name, section, at, size in built.locals
             if section == ".data" and not at and 0 < size <= end - start]
    if not label or len(first) != 1 or label in WORD.findall(port.text):
        return port.text
    name, size = first[0]
    if not WORD.fullmatch(name):
        return port.text
    single = re.search(r'^static char ' + name + r'\[\] = "([^"\\\n]*)";', port.text, re.M)
    group = re.search(r"^static struct \{[^{}]+\} " + name + r" = \{", port.text, re.M)
    if single and len(single[1].encode()) + 1 == size and (label.startswith("gPath_") or PLACEHOLDER.fullmatch(label)):
        at = single.start()
    elif group and PLACEHOLDER.fullmatch(label):
        at = group.start()
    elif label.startswith("gPath_"):
        return separate_path(port, region, label, name, size)
    else:
        return port.text
    pieces = PIECES.split(port.text[:at] + port.text[at + len("static "):])
    pieces[::2] = [substitute(p, {name: label}) for p in pieces[::2]]
    return "".join(pieces)


def split_pairs(port: Port, region: Region) -> str:
    """Preserve a regional break in a table of short pairs only at the named index."""
    if set(port.ranges) != {".rodata"}:
        return port.text
    start, end = port.ranges[".rodata"]
    text = port.text
    decl = re.search(r"^const short ((\w+_From)(\d+))\[\]\[2\] = \{\n", text, re.M)
    if not decl or region.symbol_at.get((port.module, start)) != decl[1]:
        return text
    pairs = list(re.finditer(r"\{\s*-?\d+,\s*-?\d+\s*\}", text))
    if len(pairs) * 4 != end - start:
        return text
    for i, pair in enumerate(pairs[1:], 1):
        name = decl[2] + str(int(decl[3]) + i)
        if region.symbol_at.get((port.module, start + 4*i)) == name:
            return text[:pair.start()].rstrip() + "\n};\n\nconst short " + name + "[][2] = {\n    " + text[pair.start():]
    return text


def regional_count(text: str, old: str) -> str:
    """Keep a regional literal multiplier in an otherwise unchanged call, e.g. a tile count."""
    lines = uncommented(text).splitlines(keepends=True)
    previous = uncommented(old)
    candidates = []
    at = 0
    for i, line in enumerate(lines):
        match = re.match(r"^\s*([A-Z_][A-Z_0-9]*)\s*\*\s*\w+.*\);", line)
        if match and 0 < i < len(lines) - 1 and "(" in lines[i - 1] and lines[i + 1].strip():
            left = lines[i - 1] + line[:match.start(1)]
            right = line[match.end(1):] + lines[i + 1]
            for value in re.findall(re.escape(left) + r"(\d+)" + re.escape(right), previous):
                candidates.append((at + match.start(1), at + match.end(1), value))
        at += len(line)
    if len(candidates) == 1:
        start, end, value = candidates[0]
        return text[:start] + value + text[end:]
    return text


def constructor_slot(names: Names, module: str, ranges: Ranges) -> Key | None:
    """The same slot of equal constructor lists must point at the mapped initialiser of this file."""
    a, b = ranges[".ctor"]
    first, end = names.eur.sections[module][".ctor"]
    start, stop = names.other.sections.get(module, {}).get(".ctor", (0, 0))
    there = start + a - first
    if b - a != 4 or stop - start != end - first or ".init" not in ranges:
        return None
    init = module, ranges[".init"][0]
    twin = names.map.get(init)
    if (twin and names.eur.relocs_in(module, a, b) == [(a, "load", init[1], 0, module)]
            and names.other.relocs_in(module, there, there + 4) == [(there, "load", twin[1], 0, module)]
            and (module, there) not in names.map.values()):
        return module, there
    return None


def plan_unit(root: Path, source: str, names: Names, equal: dict[Key, Key], similar: dict[Key, Key],
              owner: dict[Key, str], renames: dict[str, str], own_headers: set[str]) -> Port:
    eur, region = names.eur, names.other
    module, ranges = eur.units[source]
    code = ".text" if ".text" in ranges else ".init"        # start-up code has a file of its own
    start, end = ranges.get(code, (0, 0))
    port = Port(source, module, end - start)
    if not port.size:
        port.data_size = sum(b - a for a, b in ranges.values())
    functions = [a for a, _s in eur.functions[module] if start <= a < end]
    places = [(equal.get((module, a)) or similar.get((module, a)) or ("", None))[1] for a in functions]
    port.same_code = all((module, a) in equal for a in functions)
    if end:
        if not functions or functions[0] != start or None in places:
            port.problems.append("no twin")
            return port
        if any(there - places[0] != a - start for a, there in zip(functions, places, strict=True)):
            port.problems.append("the functions do not lie together")
            return port
        port.ranges[code] = (places[0], places[0] + port.size)
    for section, (a, b) in ranges.items():
        if section != code:
            there = names.map.get((module, a))
            if there is None and section == ".ctor":
                there = constructor_slot(names, module, ranges)
            if there is None:
                port.problems.append(f"its {section} has no proven place")
                return port
            low, high = region.sections.get(module, {}).get(section, (0, 0))
            if there[0] != module or not low <= there[1] < there[1] + b - a <= high:
                port.problems.append(f"outside the region's {section}")
                return port
            port.ranges[section] = (there[1], there[1] + b - a)
    port.text, unknown = translate((root / source).read_text(encoding="utf-8"), names, module, own_headers,
                                   depth=source.count("/") - 1, near=near_ranges(ranges, port.ranges))
    port.target = target_path(source, region, names, module, renames,
                              owner.get((module, next(iter(port.ranges.values()))[0])), port.ranges)
    if not port.target:
        unknown.append(f"{split_routing_suffix(os.path.splitext(os.path.basename(source))[0])[0]} (the file's own)")
    if unknown:
        port.problems.append("unknown names " + " ".join(unknown))
    elif port.same_code and len(functions) == 1:
        port.text = regional_call(port.text, names, (module, start), equal[module, start], port.size)
    return port


def check_paths(ports: list[Port]) -> None:
    """Two compilers must never write the same shadow file."""
    paths = Counter(os.path.normcase(p.target) for p in ports if not p.problems)
    for port in ports:
        if not port.problems and paths[os.path.normcase(port.target)] > 1:
            port.problems.append("another port has the same path")


def settle(root: Path, ports: list[Port], region: Region, renames: dict[str, str],
           inner: frozenset[str] = frozenset(), checked: frozenset[str] = frozenset()) -> list[Port]:
    """Keep ports that replace whole entries and define every name still needed.

    A name inside the entry of a file is defined only if that file says so; dsd defines the rest itself.
    So a port may not take a name that its holder lacks, nor hold a name that it lacks and others take.
    `inner` are the labels inside proven objects, `checked` the C files that the caller compiles if they stay.
    """
    known_words: dict[tuple[str, bool], set[str]] = {}
    check_paths(ports)
    labels = sorted((key, name) for name, key in region.address_of.items())
    readers = defaultdict(list)
    for module, relocs in region.relocs.items():
        for at, _kind, to, _add, there in relocs:
            for target in modules_of(there):
                if name := region.symbol_at.get((target, to)):
                    readers[name].append((module, at))
    interior = defaultdict(list)
    claims = defaultdict(list)
    for port in ports:
        if port.problems:
            continue
        for section, (a, b) in port.ranges.items():
            if not port.size:
                i = bisect_left(labels, ((port.module, a),))
                j = bisect_left(labels, ((port.module, b),))
                for key, name in labels[i:j]:
                    if name in port.defines:
                        continue
                    # A label in the middle of a relocated pointer cannot
                    # start another object. Still check every reader below.
                    inside_pointer = any(
                        kind == "load" and at % 4 == 0 and any(lo <= at and at + 4 <= hi
                                                               for lo, hi in port.data_objects.values())
                        for at, kind, *_ in region.relocs_in(port.module, key[1] - 3, key[1]))
                    if (key[1] > a and region.symbol_at.get(key) == name and not name.endswith("_alias")
                            and (key in region.ambiguous or re.fullmatch(r"data_(?:ov\d+_)?[0-9a-f]{8}", name)
                                 or name in readers or inside_pointer)):
                        interior[port.target].append(name)
                        continue
                    port.problems.append(f"nobody would define {name} inside {port.target}")
                    break
            claims[port.module, section].append((a, b, port))
    for rows in claims.values():
        last, end = None, 0
        for a, b, port in sorted(rows, key=lambda row: row[0]):
            if a < end:
                for conflict in (last, port):
                    conflict.problems.append("another port owns part of this range")
            if b > end:
                last, end = port, b

    def words(unit: str, labels: bool, text: str | None = None) -> set[str]:
        """The names in the code of a file, or only the labels of a listing. A new text is never cached: it can change."""
        if text is None and (unit, labels) in known_words:
            return known_words[unit, labels]
        code = code_of(unit, final_text(root, unit, region.name, renames) if text is None else text)
        found = set(re.findall(r"^\s*([\w.]+):", code, re.M)) if labels and unit.endswith(LISTING) else words_of(unit, code)
        if text is None:
            known_words[unit, labels] = found
        return found

    while True:
        good = settle_ranges(root, [p for p in ports if not p.problems], region, renames)
        gone = {u for p in good for u in p.replaces}
        stays = {u: entry for u, entry in region.units.items() if u not in gone}
        ported = {p.target: p for p in good}
        rows: dict[str, list[tuple[int, int, str]]] = defaultdict(list)
        for unit, (module, ranges) in [*stays.items(), *((p.target, (p.module, p.ranges)) for p in good)]:
            rows[module] += [(a, b, unit) for a, b in ranges.values()]
        for entries in rows.values():
            entries.sort()

        def holder(key: Key, rows: dict = rows) -> str | None:
            entries = rows[key[0]]
            i = bisect_left(entries, (key[1] + 1,)) - 1
            return entries[i][2] if i >= 0 and key[1] < entries[i][1] else None

        def missing(names: set[str], ported: dict = ported) -> list[tuple[str, str]]:
            out = []
            for name in names:
                unit = holder(region.address_of[name]) if name in region.address_of else None
                if unit is None:
                    continue
                if unit in ported and unit.endswith((".c", ".cpp")):
                    known = ported[unit].defines
                else:
                    known = words(unit, True, ported[unit].text if unit in ported else None)
                if name not in known:
                    out.append((name, unit))
            return sorted(out)

        bad = 0
        # A gap or a staying listing still needs the original name. A replacement
        # has passed differences(), so its actual relocations tell us what it needs.
        # A staying C file may reach a label inside a proven object from its base, as check_references.py
        # accepts. Then only its text tells whether it needs the name.
        # Repeat after every rejection: an old reader can come back.
        used = {name for p in good for name in p.refers}
        for unit in stays:
            used.update(words(unit, False))
        for port in good:
            for name in interior.get(port.target, ()):
                if name in used or any(unit not in ported and not (name in inner and unit in checked)
                                       for unit in map(holder, readers[name])):
                    port.problems.append(f"nobody would define {name} inside {port.target}")
                    bad += 1
                    break
        if bad:
            continue
        for port in good:
            for name, unit in missing(port.refers):
                if unit != port.target:
                    port.problems.append(f"nobody defines {name}, which lies in {unit}")
                    bad += 1
        # What dsd delinks itself, and the files that stay, take names from the ports.
        takers = [(f"the original in {module} at 0x{at:08x}", {name})
                  for name, sites in readers.items() for module, at in sites if holder((module, at)) is None]
        takers.extend((unit, words(unit, False)) for unit in stays)
        for taker, names in takers:
            for name, unit in missing(names):
                # A piece of a cut listing lacks only what the listing lacked before.
                if unit in ported and ported[unit].source.endswith((".c", ".cpp")) and not ported[unit].problems:
                    ported[unit].problems.append(f"nobody would define {name} any more, which {taker} takes")
                    bad += 1
        if not bad:
            return good


BSS_ITEM = re.compile(r"^[ \t]*\.global\s+(\w+)[ \t]*\n\1:[ \t]*\n(?:[ \t]*\.space\s+(0x[0-9a-f]+|\d+)\s*\n)?", re.M)


def cut_bss(text: str, start: int, end: int, taken: list[tuple[int, int]],
            defined: set[str] | None = None) -> list[tuple[int, int, str]] | None:
    """What is left of a plain .bss listing without the ranges `taken`; None if it cannot be cut there."""
    rest = re.sub(r"^\s*(?:;.*|\.bss)?\n", "", BSS_ITEM.sub("", text + "\n"), flags=re.M)
    left: list[tuple[int, int, str]] = []
    at = start
    edges = {start}
    for item in BSS_ITEM.finditer(text + "\n"):
        after = at + int(item[2] or "0", 0)
        if not any(a <= at < b for a, b in taken):
            if left and left[-1][1] == at:
                left[-1] = (left[-1][0], after, left[-1][2] + item[0])
            else:
                left.append((at, after, item[0]))
        elif item[1].endswith("_alias") and item[1] not in (defined or ()) and left and left[-1][1] == at:
            left[-1] = (left[-1][0], at, left[-1][2] + f"        .global {item[1]}\n{item[1]}:\n        .space 0x0\n")
        at = after
        edges.add(at)
    if rest.strip() or at != end or any(edge not in edges for r in taken for edge in r if start < edge < end):
        return None
    return [(a, b, f"; .bss from 0x{a:08x} to 0x{b:08x}: objects that no C file defines yet.\n\n        .bss\n\n{items}")
            for a, b, items in left]


def settle_ranges(root: Path, ports: list[Port], region: Region, renames: dict[str, str]) -> list[Port]:
    """Give each port the entries it replaces; drop one that would leave part of an entry uncovered.

    A `.s` listing of `.bss` objects is cut around the objects that C files now define; the pieces are new
    texts and so get the new names here.
    """
    pieces: dict[tuple[str, str], list[tuple[int, int, str]]] = defaultdict(list)
    for unit, (module, ranges) in region.units.items():
        for section, (a, b) in ranges.items():
            pieces[(module, section)].append((a, b, unit))
    for rows in pieces.values():
        rows.sort()

    def over(module: str, section: str, start: int, end: int) -> list[str]:
        rows = pieces[(module, section)]
        first = max(bisect_left(rows, (start,)) - 1, 0)
        return [unit for a, b, unit in rows[first:bisect_left(rows, (end,))] if a < end and start < b]

    while True:
        users: dict[str, list[Port]] = defaultdict(list)
        bad: set[int] = set()
        for port in ports:
            port.replaces = sorted({unit for section, (a, b) in port.ranges.items()
                                    for unit in over(port.module, section, a, b)})
            for unit in port.replaces:
                users[unit].append(port)
        cuts: list[Port] = []
        for unit, wanting in users.items():
            module, ranges = region.units[unit]
            if unit.endswith(".s") and set(ranges) == {".bss"}:
                text = substitute((root / unit).read_text(encoding="utf-8"), renames)
                uncut = [p for p in wanting if cut_bss(text, *ranges[".bss"], [p.ranges[".bss"]]) is None]
                for port in uncut:
                    port.problems.append(f"{unit} has no name where its .bss starts or ends")
                    bad.add(id(port))
                if uncut:
                    continue
                left = cut_bss(text, *ranges[".bss"], [p.ranges[".bss"] for p in wanting],
                               {name for p in wanting for name in p.defines})
                if left is not None:
                    cuts += [Port(unit, module, 0, unit if not i else f"{unit[:-2]}_{a:08x}.s", {".bss": (a, b)}, text,
                                  replaces=[unit]) for i, (a, b, text) in enumerate(left)]
                    continue
            for section, (a, b) in region.units[unit][1].items():
                at = a
                for x, y in sorted(p.ranges[section] for p in wanting if section in p.ranges):
                    at = max(at, y) if x <= at else at
                if (unit.endswith(".s") and section == ".data" and a < at < b and b % 32 == 0 and b - at < 32
                        and region.sections.get(module, {}).get(section, (0, 0))[1] == b
                        and not any((module, i) in region.symbol_at for i in range(at, b))
                        and not region.relocs_in(module, at, b)
                        and region.original(module, at, b, mask=False) == bytes(b - at)):
                    continue
                if at < b:
                    for port in wanting:
                        port.problems.append(f"{unit} also covers other code or data")
                        bad.add(id(port))
                    break
        # Check the final paths together. A rejected piece also rejects the ports that cut it.
        planned = ports + cuts
        paths = Counter(os.path.normcase(p.target) for p in planned)
        for p in planned:
            if paths[os.path.normcase(p.target)] > 1 or (p.target not in p.replaces and
                    (p.target in region.units or (root / p.target).exists())):
                for port in users[p.source] if p.source.endswith(".s") else [p]:
                    port.problems.append(f"another file already has this path: {p.target}")
                    bad.add(id(port))
        if not bad:
            return planned
        ports = [p for p in ports if id(p) not in bad]


def eur_headers(root: Path) -> list[str]:
    folders = [*(root / "src").glob("overlay*"), root / "src/main"]
    return sorted(p.relative_to(root).as_posix() for f in folders for p in f.rglob("*.h"))


def own_game_headers(root: Path, eur: Region, region: str = "") -> set[str]:
    """The headers of include/game that name EUR addresses, and those that include one of them.

    With `region` also those of which that region has its own, whatever they name.
    """
    text = {f"game/{p.name}": "".join(PIECES.split(p.read_text(encoding="utf-8"))[::2])
            for p in (root / "include/game").glob("*.h")}
    reached = {n: set(includes((root / "include" / n).read_text(encoding="utf-8"))) for n in text}

    def of_eur(word: str) -> bool:
        return word in eur.address_of or any(a <= int(at, 16) < b for at in NAME_ADDRESS.findall(word)
                                             for rows in eur.sections.values() for a, b in rows.values())

    own = {n for n, t in text.items() if any(of_eur(w) for w in WORD.findall(t))}
    if region:
        elsewhere = own_headers_elsewhere(root, region)
        own |= {n for n in text if n in elsewhere or (root / "src" / region / n).is_file()}
    while more := {n for n, inc in reached.items() if n not in own
                   and any(own_include(i, own) or own_include(f"game/{i}", own) for i in inc)}:
        own |= more
    return own


def own_headers_elsewhere(root: Path, region: str) -> dict[str, str]:
    """"game/x.h" -> the x.h that the region has written itself in the folder of a module, below src/<region>.

    It takes the place of EUR's include/game/x.h, so the region gets no second copy in its game folder.
    """
    top = root / "src" / region
    return {f"game/{p.name}": p.relative_to(top).as_posix() for p in sorted(top.rglob("*.h"))
            if p.parent != top / "game" and (root / "include/game" / p.name).is_file()
            and not (top / "game" / p.name).is_file() and is_own_header(p.read_text(encoding="utf-8"))}


def byte_pointer_macros(text: str, names: Names, objects: list[proven_objects.ProvenObject]) -> str:
    """Use an exact inner reference for a byte offset. Never infer a regional base from it."""
    if "extern unsigned char " not in text:
        return text
    plain = uncommented(text)
    counts = Counter(WORD.findall(plain))
    for obj in objects:
        if counts[obj.base] != 2 or names.name(obj.base):
            continue
        decl = re.search(r"^extern unsigned char (" + obj.base + r"\[(0x[0-9a-f]+|[1-9]\d*)\]);", plain, re.M)
        macro = re.search(r"^#define \w+ \((" + obj.base + r" \+ (0x[0-9a-f]+|[1-9]\d*))\)[ \t]*$", plain, re.M)
        if not decl or not macro or decl.end() >= macro.start() or int(decl[2], 0) != obj.end - obj.start:
            continue
        offset = int(macro[2], 0)
        labels = [n for n in obj.labels if obj.accepts(n, 0, obj.base, offset) and names.name(n)]
        if len(labels) == 1:
            label = labels[0]
            return (text[:decl.start(1)] + label + "[]" + text[decl.end(1):macro.start(1)]
                    + "&" + label + "[0]" + text[macro.end(1):])
    return text


def region_headers(root: Path, names: Names, own: set[str]) -> tuple[dict[str, str], list[str]]:
    """Path -> text of every header the region gets, and the ones that name something unmapped."""
    out, bad = {}, []
    region = names.other.name
    objects = proven_objects.load(root, "eur")
    for path in [*eur_headers(root), *sorted(f"include/{n}" for n in own)]:
        module = re.search(r"(?<=^src/overlay)\d{3}|(?<=ov)\d{3}(?=_[^/]*$)", path)
        source = byte_pointer_macros((root / path).read_text(encoding="utf-8"), names, objects)
        text, unknown = translate(source, names, f"ov{module[0]}" if module else "main", own,
                                  header=True, depth=path.count("/") - 1)
        place = path.replace("src/", "", 1)
        if path.startswith("include/"):
            name = path.removeprefix("include/")
            place = names.elsewhere.get(name, name)     # an own header is never written, only compared with this

            def include(m: re.Match, folder: str = os.path.dirname(place)) -> str:
                other = names.elsewhere.get(f"game/{m[2]}", f"game/{m[2]}")
                if f"game/{m[2]}" not in own:
                    return m[1] + other
                return m[1] + (m[2] if os.path.dirname(other) == folder else f"../{other}")
            text = re.sub(r'(#include\s+")(?:\./)*(\w+\.h)', include, text)
        target = f"src/{region}/{place}"
        out[target] = text
        bad += [f"{target}: {name}" for name in unknown]
    return out, bad


OWN_HEADER = "region_sync: this region's own header"


def is_own_header(text: str) -> bool:
    """Whether a header carries the mark, also when a comment breaks it over two lines."""
    return OWN_HEADER in re.sub(r"[\s*/]+", " ", text)


def without_own(root: Path, headers: dict[str, str]) -> dict[str, str]:
    """The new headers without those for which the region has written its own: EUR's text never replaces them."""
    return {path: text for path, text in headers.items() if not (root / path).is_file()
            or not is_own_header((root / path).read_text(encoding="utf-8"))}


def all_headers(root: Path, region: str, headers: dict[str, str], renames: dict[str, str]) -> dict[str, str]:
    """The new headers and those only the region has, like game/match_record.h: a run leaves these in place."""
    paths = {p.relative_to(root).as_posix(): p for p in (root / "src" / region).rglob("*.h")}
    return {path: substitute(p.read_text(encoding="utf-8"), renames) for path, p in paths.items()} | headers


INCLUDE = re.compile(r"""^[ \t]*[#.]?[ \t]*include[ \t]*["<]([^">]+)[">]""", re.M)


def eur_had(root: Path, path: str) -> bool:
    """The history of EUR knows this file. Without git, or without the whole history, nothing is known: False."""
    try:
        log = subprocess.run(["git", "log", "-1", "--format=%h", "--", path], cwd=root, capture_output=True, text=True)
    except OSError:
        return False
    return log.returncode == 0 and bool(log.stdout.strip())


def dropped_headers(root: Path, region: str, modules: set[str], headers: dict[str, str],
                    texts: dict[str, str | None]) -> tuple[list[str], dict[str, str]]:
    """The headers of these modules that an earlier run wrote, that EUR has no more and nobody includes.

    `headers` and `texts` are what the run writes, None for a file that it removes; every other file of
    the tree counts as it is on disk. A header stays if a file that stays includes it, however far away.
    It also stays, and is in the second result with that file, if a file names it in a way this function
    cannot follow: a macro, other upper and lower case, an include that leads nowhere.
    """
    disk = {p.relative_to(root).as_posix(): p for top in ("src", "include", "libs") for p in (root / top).rglob("*")
            if p.suffix.lower() in (".c", ".cc", ".cpp", ".s", ".h", ".hpp", ".inc")}
    written = {path: text for path, text in headers.items() if in_modules(path, modules)} | texts

    def text_of(path: str) -> str:
        text = written[path] if path in written else disk[path].read_text(encoding="utf-8", errors="replace")
        return (text or "").replace("\r\n", "\n")

    files = {path for path in disk.keys() | written.keys() if written.get(path, "") is not None}
    gone = {path for path in disk if path.startswith(f"src/{region}/") and path.endswith(".h") and in_modules(path, modules)
            and path not in headers and not is_own_header(text_of(path))
            and not any((root / eur).is_file() for eur in eur_paths(path, region))
            and any(eur_had(root, eur) for eur in eur_paths(path, region))}
    unclear: dict[str, str] = {}
    names = {os.path.basename(path).lower() for path in gone}
    code = {}                       # file -> its text without comments, only where one of the names stands in it
    for path in sorted(files) if gone else ():
        text = text_of(path).replace("\\\n", "")
        if any(name in text.lower() for name in names):
            text = "".join(" " if piece.startswith(("/*", "//")) else piece for piece in PIECES.split(text))
            code[path] = re.sub(r";.*", "", text) if path.lower().endswith(".s") else text
    libs = [p.relative_to(root).as_posix() for p in sorted((root / "libs").glob("*/include"))]
    while gone:
        used = set()
        for path, text in code.items():
            if path in gone:
                continue
            rest = text
            for m in INCLUDE.finditer(text):
                name = m[1].replace("\\", "/")
                found = {os.path.normpath(os.path.join(folder, name)).replace("\\", "/")
                         for folder in (os.path.dirname(path), "include", *libs, f"src/{region}", "")}
                used |= gone & found
                if found & files:       # it is known where this one leads
                    rest = rest.replace(m[0], "")
            for header in sorted(gone - used):
                if re.search(r"(?<!\w)" + re.escape(os.path.basename(header).lower()), rest.lower()):
                    used.add(header)
                    unclear[header] = path
        if not used:
            break
        gone -= used
    return sorted(gone), unclear


def eur_paths(path: str, region: str) -> list[str]:
    """Where EUR has, or had, the header that lies at `path` in the region."""
    rest = path.removeprefix(f"src/{region}/")
    return [f"include/{rest}"] if rest.startswith("game/") else [f"src/{rest}"]


def baselined(root: Path, region: str) -> tuple[set[str], set[str]]:
    """The names in the findings of this region's baseline lines, and the files that baselines go by.

    A changed line counts as growth, so a name inside a finding is not touched. A name that is only in
    the path of the file can be taken: the symbol gets it, the file keeps its own.
    """
    found: set[str] = set()
    files: set[str] = set()
    for line in (root / "tools/reference_baseline.txt").read_text(encoding="utf-8").splitlines():
        where, unit, *finding = line.split("\t") if line.count("\t") > 1 else ("", "")
        if where == region:
            found.update(WORD.findall(" ".join(finding)))
            files.add(split_routing_suffix(os.path.splitext(os.path.basename(unit))[0])[0])
    fakes = root / "tools/fake_match_baseline.txt"
    for line in fakes.read_text(encoding="utf-8").splitlines() if fakes.is_file() else []:
        if f"\tsrc/{region}/" in line:
            files.add(split_routing_suffix(os.path.splitext(os.path.basename(line.split("\t")[1]))[0])[0])
    return found, files


def file_renames(renames: dict[str, str], held: set[str]) -> dict[str, str]:
    return {old: new for old, new in renames.items() if old not in held}


def approved_names(root: Path, region: str) -> set[str]:
    """Pending runs leave the approved list untouched, so its names must stay valid."""
    names = set()
    for obj in proven_objects.load(root, region):
        names.add(obj.base)
        names.update(re.findall(r"\w+", obj.evidence))
    return names


def take_names(root: Path, eur: Region, other: Region, mapping: dict[Key, Key],
               equal: dict[Key, Key], protected: set[str] | None = None) -> tuple[dict[str, str], list[str]]:
    """Region name -> new name where EUR has a real name; and the refusals.

    EUR's names are the reviewed ones. They replace a placeholder wherever the map has the twin, but
    another real name only on a function pair with the same code, which `equal` has confirmed by
    what it calls or where it lies. No name is taken that something else in the region has.
    A partial name that carries its address (Text_02005088) gets the address it has in the region.
    """
    held, _ = baselined(root, other.name)
    functions = {(module, a) for module, rows in eur.functions.items() for a, _s in rows}
    spelled = Counter(other.symbol_at.values())     # a rename goes by the word, and local names can repeat
    out: dict[str, str] = {}
    refused = []
    for key, name in eur.symbol_at.items():
        old = other.symbol_at.get(mapping.get(key, ("", 0)))
        if not re.fullmatch(r"[A-Za-z_]\w*", name) or PLACEHOLDER.match(name) or old is None:
            continue
        new = name.replace(f"{key[1]:08x}", f"{mapping[key][1]:08x}")
        rest = name.replace(f"{key[1]:08x}", "")
        stray = HAS_ADDRESS.search(rest) or NAME_ADDRESS.search(rest)
        if new == old or stray:     # a name that carries the address of something else says nothing here
            continue
        proven = PLACEHOLDER.match(old) or key in functions and equal.get(key) == mapping[key]
        why = ("has another real name" if not proven else "the name is used there already"
               if new in other.address_of or new in out.values() else "another symbol has that name too"
               if spelled[old] > 1 else "a baseline names the symbol"
               if old in held else "the approved object list names the symbol"
               if protected and old in protected else "")
        if why:
            refused.append(f"{old} is {name} in EUR: {why}")
        else:
            out[old] = new
    for old, new in out.items():
        key = other.address_of.pop(old)
        other.address_of[new] = key
        other.symbol_at[key] = new
    return out, refused


FUNCTION = re.compile(r"^[ \t]*(?:extern\s+)?(?P<result>(?!static\b|typedef\b)\w+[\w \t*]*?[ \t*])"
                      r"(?P<name>[A-Za-z_]\w*)\s*\((?P<args>[^;{}]*)\)\s*(?P<end>[;{])", re.M)


def signature(match: re.Match) -> tuple[str, ...]:
    """Ignore spacing and ordinary parameter names. Keep unfamiliar declarators distinct."""
    args = re.sub(r"\(\s*\*\s*\w+\s*\)", "(*)", match["args"])
    types = {"int", "long", "short", "signed", "unsigned", "char", "float", "double", "void", "const", "volatile"}
    tokens = re.findall(r"\w+|\S", args)
    for i in reversed(range(1, len(tokens))):
        if (WORD.fullmatch(tokens[i]) and tokens[i] not in types
                and (i + 1 == len(tokens) or tokens[i + 1] in (",", ")", "["))
                and (tokens[i - 1] == "*" or WORD.fullmatch(tokens[i - 1]))
                and tokens[i - 1] not in ("struct", "union", "enum", "const", "volatile")):
            del tokens[i]
    return (*re.findall(r"\w+|\S", match["result"]), "(", *tokens)


PROTOTYPE_GROUP = re.compile(r"^(?P<base>[ \t]*(?:extern\s+)?(?!static\b|typedef\b)\w+(?:[ \t]+\w+)*?)"
                             r"(?=[ \t*]+(?:[A-Za-z_]\w*\s*[(,\[]|\(\s*\w+\s*\)\s*\())"
                             r"[^;{}]*\([^;{}]*;(?:[ \t]*(?:\n|$))?", re.M)


def prototype_groups(text: str):
    """Keep the whole declaration and its comments together. Statements in a body are none."""
    attached = attached_comments(text)
    plain = re.sub(r'extern\s*"C"\s*\{', lambda m: " " * len(m[0]), uncommented(text))
    count = 1
    while count:
        plain, count = re.subn(r"\{[^{}]*\}", lambda m: re.sub(r"[^\n]", " ", m[0]), plain)
    for m in PROTOTYPE_GROUP.finditer(plain):
        yield attached.get(m.start(), m.start()), m.end(), m


def protect_prototypes(root: Path, region: Region, headers: dict[str, str], renames: dict[str, str],
                       gone: set[str]) -> None:
    """Use the regional declaration where the corresponding C definition stays with different types."""
    definitions = {}
    for unit in region.units.keys() - gone:
        if not unit.startswith(f"src/{region.name}/") or not unit.endswith((".c", ".cpp")):
            continue
        text = substitute((root / unit).read_text(encoding="utf-8"), renames)
        for m in FUNCTION.finditer(uncommented(text)):
            if m["end"] == "{" and m["name"] in region.address_of:
                definitions[m["name"]] = signature(m)

    for path, text in headers.items():
        edits = []
        for start, end, m in prototype_groups(text):
            body = m[0][len(m["base"]):]
            names = definitions.keys() & WORD.findall(body)
            if not names:
                continue
            for a, b in declarator_ranges(body):
                p = FUNCTION.fullmatch(m["base"] + " " + body[a:b].strip() + ";")
                if not p or p.start("name") < len(m["base"]) or (
                        p["name"] in definitions and signature(p) != definitions[p["name"]]):
                    edits.append((start, end, names))
                    break
        if not edits:
            continue
        old = substitute((root / path).read_text(encoding="utf-8"), renames) if (root / path).is_file() else ""
        groups = list(prototype_groups(old))
        for start, end, names in reversed(edits):
            original = "".join(old[a:b] for a, b, m in groups if names.intersection(WORD.findall(m[0])))
            text = text[:start] + original + text[end:]
        headers[path] = text


def protect_declarations(root: Path, region: Region, headers: dict[str, str], renames: dict[str, str],
                         removed: dict[str, dict[str, str]] | None = None, gone: set[str] | None = None) -> set[str]:
    """Keep a newly mapped array out of a header if a consumer already declares it another way.

    The regional source can use a structure to copy a whole array. An added extern for the
    array would then break that file. Only consider single data declarations new to this header
    and never drop a declaration used in the header itself, e.g. by a macro. Check the old
    includes too. Return the headers whose consumers must be checked even outside --module.
    """
    def declaration(line: str) -> tuple[str, str] | None:
        plain = " ".join(line.split(";", 1)[0].split())
        if "," in plain or "(" in plain:
            return None
        match = DECLARATOR.fullmatch(plain)
        if match and match["name"] in region.address_of:
            return match["name"], plain
        return None

    def read(path: str) -> str | None:
        return (root / path).read_text(encoding="utf-8") if (root / path).is_file() else None

    added = {}
    replaceable = without_own(root, headers)
    for path, text in list(headers.items()):
        if not (root / path).is_file():
            continue
        old = read(path)
        old = substitute(old + "\n" + reached_headers(path, old, read), renames)
        known = set(WORD.findall("".join(PIECES.split(old)[::2])))
        uses = Counter(WORD.findall("".join(PIECES.split(text)[::2])))
        new = {item[0]: (item[1], m[0]) for m in EXTERN.finditer(text)
               if (item := declaration(m[0])) and item[0] not in known and uses[item[0]] == 1}
        if path not in replaceable:
            # The region keeps its header. A missing declaration can still
            # travel with a proposed consumer that needs it to compile.
            del headers[path]
            if removed is not None and new:
                removed[path] = {name: line for name, (_, line) in new.items()}
        elif new:
            added[path] = new
    changed = set()
    if not added:
        return changed

    def updated(path: str) -> str | None:
        return headers[path] if path in headers else read(path)

    for source in region.units.keys() - (gone or set()):
        if not source.startswith(f"src/{region.name}/") or not source.endswith((".c", ".cpp")):
            continue
        text = (root / source).read_text(encoding="utf-8")
        if "extern" not in text:
            continue
        seen = set()
        reached_headers(source, text, updated, seen)
        for path in added.keys() & seen:
            plain = "".join(PIECES.split(text)[::2])
            for m in EXTERN_ANYWHERE.finditer(plain):
                item = declaration(substitute(m[0], renames))
                if item and item[0] in added[path]:
                    expected, line = added[path][item[0]]
                    if item[1] != expected:
                        current = headers[path]
                        headers[path] = edit_declarations(current, [(m.start(), m.end(), "")
                                                                    for m in EXTERN.finditer(current) if m[0] == line])
                        if removed is not None:
                            removed.setdefault(path, {})[item[0]] = line
                        changed.add(path)
    return changed


def undeclared_uses(text: str) -> set[str]:
    """Exclude possible declarators before adding an extern to a source file."""
    code = " ".join(PIECES.split(text)[::2])
    used = set(WORD.findall(code))
    for match in EXTERN_ANYWHERE.finditer(code):
        used.difference_update(WORD.findall(match[0]))
    # A type name (including a typedef), pointer, closing struct brace or
    # another declarator can precede a definition. Leave ambiguous uses alone.
    for match in re.finditer(r"(?:\b(?!(?:return|sizeof|case)\b)\w+\s+|[}*,]\s*)"
                             r"(?P<name>[A-Za-z_]\w*)\s*(?=[\[;=,()])", code):
        used.discard(match["name"])
    return used


def restore_declarations(port: Port, removed: dict[str, dict[str, str]], read: Callable[[str], str | None]) -> None:
    """A proposed source may need a declaration suppressed for an older consumer."""
    used = undeclared_uses(port.text)
    if not any(used.intersection(lines) for lines in removed.values()):
        return
    seen = set()
    reached_headers(port.target, port.text, read, seen)
    lines = [line for path, items in removed.items() if path in seen for name, line in items.items() if name in used]
    insert_externs(port, lines)


def insert_externs(port: Port, lines: list[str]) -> None:
    includes = list(INCLUDE.finditer(uncommented(port.text)))
    if lines and includes:
        at = port.text.find("\n", includes[-1].end())
        if at >= 0:
            port.text = port.text[:at + 1] + "\n" + "".join(dict.fromkeys(lines)) + port.text[at + 1:]


def private_externs(port: Port, proposed: str, kept: str, symbols: set[str]) -> None:
    """A private header can also lack an include, or a callback passed as an argument."""
    code = "".join(PIECES.split(port.text)[::2])
    missing = symbols.intersection(WORD.findall(code)) - set(WORD.findall(uncommented(kept)))
    for m in EXTERN_ANYWHERE.finditer(code):
        missing.difference_update(WORD.findall(m[0]))
    lines = []
    for m in EXTERN.finditer(proposed):
        plain = uncommented(m[0]).strip()
        decl = FUNCTION.fullmatch(plain) or DECLARATOR.fullmatch(plain.removesuffix(";"))
        if decl and decl["name"] in missing and (decl.re is FUNCTION or "," not in plain):
            lines.append(m[0])
    insert_externs(port, lines)


def regional_members(text: str, proposed: str, kept: str) -> str:
    """Retry with the spellings of an older private header. Require the whole record to agree.

    Two consecutive unsigned bytes can be a two-byte array in the old header.
    Never edit the private header or introduce aliases into other consumers.
    """
    record = re.compile(r"typedef\s+struct(?:\s+\w+)?\s*\{([^{}]+)\}\s*(\w+)\s*;")
    field = re.compile(r"unsigned char (\w+)(\s*:\s*\d+)?;")

    def layout(body: str) -> tuple[list[str], list[str]]:
        body = " ".join(body.split())
        body = re.sub(r"unsigned char (unk\w+)\[2\];", r"unsigned char \1_0; unsigned char \1_1;", body)
        return (re.findall(r"\w+|\S", field.sub(r"unsigned char _\2;", body)),
                [m[1] for m in field.finditer(body)])

    proposed, kept = uncommented(proposed), uncommented(kept)
    old = {m[2]: layout(m[1]) for m in record.finditer(kept)}
    code = " ".join(PIECES.split(text)[::2])
    members = defaultdict(set)
    for m in record.finditer(proposed):
        if m[2] not in old:
            continue
        shape, names = layout(m[1])
        other, fields = old[m[2]]
        if shape != other or len(names) != len(fields):
            continue
        variables = re.findall(r"\b" + m[2] + r"\s+(\*?)\s*(\w+)\b", code + "\n" + kept)
        for name, before in zip(names, fields, strict=True):
            if name == before or not before.startswith("unk"):
                continue
            for pointer, var in variables:
                members[var, "->" if pointer else ".", name].add(re.sub(r"_([01])$", r"[\1]", before))

    def access(m: re.Match) -> str:
        choices = members.get(m.groups(), set())
        return m[1] + m[2] + next(iter(choices)) if len(choices) == 1 else m[0]

    pieces = PIECES.split(text)
    pieces[::2] = [re.sub(r"\b(\w+)(->|\.)(\w+)", access, p) for p in pieces[::2]]
    result = "".join(pieces)
    # A missing anonymous enum of integer constants can travel with this consumer.
    for enum in re.finditer(r"\benum\s*\{\s*\w+\s*=\s*\d+(?:\s*,\s*\w+)+\s*,?\s*\};", proposed):
        constants = set(WORD.findall(enum[0])) - {"enum"}
        if constants.intersection(WORD.findall(code)) and constants.isdisjoint(WORD.findall(kept)):
            result = enum[0] + "\n\n" + result
    return result


def renamed_objects(objects: list[proven_objects.ProvenObject], renames: dict[str, str]
                    ) -> list[proven_objects.ProvenObject]:
    """Use the planned spellings of the validated names, keeping the original addresses."""
    return [replace(obj, base=renames.get(obj.base, obj.base),
                    labels={renames.get(n, n): at for n, at in obj.labels.items()}) for obj in objects]


def make_plan(root: Path, region: str, modules: set[str], jobs: int, pending: Path | None = None) -> dict:
    eur, other = load_region(root, "eur"), load_region(root, region)
    deferred = []
    original = proven_objects.load(root, region, pending=pending, deferred=deferred)
    ordered = set()
    mapping, equal, similar = map_addresses(eur, other, ordered)
    protected = approved_names(root, region) if pending is not None else None
    renames, refused = take_names(root, eur, other, mapping, equal, protected)
    objects = renamed_objects(original, renames)
    taken = {other.address_of[name] for name in renames.values()}
    functions = {(m, a) for m, rows in other.functions.items() for a, _ in rows}
    data = taken - functions
    placed = len(data & {mapping[k] for k in ordered})
    held_files = baselined(root, region)[1]
    file_names = file_renames(renames, held_files)
    names = Names(eur, other, mapping)
    blocks = regional_blocks(root, names)
    own = own_game_headers(root, eur, region)
    names.elsewhere = own_headers_elsewhere(root, region)
    scripts = f"src/{region}/game/sprite_scripts.h"
    if ("game/sprite_scripts.h" in own and (not (root / scripts).exists()
            or not is_own_header((root / scripts).read_text(encoding="utf-8")))):
        names.types = script_types(names, (root / "include/game/sprite_scripts.h").read_text(encoding="utf-8"))
    fakes = {line.split("\t")[1] for line in (root / "tools/fake_match_baseline.txt").read_text(
        encoding="utf-8").splitlines() if "\t" in line}
    headers, unknown = region_headers(root, names, own)
    headers = {p: t for p, t in headers.items() if in_modules(p, modules)}
    private = {p: headers[p] for p in headers.keys() - without_own(root, headers).keys()}
    removed = {}
    # First try EUR against its own declarations. Old private externs count
    # only once we know which of their consumers will actually stay.
    changed = protect_declarations(root, other, headers, renames, removed, set(other.units))
    unknown = [line for line in unknown if line.partition(": ")[0] in headers]
    for path, text in headers.items():      # a type gets another name: look at its users in every module
        if (root / path).is_file():
            changed |= {path} if follow_types(old := (root / path).read_text(encoding="utf-8"), old, text,
                                              names, "main") != old else set()
    owner = {(m, next(iter(r.values()))[0]): u for u, (m, r) in other.units.items() if r}
    ports = [plan_unit(root, unit, names, equal, similar, owner, file_names, own)
             for unit, (module, ranges) in eur.units.items()
             if ranges and unit.endswith((".c", ".cpp")) and unit.startswith("src/")
             and (module != "main" or min(ranges.values())[0] >= SECURE_AREA_END) and (not modules or module in modules)]
    for port in ports:
        if port.source in fakes and port.target not in fakes:
            port.problems.append("a known fake match")
    check_paths(ports)
    with tempfile.TemporaryDirectory() as temporary, ThreadPoolExecutor(jobs) as pool:
        shadow = Path(temporary)
        after = all_headers(root, region, headers, renames)
        # The region's own headers stay, but their "game/x.h" has to be the region's x.h too.
        mended = {p: new for p, t in after.items() if p not in headers and in_modules(p, modules)
                  and (new := reach_own(t, own, names, p.count("/") - 2)) != t}
        after |= mended
        changed |= mended.keys()
        for path, text in after.items():
            (shadow / path).parent.mkdir(parents=True, exist_ok=True)
            (shadow / path).write_text(text, encoding="utf-8", newline="\n")

        @lru_cache(maxsize=1024)
        def on_disk(path: str) -> str | None:
            return (root / path).read_text(encoding="utf-8") if (root / path).is_file() else None

        def updated(path: str) -> str | None:
            return after[path] if path in after else on_disk(path)

        def with_private(path: str) -> str | None:
            return private[path] if path in private else updated(path)

        symbols = set(other.address_of)

        def prove(port: Port) -> None:
            if not port.problems:
                built = compile_unit(root, shadow, region, port.target, port.text)
                if isinstance(built, str) and private and port.same_code:
                    seen = set()
                    kept = reached_headers(port.target, port.text, updated, seen)
                    relevant = sorted(seen & private.keys())
                    if relevant:
                        before = port.text
                        port.text = regional_members(before, "\n".join(private[p] for p in relevant), kept)
                        private_externs(port, reached_headers(port.target, before, with_private), kept, symbols)
                        if port.text != before:
                            built = compile_unit(root, shadow, region, port.target, port.text)
                if isinstance(built, str) and removed and port.same_code:
                    before = port.text
                    restore_declarations(port, removed, updated)
                    if port.text != before:
                        built = compile_unit(root, shadow, region, port.target, port.text)
                if isinstance(built, str):
                    if pending is not None:
                        for folder in (shadow.resolve(), shadow, root):
                            built = built.replace(str(folder) + os.sep, "")
                    port.problems.append(f"compile error: {built}")
                    return
                errors = differences(other, objects, port.module, port.ranges, built, blocks)
                if not errors and port.data_size:
                    candidate = split_pairs(port, other) if ".rodata" in port.ranges else export_base(
                        port, other, read_built(built))
                    if candidate != port.text:
                        retry = compile_unit(root, shadow, region, port.target, candidate)
                        if isinstance(retry, Path) and not differences(other, objects, port.module, port.ranges, retry,
                                                                       blocks):
                            port.text, built = candidate, retry
                        else:
                            port.problems.append("nobody would define the regional label with matching bytes")
                            return
                if not port.same_code and errors == [".text: 1 words differ"] and port.target in other.units:
                    candidate = regional_count(port.text, substitute(on_disk(port.target), renames))
                    if candidate != port.text:
                        retry = compile_unit(root, shadow, region, port.target, candidate)
                        if isinstance(retry, Path) and not differences(other, objects, port.module, port.ranges, retry):
                            port.text, built, errors = candidate, retry, []
                port.problems += errors
                if errors:
                    return
                sections = read_built(built)
                port.aligned = sections.align
                sizes = {s: len(image) for s, image in sections.images.items() if s in port.ranges and s != ".bss"}
                port.ends = {s: port.ranges[s][0] + size for s, size in sizes.items()
                             if port.ranges[s][1] - port.ranges[s][0] - size > 3}
                for name, section, offset, size in sections.defines:
                    if section in port.ranges:
                        port.defines.add(name)
                        start, end = port.ranges[section]
                        if size and start + offset + size <= end:
                            port.data_objects[name] = (start + offset, start + offset + size)
                final = read_object(built)
                port.problems += wrong_start_up_names(start_up_claims(port), final)
                port.refers = {ref.target for rows in final.relocs.values() for ref in rows.values()}
                port.name_uses = list(name_uses(other, port.module, port.ranges, final, blocks).values())

        def settled() -> tuple[list[Port], str | None]:
            """Repeat while a gap or a block of file names, which need all the planned entries, refuses a file."""
            while True:
                good = settle(root, ports, other, renames, frozenset(n for o in objects for n in o.labels),
                              frozenset(u for u, (m, _) in other.units.items() if u.startswith(f"src/{region}/")
                                        and u.endswith((".c", ".cpp")) and (not modules or m in modules)))
                check_gaps(good)
                listed = None if any(p.problems for p in good) else list_names(root, names, good, renames, shadow)
                if not any(p.problems for p in good):
                    return good, listed

        list(pool.map(prove, ports))
        # A refused implementation can bring back an older signature. Check all
        # consumers against the actual headers, repeating if another port falls out.
        proposed = headers.copy()
        while True:
            good, listed = settled()
            gone = {u for p in good for u in p.replaces} | {p.target for p in good}
            headers = proposed.copy()
            changed.update(protect_declarations(root, other, headers, renames, removed, gone))
            protect_prototypes(root, other, headers, renames, gone)
            revised = {path for path in headers if headers[path] != after[path]}
            if not revised:
                break
            changed.update(revised)
            for path in revised:
                after[path] = headers[path]
                (shadow / path).write_text(headers[path], encoding="utf-8", newline="\n")
            again = []
            for port in good:
                if port.source.endswith(".s"):
                    continue
                seen = set()
                reached_headers(port.target, port.text, updated, seen)
                if not revised.isdisjoint(seen):
                    port.defines.clear()
                    port.data_objects.clear()
                    again.append(port)
            list(pool.map(prove, again))
            if not again:
                break
        planned = None
        if pending is not None:
            planned = planned_delinks(module_dirs(root, region), good, names)
            if proven_objects.load(root, region, pending=pending, planned=planned) != original:
                raise proven_objects.ProvenObjectsError("the object list changed during planning")
            check_replacements(root, other, good, renamed_objects(deferred, renames))

        # A header can bring in a name that the text does not have. None may lie in a new C file without being defined.
        covered = defaultdict(list)
        for p in good:
            if not p.source.endswith(".s"):
                covered[p.module] += [(a, b, p.defines) for a, b in p.ranges.values()]
        for rows in covered.values():
            rows.sort(key=lambda row: row[:2])
        lost = set()
        for name, (module, at) in other.address_of.items():
            i = bisect_left(covered[module], at + 1, key=lambda row: row[0]) - 1
            if i >= 0 and at < covered[module][i][1] and name not in covered[module][i][2]:
                lost.add(name)

        # Files of the region that stay as they are must still compile to the same with the new headers.
        # None may need a lost name or an old one: a header that all versions share can still say it.
        no_more = lost | {old for old in renames if old not in other.address_of}
        stays = []
        for u, (m, r) in other.units.items():
            if not u.startswith(f"src/{region}/") or u in gone or not u.endswith((".c", ".cpp")):
                continue
            selected = not modules or m in modules
            if not selected and not changed and not no_more:
                continue
            text = on_disk(u)
            seen = set()
            mine = reach_own(text, own, names, u.count("/") - 2) if selected else text
            new = reached_headers(u, mine, updated, seen)
            if not selected and not no_more and changed.isdisjoint(seen):   # only the compiler knows who uses such a name
                continue
            # A module left out gets the renames, also of types, and nothing else. Check exactly that text.
            old = substitute(reached_headers(u, text, on_disk), renames)
            final = follow_types(substitute(mine, renames), old, new, names, m)
            if selected:
                final = keep_declarations(final, old, new)
            stays.append(Port(u, m, 0, u, r, final))
        for path in (root / "src" / region).rglob("*.h"):
            copy = shadow / "before" / path.relative_to(root)
            copy.parent.mkdir(parents=True, exist_ok=True)
            copy.write_bytes(path.read_bytes())

        def aims(built: Path, new: dict[str, str]) -> dict[tuple[str, int], tuple]:
            """Where the references lead: a header can turn a label into a base and an offset. `new` are the names
            for what the old headers say. After the port an old name leads nowhere."""
            out = {}
            for section, rows in read_object(built).relocs.items():
                for at, ref in rows.items():
                    module, start = other.address_of.get(new.get(ref.target, ref.target), (ref.target, 0))
                    out[section, at] = ref.type, module, start + ref.addend
            return out

        def unchanged(port: Port) -> None:
            text = (root / port.source).read_text(encoding="utf-8")
            both = [compile_unit(root, shadow, region, port.source, port.text),
                    compile_unit(root, shadow / "before", region, port.source, text)]
            if isinstance(both[0], str):
                follows = follow_members(port.text, substitute(reached_headers(port.source, text, on_disk), renames),
                                         reached_headers(port.source, port.text, updated))
                if follows != port.text and isinstance(
                        retry := compile_unit(root, shadow, region, port.source, follows), Path):
                    both[0], port.text = retry, follows
            if isinstance(both[0], str):
                port.problems.append(both[0])
            elif isinstance(both[1], str) or read_built(both[0]).images != read_built(both[1]).images:
                port.problems.append("other bytes than before")
            elif not has_no_more(port, names_in(both[0])) and aims(both[0], {}) != aims(both[1], renames):
                port.problems.append("other references than before")

        def names_in(built: Path) -> set[str]:
            if not no_more:
                return set()        # nobody will ask
            return ({r.target for rows in read_object(built).relocs.values() for r in rows.values()}
                    | {name for name, *_ in read_built(built).defines})

        def has_no_more(port: Port, words: set[str]) -> bool:
            """Refuse a file that uses or defines a name that is gone after the run."""
            if found := sorted(no_more & words):
                port.problems.append(f"nobody would define {found[0]}")
            return bool(found)

        def shared_reader(port: Port) -> None:
            built = compile_unit(root, shadow, region, port.source, None)
            if isinstance(built, str):
                port.problems.append(built)
            else:
                has_no_more(port, names_in(built))

        # The C files that all versions share stay as they are. A listing has no compiler here: its final words decide.
        others = [Port(u, m, 0, u, r, final_text(root, u, region, renames)) for u, (m, r) in other.units.items()
                  if no_more and u not in gone
                  and (u.endswith(LISTING) or not u.startswith(f"src/{region}/") and u.endswith((".c", ".cpp")))]
        list(pool.map(unchanged, stays))
        list(pool.map(shared_reader, (p for p in others if not p.source.endswith(LISTING))))
        for port in others:
            if port.source.endswith(LISTING):
                has_no_more(port, words_of(port.source, code_of(port.source, port.text)))
        stays += [p for p in others if p.problems]
    left = other.units.keys() - gone
    written = headers.keys() | {p.target for p in good}
    moved = {p.source: p.target for p in good}

    def there(path: str) -> bool:
        return path in written or path in left or path not in gone and (root / path).is_file()

    notes = []
    for path in headers:
        headers[path] = comment_paths(headers[path], region, moved, there)
        notes += [(path, note) for note in comment_notes(headers[path], on_disk(path) or "", there)]
    for port in good:
        if port.source.endswith((".c", ".cpp")):
            port.text = comment_paths(port.text, region, moved, there)
            old = "\n".join(on_disk(path) or "" for path in {port.target, *port.replaces})
            notes += [(port.target, note) for note in comment_notes(port.text, old, there)]
    shared = {f"include/game/{p.name}": p.read_text(encoding="utf-8") for p in (root / "include/game").glob("*.h")
              if f"game/{p.name}" not in own}       # one with an include through a macro may need a copy too
    texts = mended | {p.source: p.text for p in stays} | {p.target: p.text for p in good}
    selected = {p.target: p.text for p in [*good, *(p for p in stays if not modules or p.module in modules)]}
    dropped, unclear = dropped_headers(root, region, modules, headers, dict.fromkeys(gone) | texts)
    return {"planned_delinks": planned, "name_blocks": listed, "started": start_up_names(good, other),
            "dropped": dropped, "unclear": unclear, "ports": ports, "good": good,
            "stays": stays, "headers": headers, "mended": mended, "unknown": unknown,
            "european": european_includes({p: t for p, t in after.items() if in_modules(p, modules) and p not in dropped}
                                          | selected | shared, own), "notes": notes,
            "orphans": sorted(path for p in (root / "src" / region).rglob("*.c*") if p.suffix in (".c", ".cpp")
                              and (path := p.relative_to(root).as_posix()) not in other.units and path not in written),
            "copies": sorted(f"src/{region}/{n}" for n in own - own_game_headers(root, eur)
                             if f"src/{region}/{n}" in headers),
            "renames": renames, "refused": refused, "names": names, "data_names": (len(data) - placed, placed)}


@lru_cache(maxsize=1024)
def includes(text: str) -> list[str]:
    """Shared headers are reached from many sources in the same run."""
    return INCLUDE.findall(uncommented(text.replace("\\\n", "")))


def reached_headers(path: str, text: str, read: Callable[[str], str | None], seen: set[str] | None = None) -> str:
    """The text of the headers of the region and of include/ that a file includes, also through others."""
    out, todo = [], [(path, text)]
    if seen is None:
        seen = set()
    while todo:
        user, content = todo.pop()
        for name in includes(content):
            for folder in (os.path.dirname(user), "include"):
                header = os.path.normpath(os.path.join(folder, name)).replace("\\", "/")
                found = header if header in seen else read(header)
                if found is not None:
                    if header not in seen:
                        seen.add(header)
                        out.append(found)
                        todo.append((header, found))
                    break
    return "\n".join(out)


def keep_declarations(text: str, old: str, new: str) -> str:
    """Give a file that stays the declarations it used from its old headers and the new ones lack.

    `old` and `new` are what the file includes, before and after. What the file declares itself is not lost.
    """
    used, known = undeclared_uses(text), set(WORD.findall(new))
    lost = [m[0].strip() for m in EXTERN.finditer(old)
            if any(HAS_ADDRESS.search(w) and w in used and w not in known for w in WORD.findall(m[0]))]
    include = list(re.finditer(r"^#include.*\n", text, re.M))
    if not lost or not include:
        return text
    at = include[-1].end()
    return text[:at] + "\n" + "\n".join(dict.fromkeys(lost)) + "\n" + text[at:]


# A character, also of four parts as in 'ID \\x00', or a word without a space.
CHARACTER = re.compile(r"'(?:\S*|(?:\\(?:x[0-9a-fA-F]+|[0-7]{1,3}|.)|[^\\]){0,4})'")


def new_words(text: str, renames: dict[str, str]) -> str:
    return WORD.sub(lambda m: renames.get(m[0], m[0]), text)


def substitute(text: str, renames: dict[str, str]) -> str:
    """New names in code and comments. A string or character keeps its bytes: nobody compares an assembly file afterwards.

    What stands between two apostrophes of an assembly comment (isn't x, it's y) is text, not a character.
    """
    return "".join(p if i % 2 and (p[0] in '"#' or CHARACTER.fullmatch(p))
                   else new_words(p, renames) for i, p in enumerate(PIECES.split(text)))


LISTING = (".s", ".S")                      # configure.py builds both
RENAMED = (".c", ".cpp", ".s", ".h")        # what write_plan gives the new names, only under src/<region>
NO_LISTING_CODE = re.compile(r'"(?:\\[^\n]|[^"\\\n])*"|/\*.*?\*/|;[^\n]*', re.S)


def final_text(root: Path, unit: str, region: str, renames: dict[str, str]) -> str:
    """What a file that no port replaces says after the run."""
    text = (root / unit).read_text(encoding="utf-8")
    return substitute(text, renames) if unit.startswith(f"src/{region}/") and unit.endswith(RENAMED) else text


def code_of(unit: str, text: str) -> str:
    """A text without its comments and strings."""
    return NO_LISTING_CODE.sub(" ", text) if unit.endswith(LISTING) else "".join(PIECES.split(text)[::2])


def words_of(unit: str, code: str) -> set[str]:
    """The names in code. In a listing a name can hold dots, as `.L_020b3990` does."""
    return set(WORD.findall(code)) | (set(re.findall(r"[\w.]+", code)) if unit.endswith(LISTING) else set())


def renamed_symbols(text: str, renames: dict[str, str], started: dict[tuple[int, str], str] | None = None) -> str:
    """A symbols.txt with the new names: only the first word of a line is one.

    `started` has the address and the name of start-up symbols in this module. Each must be there, and becomes local.
    """
    text = re.sub(r"^\S+", lambda m: renames.get(m[0], m[0]), text, flags=re.M)
    for (at, old), new in (started or {}).items():
        text, count = re.subn(rf"^{re.escape(old)}( kind:.*? addr:0x{at:08x})\b.*$",
                              lambda m, new=new: f"{new}{m[1]} local", text, flags=re.M)
        if count != 1:
            raise ValueError(f"symbols.txt has {count} lines for {old} at 0x{at:08x}")
    return text


def renamed_evidence(text: str, renames: dict[str, str], started: dict[tuple[str, int, str], str],
                     symbols: dict[str, str]) -> str:
    """A proven_objects.txt with the new names; `symbols` are the old texts of symbols.txt.

    A start-up name is local, so it means the one in the module of its line. In a comment or a line of another
    module it changes only if a single module has it. Otherwise, or if its module has it twice, it stays for a
    person to read.
    """
    held = {m: Counter(line.split(" ", 1)[0] for line in rows.splitlines()) for m, rows in symbols.items()}
    word = re.compile(r"(?<![\w.])(?:\.p)?__sinit_\w[\w-]*(?:\.\w+)*|" + WORD.pattern)
    lines = []
    for line in text.splitlines(keepends=True):
        module = re.sub(r"^overlay\((\d+)\)$", lambda m: f"ov{int(m[1]):03d}", line.split("\t")[0])
        names = renames | {old: new for (m, _at, old), new in started.items() if held[m][old] == 1
                           and (m == module or sum(count[old] for count in held.values()) == 1)}
        lines.append(word.sub(lambda m, names=names: names.get(m[0], m[0]), line))
    return "".join(lines)


def start_up_claims(port: Port) -> dict[str, tuple[str, int, int]]:
    """The names that the compiler gives the start-up function of a C++ file and its pointer: after the file.

    With the place and the kind, as in ObjectRelocs.start_up. prove() looks whether the object really has them.
    """
    if not port.target.endswith(".cpp") or not {".init", ".ctor"} <= port.ranges.keys():
        return {}
    file = os.path.basename(port.target)
    return {f"__sinit_{file}": (".init", 0, STT_FUNC), f".p__sinit_{file}": (".ctor", 0, STT_OBJECT)}


def start_up_names(ports: list[Port], region: Region) -> dict[tuple[str, int, str], str]:
    """Module, address and old name of each start-up symbol that has to follow its file -> its new name.

    These are no words of C, so the map never carries them. They are local: another module can have the same.
    A name that is right already is here too, because it may not be marked as local yet."""
    names = {}
    for port in ports:
        for new, (section, _at, _kind) in start_up_claims(port).items():
            at = port.ranges[section][0]
            old = region.symbol_at.get((port.module, at), "")
            if old.startswith(new[:new.index("__sinit_") + len("__sinit_")]):
                names[port.module, at, old] = new
    return names


# --------------------------------------------------------------------------- writing

BLOCK = re.compile(r"^(\S+):\n(?:(?:[ \t]*\n)*[ \t]+\S.*(?:\n|\Z))+", re.M)     # empty lines may lie inside


def is_entered(port: Port, region: Region) -> bool:
    """delinks.txt already gives this file these ranges, and gives no part of them to another."""
    return port.replaces == [port.target] and region.units[port.target] == (port.module, port.ranges)


def new_delinks(text: str, ports: list[Port]) -> str:
    """Put the entries of `ports` where the entries they replace stood; new ones go to the end."""
    first = {p.replaces[0]: p for p in ports if p.replaces}
    gone = {u for p in ports for u in p.replaces}

    def entry(port: Port) -> str:
        return f"{port.target}:\n    complete\n" + "".join(
            f"    {s} start:0x{a:08x} end:0x{b:08x}\n" for s, (a, b) in port.ranges.items())

    def block(m: re.Match) -> str:
        if m[1] not in gone:
            return m[0]
        gone.discard(m[1])
        return "\n".join(entry(p) for p in ports if p.replaces and p.replaces[0] == m[1]) if m[1] in first else ""

    text = re.sub(r"\n{3,}", "\n\n", BLOCK.sub(block, text))
    if gone:
        raise ValueError(f"delinks.txt has no entry to replace for {sorted(gone)}")
    fresh = [entry(p) for p in ports if not p.replaces]
    return "\n\n".join([text.rstrip("\n"), *(e.rstrip("\n") for e in fresh)]) + "\n"


def planned_delinks(dirs: dict[str, Path], good: list[Port], names: Names) -> dict[Path, str]:
    """The exact delinks texts for both the strict check and the writer."""
    planned = {}
    for module, directory in dirs.items():
        ports = [p for p in good if p.module == module and not is_entered(p, names.other)]
        if ports:
            path = directory / "delinks.txt"
            planned[path] = new_delinks(path.read_text(encoding="utf-8"), ports)
    return planned


def check_replacements(root: Path, other: Region, good: list[Port],
                       deferred: list[proven_objects.ProvenObject]) -> None:
    """A size in the evidence alone could pass the strict check if the old owner simply vanished."""
    config = root / "config" / other.name
    modules = {proven_objects.module_name(d, config): m for m, d in module_dirs(root, other.name).items()}
    for obj in deferred:
        module = modules[obj.module]
        parts = {u for u, (m, ranges) in other.units.items() if m == module
                 and any(a < obj.end and obj.start < b for a, b in ranges.values())}
        if not any(p.module == module and p.source.endswith((".c", ".cpp")) and parts.issubset(p.replaces)
                   and p.data_objects.get(obj.base) == (obj.start, obj.end)
                   for p in good):
            raise proven_objects.ProvenObjectsError(
                f"{obj.base} needs one EUR port defining the whole object and replacing all its parts")


def write_text(path: Path, text: str) -> bool:
    """Write with the line ends the file already has; False when it already says this."""
    old = path.read_bytes() if path.is_file() else b""
    new = text.replace("\n", "\r\n" if b"\r\n" in old else "\n").encode("utf-8")
    if new == old:
        return False
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(new)
    return True


def in_modules(header: str, modules: set[str]) -> bool:
    folder = header.split("/")[2]
    return not modules or folder == "game" or folder.replace("overlay", "ov") in modules


def write_plan(root: Path, region: str, modules: set[str], plan: dict) -> Counter:
    planned = plan.get("planned_delinks")
    if planned is not None and plan["renames"]:
        conflicts = approved_names(root, region).intersection(plan["renames"])
        if conflicts:
            raise proven_objects.ProvenObjectsError(f"cannot rename approved names: {', '.join(sorted(conflicts))}")
    done: Counter = Counter()
    good: list[Port] = plan["good"]
    renames, started = plan["renames"], plan.get("started", {})
    dirs = module_dirs(root, region)
    if missing := {module for module, _at, _old in started} - dirs.keys():
        raise ValueError(f"no symbols.txt for the start-up names of {', '.join(sorted(missing))}")
    symbols = {m: (d / "symbols.txt").read_text(encoding="utf-8") for m, d in dirs.items()} if renames or started else {}
    named = {m: renamed_symbols(text, renames, {(at, old): new for (module, at, old), new in started.items() if module == m})
             for m, text in symbols.items()}        # an error here comes before the first change
    kept = {p.target for p in good}
    for unit in {u for p in good for u in p.replaces} - kept:
        (root / unit).unlink(missing_ok=True)
        done["removed"] += 1
    if renames or started:
        for module, text in named.items():
            write_text(dirs[module] / "symbols.txt", text)
        for path in (root / "src" / region).rglob("*"):
            if path.suffix in RENAMED:
                text = path.read_text(encoding="utf-8")
                if (new := substitute(text, renames)) != text:
                    done["renamed in"] += write_text(path, new)
        objects = root / "config" / region / "proven_objects.txt"
        if planned is None and objects.is_file():
            write_text(objects, renamed_evidence(objects.read_text(encoding="utf-8"), renames, started, symbols))
    for path, text in (plan["headers"] | plan.get("mended", {})).items():
        if in_modules(path, modules):
            done["headers"] += write_text(root / path, text)
    for port in good:
        done["files"] += write_text(root / port.target, port.text)
    for port in plan["stays"]:
        done["declarations kept"] += write_text(root / port.target, port.text)
    if planned is None:
        planned = planned_delinks(dirs, good, plan["names"])
    for path, text in planned.items():
        done["delinks"] += write_text(path, text)
    if plan.get("name_blocks") is not None:
        done["file name blocks"] += write_text(root / "config" / region / file_name_blocks.FILE_NAME, plan["name_blocks"])
    # Last, and only what the tree on disk, as it now is, really does not include: a run that stops
    # before this leaves a header too many, which the next run removes, and never an include without its file.
    if plan["dropped"]:
        unused = dropped_headers(root, region, modules, {}, {})[0]
        for path in plan["dropped"]:
            if path in unused:
                (root / path).unlink()
                done["headers removed"] += 1
            else:
                done["headers kept after all"] += 1
    return done


def proposed_objects(root: Path, region: str, names: Names) -> list[str]:
    """The EUR lines of proven_objects.txt in the region's terms, for a person to check and commit."""
    out = []
    for item in proven_objects.load(root, "eur"):
        overlay = re.fullmatch(r"overlay\((\d+)\)", item.module)
        key = (f"ov{int(overlay[1]):03d}" if overlay else item.module, item.start)
        evidence = translate_comment(f"/* {item.evidence} */", names, key[0])[3:-3]
        if key in names.map and IN_EUR not in evidence:
            start = names.map[key][1]
            out.append("\t".join((item.module, names.name(item.base) or "?", f"0x{start:08x}",
                                  f"0x{start + item.end - item.start:08x}", evidence)))
    return out


def reason(port: Port) -> str:
    if port.problems[0].startswith(("another ", "outside ")):
        return "path or range conflict"
    if not port.same_code and port.problems[0] != "no twin":
        return "the original code differs"
    for start, kind in (("compile", "compile error"), ("unknown", "unknown names"), ("object", "needs a proven object"),
                        ("src/", "the region's file covers more"), ("its ", "owned data without a proven place"),
                        ("nobody", "a name inside data has no definition"),
                        ("a known", "a known fake match"), ("no twin", "no twin"), ("the functions", "functions not together")):
        if port.problems[0].startswith(start):
            return kind
    return "other bytes or references"


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--version", required=True, choices=("usa", "jpn"))
    ap.add_argument("--module", nargs="+", default=[], help="main, itcm, ov002 ... (default: all)")
    ap.add_argument("--write", action="store_true", help="change src/<region> and config/<region>")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--report", type=Path, help="write the files that were not ported, largest first, as JSON")
    ap.add_argument("--propose-objects", type=Path, help="write the proven_objects.txt lines the region would need")
    ap.add_argument("--pending-objects", type=Path, help="check extra proven_objects.txt lines for this run only")
    args = ap.parse_args(argv)
    modules = set(args.module)
    if args.pending_objects is not None:
        for output in (args.report, args.propose_objects):
            if output is not None and output.resolve().name.lower() == proven_objects.FILE_NAME:
                print(f"cannot overwrite {proven_objects.FILE_NAME} with --pending-objects")
                return 1
    try:
        plan = make_plan(ROOT, args.version, modules, args.jobs, args.pending_objects)
    except proven_objects.ProvenObjectsError as error:
        if args.pending_objects is None:
            raise
        print(error)
        return 1
    good: list[Port] = plan["good"]
    left = sorted((p for p in plan["ports"] if p.problems), key=lambda p: -(p.size or p.data_size))
    files = [p for p in good if p.size]
    print(f"{args.version}: {len(files)} files proven, {sum(p.size for p in files)} bytes; "
          f"{sum(p.target not in plan['names'].other.units for p in files)} of them new")
    data = [p for p in good if p.data_size]
    fresh = [p for p in data if not p.replaces]
    print(f"data only: {len(data)} files proven, {sum(p.data_size for p in data)} bytes; "
          f"{len(fresh)} new entries, {sum(p.data_size for p in fresh)} bytes")
    groups = defaultdict(list)
    for p in left:
        groups["data" if p.data_size else "code", reason(p)].append(p.size or p.data_size)
    for (kind, why), sizes in sorted(groups.items()):
        print(f"  {kind} left, {why}: {len(sizes)} files, {sum(sizes)} bytes")
    broken = [p for p in plan["stays"] if p.problems]
    for p in broken:
        print(f"  {p.source} stays, but: {p.problems[0][:160]}")
    for path in plan["dropped"]:
        print(f"  {path} goes: EUR has it no more, and nobody includes it")
    for path, user in plan["unclear"].items():
        print(f"  {path} stays, though EUR has it no more: {user} seems to use it; look there")
    for line in plan["unknown"]:
        print(f"  unknown name in {line}")
    for path in plan.get("copies", ()):
        print(f"  {path} names nothing of the region: include/ has the same header")
    for path in plan.get("orphans", ()):
        print(f"  {path} is in no delinks.txt: nothing uses it")
    for path, note in plan.get("notes", ()):
        print(f"  {path}: a comment {note}; read it")
    if plan.get("name_blocks") is not None:
        users = [p for p in good if p.name_uses]
        print(f"  {len({block for p in users for _, block in p.name_uses})} blocks of file names, "
              f"used by {len(users)} files at {sum(len(p.name_uses) for p in users)} places")
    european = plan.get("european", [])
    for line in european:
        print(f"  {line} still reaches the European header")
    print(f"  {len(plan['renames'])} names to take over from EUR")
    direct, ordered = plan["data_names"]
    print(f"  data names: {direct} by relocation (rule 1), {ordered} by order (rule 2)")
    for line in plan["refused"]:
        print(f"  name not taken over: {line}")
    if args.report:
        args.report.write_text(json.dumps([{
            "file": p.source, "size": p.size or p.data_size, "data_only": bool(p.data_size),
            "equal_code": p.same_code, "target": p.target,
            "reason": reason(p), "problems": p.problems[:5]} for p in left], indent=1), encoding="utf-8")
    if args.propose_objects:
        args.propose_objects.write_text("\n".join(proposed_objects(ROOT, args.version, plan["names"])) + "\n",
                                        encoding="utf-8")
    if broken:
        print("  nothing written: the files above would no longer match with the new headers")
        return 1
    if european:
        print("  nothing written: each include above has to reach the region's own header")
        return 1
    if plan["unknown"]:
        print("  nothing written: a header above needs a name that has no proven place in the region")
        return 1
    if args.write:
        print("  written:", dict(write_plan(ROOT, args.version, modules, plan)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
