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
  4. Compile candidate C and C++ files separately. Check alignment and claimed sizes, allowing
     up to 31 trailing bytes in .bss and three in other data sections. Compare masked bytes
     after zero padding outside .bss. Check references by name, section offset or an accepted
     proven object. Unclaimed .rodata can be ignored if unused. Check known global definitions
     in claimed sections against their addresses, ignoring the low bit for code. A data-only
     file must define its recorded names except for unused inner data placeholders or
     ambiguous labels, and inner names whose original readers all port without using them.
     Check again after refusals. Keep names at the start and aliases. EUR assembly can
     supply votes but is not ported. These checks do not prove a full build.

With --write, accepted ports replace whole entries or take part of a splittable .bss listing.
New files can contain data alone. The tool updates delinks.txt and can rename files. Baselines
can hold back a rename. A mapped EUR name can replace a placeholder (including an address
ending in _unk), or a real function name for an equal pair. Even with --module, symbol
renames apply throughout the region. File replacements are limited to the selected modules.

The tool copies module headers and game headers that name EUR symbols or include such headers
through recognised includes. A byte pointer macro into a proven EUR array can use an
independently mapped inner label when the base is unknown. This does not place the base.
It adjusts quoted "game/..." includes of regional copies relative
to the source directory, including nested directories and comments before the path. The
path of an include that is continued over two lines may stay as it is: write it on one. The
tool also translates comments and can omit sentences with unmapped addresses or work notes.

Only accepted ports replace regional implementations. Files that stay can still get
new names and declarations lost from their old headers. The tool checks compiled section
images of staying regional C and C++ files in scope. If it suppresses a new declaration to
avoid a local conflict, it gives the declaration to proposed sources that need it
and also checks consumers it finds outside the selected modules.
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
"""
from __future__ import annotations

import argparse
import ast
import json
import os
import re
import shlex
import struct
import subprocess
import sys
import tempfile
import textwrap
from bisect import bisect_left
from collections import Counter, defaultdict
from collections.abc import Callable
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass, field, replace
from difflib import SequenceMatcher
from functools import lru_cache
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import proven_objects  # noqa: E402
from check_references import R_ARM_ABS32, read_object  # noqa: E402
from parsers import parse_delinks_file  # noqa: E402
from routing_suffixes import split_routing_suffix  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
Key = tuple[str, int]                  # module, address
Ranges = dict[str, tuple[int, int]]    # section -> start, end

SECURE_AREA_END = 0x02000800           # BIOS thunks in a different order per region, all hand-written
PLACEHOLDER = re.compile(r"^(?:func|data)_(?:ov\d+_)?[0-9a-f]{8}(?:_alias|_unk)?$")
HAS_ADDRESS = re.compile(r"(?<![0-9a-f])0[12][0-9a-f]{6}(?![0-9a-f])")
SHORT_ADDRESS = re.compile(     # 21e2818, 0x21e2818; cf17c only counts if an EUR address ends with it; f2270 is a field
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


def data_places(ours: dict, theirs: dict, mapping: dict[Key, Key], reached: set[Key] | None = None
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
        sure = {k for k in once if allowed(k, aligned[k])}
        placed = in_place(aligned, sure, ours, theirs)
        mapping = {k: t for k, t in placed.items() if allowed(k, t)}
        pairs = {}
        independent = None
        reached = set()
        before = len(says)
        pending = [(k, 0) for k in mapping]
        while pending:
            while pending:
                k, span = pending.pop()
                t = mapping[k]
                if span:
                    size = span
                elif k in ours and ours[k] == theirs.get(t):
                    size = ours[k][0]
                elif k in signatures and signatures[k] == other_signatures.get(t):
                    size = data[k][0]
                elif k in reached and k in tables and tables[k] == other_tables.get(t):
                    size = tables[k][0]
                else:
                    continue        # a reference can locate a changed object, but it cannot vote
                pairs[k] = t
                if (k, t, size) not in says:
                    says[k, t, size] = [v for v in parallel_targets(eur, other, k, t, size) if (k, v[0]) not in no_vote]
                    for x, y in says[k, t, size]:
                        votes[x].add(y)
                        claims[y].add(x)
                for x, y in says[k, t, size]:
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
            # Finish all reference chains, including bounded tables, before
            # admitting order. Later votes may depend on order even through a cycle.
            if independent is None:
                if pending:
                    continue
                independent = set(mapping)
            # A table placed by order may point back into its own run. Those
            # votes must not break the run before we have proved it again.
            for _left, _right, run in data_places(groups, other_groups, direct, reached):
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


@dataclass
class Names:
    """Translation of names and addresses from EUR to one region."""
    eur: Region
    other: Region
    map: dict[Key, Key]
    places: dict[int, set[int]] = field(default_factory=lambda: defaultdict(set))
    tails: dict[tuple[str, str], set[int]] = field(default_factory=lambda: defaultdict(set))

    def __post_init__(self) -> None:
        for (_module, address), (_there, place) in self.map.items():
            self.places[address].add(place)
        for module, address in self.eur.symbol_at:
            for digits in (5, 6):
                self.tails[(module, f"{address:08x}"[-digits:])].add(address)

    def name(self, eur_name: str) -> str | None:
        """The region's name for an EUR symbol; None when there is no proven counterpart."""
        there = self.map.get(self.eur.address_of[eur_name])
        name = self.other.symbol_at.get(there, "") if there else ""
        return name if re.fullmatch(r"[A-Za-z_]\w*", name) else None       # not a label such as .L_02020fb4

    def address(self, address: int, module: str) -> int | None:
        for m in (module, "main"):
            if (m, address) in self.map:
                return self.map[(m, address)][1]
        found = self.places.get(address, set())
        return next(iter(found)) if len(found) == 1 else None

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

PIECES = re.compile(r"""(/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|'(?:\\.|[^'\\\n])*')""", re.S)
PROCESS_NOTE = re.compile(
    r"\b(?:briefs?[- ]?\d+|brief|campaign|unverified|swarm|waves?[- ]?\d+|cm-[a-z][a-z0-9-]*|docs/research\S*"
    r"|iteration-expected|recipe|drained|permuter|decomper|scaffolder|C-\d\d\w*|(?:PR|see|issue)[\s*]+#\d+"
    r"|build/(?:eur|usa|jpn)\S*)\b", re.I)
EXTERN = re.compile(r"^[ \t]*extern\b[^;{}]*;[ \t]*(?:(?:/\*[^\n]*?\*/|//[^\n]*)[ \t]*)?\n", re.M)
EXTERN_ANYWHERE = re.compile(r"\bextern\b[^;{}]*;")
SENTENCE = re.compile(r"(?<=[.;:!?])\s+(?=[A-Z`(])")


def translate_comment(comment: str, names: Names, module: str) -> str:
    """Translate the names and addresses in one comment; leave out what would be wrong or stale."""
    def usable(text: str) -> str | None:
        if PROCESS_NOTE.search(text):
            return None
        bad = False

        def word(m: re.Match) -> str:
            nonlocal bad
            w = m[0]
            if w in names.eur.address_of:
                new = names.name(w)
            elif HAS_ADDRESS.search(w):
                where = re.search(r"ov(\d{3})_", w)
                at = HAS_ADDRESS.search(w)
                there = names.address(int(at[0], 16), f"ov{where[1]}" if where else module)
                new = None if there is None else w[:at.start()] + f"{there:08x}" + w[at.end():]
            elif short := SHORT_ADDRESS.search(w):
                there = names.short(short, module)
                new = None if there is None else w[:short.start()] + there + w[short.end():]
            else:
                return w
            bad = bad or new is None
            return new or w

        text = re.sub(r"\w+", word, text)
        return None if bad else text

    whole = usable(comment)
    if whole is not None:
        return whole
    if comment.startswith("//"):
        return ""
    lines = [re.sub(r"^\s*\*? ?", "", line) if i else line.strip() for i, line in
             enumerate(comment[2:-2].strip("*").split("\n"))]
    kept: list[str] = []
    for paragraph in re.split(r"\n\s*\n", "\n".join(lines).strip()):
        same = usable(paragraph)
        if same is not None:
            kept.append(same)
        elif not re.search(r"^\s|\S {2,}\S|\t|^[-*\d]", paragraph, re.M):       # prose, not a table
            sentences = [s for s in map(usable, SENTENCE.split(" ".join(paragraph.split()))) if s]
            if sentences:
                kept.append(textwrap.fill(" ".join(sentences), 100))
    text = "\n\n".join(k for k in kept if not re.fullmatch(r"\w+:?", k.strip())).strip()
    if "\n" not in text:
        return f"/* {text} */" if re.search(r"\w", text) else ""
    return "/* " + "\n".join(f" * {line}".rstrip() if i else line for i, line in enumerate(text.split("\n"))) + "\n */"


DECLARATOR = re.compile(r"(?P<type>.*?)(?P<own>[*\s]*\b(?P<name>[A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*|\([^()]*\)\s*)*)", re.S)


def without_declarators(declaration: str, gone: set[str]) -> str:
    """An `extern` declaration without the names in `gone`; empty if it needs them or nothing is left."""
    # Comments and strings become blanks of the same length, so that places in both texts agree.
    plain = "".join(" " * len(p) if i % 2 else p for i, p in enumerate(PIECES.split(declaration)))
    end, depth, edges = plain.index(";"), 0, [-1]
    for at, c in enumerate(plain[:end]):
        depth += (c in "([") - (c in ")]")
        if c == "," and not depth:
            edges.append(at)
    parts = [(a + 1, b) for a, b in zip(edges, [*edges[1:], end], strict=True)]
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


def translate(text: str, names: Names, module: str, own_headers: set[str],
              header: bool = False, depth: int = 1) -> tuple[str, list[str]]:
    """Translate one source or header; returns the text and the names without a counterpart."""
    symbols = names.eur.address_of

    def code_words(source: str) -> Counter:
        return Counter(w for i, p in enumerate(PIECES.split(source)) if not i % 2 for w in WORD.findall(p))

    count = code_words(text)
    unknown = {w for w in count if w in symbols and names.name(w) is None}
    if unknown:     # a declaration nobody uses is no reason to refuse the file
        def drop(m: re.Match) -> str:
            here = code_words(m[0])
            gone = [w for w in here if w in unknown and (header or here[w] == count[w])]
            return without_declarators(m[0], set(gone)) if gone else m[0]
        text = EXTERN.sub(drop, text)
        unknown &= set(code_words(text))
    if '"game/' in text:
        for m in reversed(list(INCLUDE.finditer(uncommented(text)))):
            at = m.start(1)
            if text[at - 1] == '"' and m[1] in own_headers:
                text = text[:at] + "../" * depth + text[at:]
    out = []
    for i, piece in enumerate(PIECES.split(text)):
        if i % 2 == 0:
            piece = WORD.sub(lambda m: (names.name(m[0]) or m[0]) if m[0] in symbols else m[0], piece)
            if out and out[-1] == "" and i > 1:     # a comment went: take its empty line with it
                piece = re.sub(r"^[ \t]*\n", "", piece) if text_before_is_blank(out) else piece
        elif piece[0] == "/":
            piece = translate_comment(piece, names, module)
        out.append(piece)
    return "".join(out).lstrip("\n"), sorted(unknown)


def text_before_is_blank(parts: list[str]) -> bool:
    before = "".join(parts)
    return not before or before.endswith("\n")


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


def compile_unit(root: Path, shadow: Path, region: str, path: str, text: str) -> Path | str:
    """Compile `text` as `path` inside the shadow tree; returns the object or the compiler's message."""
    if root not in SETUP:
        SETUP[root] = compiler_setup(root)
    flags, tiers = SETUP[root]
    source = shadow / path
    source.parent.mkdir(parents=True, exist_ok=True)
    source.write_text(text, encoding="utf-8", newline="\n")
    built = source.with_name(source.name + ".o")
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
                if info >> 4 == 1 and 0 < index < count:
                    data = info & 15 == 1 and sections[index][2] & 2 and value + size <= sections[index][5]
                    built.defines.append((text(section[6], name), names[index], places[index] + value, size if data else 0))
    return built


def differences(region: Region, objects: list, module: str, ranges: Ranges, built_path: Path) -> list[str]:
    """Everything that sets a compiled file apart from the original at `ranges`."""
    built = read_built(built_path)
    relocs = read_object(built_path).relocs
    aims = {ref.target for s in ranges for ref in relocs.get(s, {}).values()}
    out = [f"section {s} is not registered" for s in built.images      # unused constants are not linked
           if s not in ranges and (s != ".rodata" or s in aims)]
    for section, (start, end) in ranges.items():
        image = built.images.get(section)
        if image is None:
            out.append(f"no section {section}")
            continue
        slack = {".text": 0, ".init": 0, ".bss": 31}.get(section, 3)      # up to the alignment of what follows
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
        for at in sorted(set(wanted) | set(have)):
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
                if any(o.accepts(original_name, add, built_ref.target, built_ref.addend) for o in objects):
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


def target_path(source: str, region: Region, names: Names, module: str, renames: dict[str, str],
                existing: str | None) -> str:
    folder, _, file = source.removeprefix("src/").rpartition("/")
    stem, extension = os.path.splitext(file)
    stem, routing = split_routing_suffix(stem)
    if existing and not existing.endswith(".s"):
        old, _ = split_routing_suffix(os.path.splitext(os.path.basename(existing))[0])
        new = renames.get(old, old)
    elif stem in names.eur.address_of:
        new = names.name(stem) or stem
    else:
        at = HAS_ADDRESS.search(stem)
        there = names.address(int(at[0], 16), module) if at else None
        new = stem[:at.start()] + f"{there:08x}" + stem[at.end():] if there else stem
    return f"src/{region.name}/{folder}/{new}{routing}{extension}"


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
            if there is None:
                port.problems.append(f"its {section} has no proven place")
                return port
            low, high = region.sections.get(module, {}).get(section, (0, 0))
            if there[0] != module or not low <= there[1] < there[1] + b - a <= high:
                port.problems.append(f"outside the region's {section}")
                return port
            port.ranges[section] = (there[1], there[1] + b - a)
    port.text, unknown = translate((root / source).read_text(encoding="utf-8"), names, module, own_headers,
                                   depth=source.count("/") - 1)
    if unknown:
        port.problems.append("unknown names " + " ".join(unknown))
    elif port.same_code and len(functions) == 1:
        port.text = regional_call(port.text, names, (module, start), equal[module, start], port.size)
    port.target = target_path(source, region, names, module, renames,
                              owner.get((module, next(iter(port.ranges.values()))[0])))
    return port


def check_paths(ports: list[Port]) -> None:
    """Two compilers must never write the same shadow file."""
    paths = Counter(os.path.normcase(p.target) for p in ports if not p.problems)
    for port in ports:
        if not port.problems and paths[os.path.normcase(port.target)] > 1:
            port.problems.append("another port has the same path")


def settle(root: Path, ports: list[Port], region: Region, renames: dict[str, str]) -> list[Port]:
    """Keep ports that replace whole entries and define every name still needed.

    A name inside the entry of a file is defined only if that file says so; dsd defines the rest itself.
    So a port may not take a name that its holder lacks, nor hold a name that it lacks and others take.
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
                    if (key[1] > a and region.symbol_at.get(key) == name and not name.endswith("_alias")
                            and (key in region.ambiguous or re.fullmatch(r"data_(?:ov\d+_)?[0-9a-f]{8}", name)
                                 or name in readers)):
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
        """The names in the code of a file, or only the labels of a `.s`. A new text is never cached: it can change."""
        if text is None and (unit, labels) in known_words:
            return known_words[unit, labels]
        code = substitute((root / unit).read_text(encoding="utf-8") if text is None else text, renames)
        code = re.sub(r";.*", "", code) if unit.endswith(".s") else "".join(PIECES.split(code)[::2])
        found = set(re.findall(r"^\s*([\w.]+):", code, re.M)) if labels and unit.endswith(".s") else set(WORD.findall(code))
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
        # A gap or a staying reader still needs the original name. A replacement
        # has passed differences(), so its actual relocations tell us what it needs.
        # Repeat after every rejection: an old reader can come back.
        used = {name for p in good for name in p.refers}
        for unit in stays:
            used.update(words(unit, False))
        for port in good:
            for name in interior.get(port.target, ()):
                if name in used or any(holder(site) not in ported for site in readers[name]):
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


def own_game_headers(root: Path, eur: Region) -> set[str]:
    """The headers of include/game that name EUR addresses, and those that include one of them."""
    text = {f"game/{p.name}": "".join(PIECES.split(p.read_text(encoding="utf-8"))[::2])
            for p in (root / "include/game").glob("*.h")}
    includes = {n: set(INCLUDE.findall(uncommented((root / "include" / n).read_text(encoding="utf-8")))) for n in text}
    own = {n for n, t in text.items() if any(w in eur.address_of for w in WORD.findall(t))}
    while more := {n for n, inc in includes.items() if n not in own and any(i in own or f"game/{i}" in own for i in inc)}:
        own |= more
    return own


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
        module = re.search(r"ov(\d{3})_[^/]*$", path)
        source = byte_pointer_macros((root / path).read_text(encoding="utf-8"), names, objects)
        text, unknown = translate(source, names, f"ov{module[1]}" if module else "main", own,
                                  header=True, depth=path.count("/") - 1)
        if path.startswith("include/"):
            text = re.sub(r'(#include\s+")(\w+\.h)', lambda m: m[1] + (
                "" if f"game/{m[2]}" in own else "game/") + m[2], text)
        target = path.replace("include/", f"src/{region}/", 1) if path.startswith("include/") \
            else path.replace("src/", f"src/{region}/", 1)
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
    out: dict[str, str] = {}
    refused = []
    for key, name in eur.symbol_at.items():
        old = other.symbol_at.get(mapping.get(key, ("", 0)))
        if not re.fullmatch(r"[A-Za-z_]\w*", name) or PLACEHOLDER.match(name) or old is None:
            continue
        new = name.replace(f"{key[1]:08x}", f"{mapping[key][1]:08x}")
        stray = HAS_ADDRESS.search(new.replace(f"{mapping[key][1]:08x}", ""))
        if new == old or stray:     # a name that carries the address of something else says nothing here
            continue
        proven = PLACEHOLDER.match(old) or key in functions and equal.get(key) == mapping[key]
        why = ("has another real name" if not proven else "the name is used there already"
               if new in other.address_of or new in out.values() else "a baseline names the symbol"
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


def protect_declarations(root: Path, region: Region, headers: dict[str, str], renames: dict[str, str],
                         removed: dict[str, dict[str, str]] | None = None) -> set[str]:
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
    for source in region.units:
        if not source.startswith(f"src/{region.name}/") or not source.endswith((".c", ".cpp")):
            continue
        text = (root / source).read_text(encoding="utf-8")
        if "extern" not in text:
            continue
        for include in INCLUDE.findall(uncommented(text)):
            path = os.path.normpath(os.path.join(os.path.dirname(source), include)).replace("\\", "/")
            if path not in added:
                continue
            plain = "".join(PIECES.split(text)[::2])
            for m in EXTERN_ANYWHERE.finditer(plain):
                item = declaration(substitute(m[0], renames))
                if item and item[0] in added[path]:
                    expected, line = added[path][item[0]]
                    if item[1] != expected:
                        headers[path] = headers[path].replace(line, "")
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
    includes = list(INCLUDE.finditer(uncommented(port.text)))
    if lines and includes:
        at = port.text.find("\n", includes[-1].end())
        if at >= 0:
            port.text = port.text[:at + 1] + "\n" + "".join(dict.fromkeys(lines)) + port.text[at + 1:]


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
    own = own_game_headers(root, eur)
    fakes = {line.split("\t")[1] for line in (root / "tools/fake_match_baseline.txt").read_text(
        encoding="utf-8").splitlines() if "\t" in line}
    headers, unknown = region_headers(root, names, own)
    headers = {p: t for p, t in headers.items() if in_modules(p, modules)}
    removed = {}
    changed = protect_declarations(root, other, headers, renames, removed)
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
        for path, text in after.items():
            (shadow / path).parent.mkdir(parents=True, exist_ok=True)
            (shadow / path).write_text(text, encoding="utf-8", newline="\n")

        @lru_cache(maxsize=1024)
        def on_disk(path: str) -> str | None:
            return (root / path).read_text(encoding="utf-8") if (root / path).is_file() else None

        def updated(path: str) -> str | None:
            return after[path] if path in after else on_disk(path)

        def prove(port: Port) -> None:
            if not port.problems:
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
                port.problems += differences(other, objects, port.module, port.ranges, built)
                for name, section, offset, size in read_built(built).defines:
                    if section in port.ranges:
                        port.defines.add(name)
                        start, end = port.ranges[section]
                        if size and start + offset + size <= end:
                            port.data_objects[name] = (start + offset, start + offset + size)
                port.refers = {ref.target for rows in read_object(built).relocs.values() for ref in rows.values()}

        list(pool.map(prove, ports))
        good = settle(root, ports, other, renames)
        planned = None
        if pending is not None:
            planned = planned_delinks(module_dirs(root, region), good, names)
            if proven_objects.load(root, region, pending=pending, planned=planned) != original:
                raise proven_objects.ProvenObjectsError("the object list changed during planning")
            check_replacements(root, other, good, renamed_objects(deferred, renames))

        # Files of the region that stay as they are must still compile to the same with the new headers.
        gone = {u for p in good for u in p.replaces} | {p.target for p in good}

        stays = []
        for u, (m, r) in other.units.items():
            if not u.startswith(f"src/{region}/") or u in gone or not u.endswith((".c", ".cpp")):
                continue
            selected = not modules or m in modules
            if not selected and not changed:
                continue
            text = on_disk(u)
            seen = set()
            new = reached_headers(u, text, updated, seen)
            if not selected and changed.isdisjoint(seen):
                continue
            # A module left out gets the global renames only. Check exactly that text.
            final = substitute(text, renames)
            if selected:
                final = keep_declarations(final, substitute(reached_headers(u, text, on_disk), renames), new)
            stays.append(Port(u, m, 0, u, r, final))
        for path in (root / "src" / region).rglob("*.h"):
            copy = shadow / "before" / path.relative_to(root)
            copy.parent.mkdir(parents=True, exist_ok=True)
            copy.write_bytes(path.read_bytes())

        def unchanged(port: Port) -> None:
            text = (root / port.source).read_text(encoding="utf-8")
            both = (compile_unit(root, shadow, region, port.source, port.text),
                    compile_unit(root, shadow / "before", region, port.source, text))
            if isinstance(both[0], str):
                port.problems.append(both[0])
            elif isinstance(both[1], str) or read_built(both[0]).images != read_built(both[1]).images:
                port.problems.append("other bytes than before")

        list(pool.map(unchanged, stays))
    texts = dict.fromkeys(gone) | {p.source: p.text for p in stays} | {p.target: p.text for p in good}
    dropped, unclear = dropped_headers(root, region, modules, headers, texts)
    return {"planned_delinks": planned, "dropped": dropped, "unclear": unclear, "ports": ports, "good": good,
            "stays": stays, "headers": headers, "unknown": unknown,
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


def substitute(text: str, renames: dict[str, str]) -> str:
    return WORD.sub(lambda m: renames.get(m[0], m[0]), text)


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
    kept = {p.target for p in good}
    for unit in {u for p in good for u in p.replaces} - kept:
        (root / unit).unlink(missing_ok=True)
        done["removed"] += 1
    renames = plan["renames"]
    dirs = module_dirs(root, region)
    if renames:
        for directory in dirs.values():
            path = directory / "symbols.txt"
            text = path.read_text(encoding="utf-8")
            write_text(path, re.sub(r"^\S+", lambda m: renames.get(m[0], m[0]), text, flags=re.M))
        for path in (root / "src" / region).rglob("*"):
            if path.suffix in (".c", ".cpp", ".s", ".h"):
                text = path.read_text(encoding="utf-8")
                if (new := substitute(text, renames)) != text:
                    done["renamed in"] += write_text(path, new)
        objects = root / "config" / region / "proven_objects.txt"
        if planned is None and objects.is_file():
            write_text(objects, substitute(objects.read_text(encoding="utf-8"), renames))
    for path, text in plan["headers"].items():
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
        if key in names.map and evidence:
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
    if args.write:
        print("  written:", dict(write_plan(ROOT, args.version, modules, plan)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
