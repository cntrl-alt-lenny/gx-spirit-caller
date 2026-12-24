#!/usr/bin/env python3
"""region_sync.py — carry the EUR C source over to the USA or JPN tree.

EUR is where the C is written and cleaned up; `src/usa/` and `src/jpn/` are derived from it.
This tool derives them again whenever it runs, so an EUR clean-up or rename reaches both regions:

    python tools/region_sync.py --version usa                  # show what would change
    python tools/region_sync.py --version usa --write          # change it
    python tools/region_sync.py --version usa --module ov002 --write --report left.json

How it knows what corresponds to what. Nothing is matched by name or by distance:

  1. Pairs. The functions of each module are aligned in order, by size and by their original
     bytes with every relocated word blanked. Equal functions are pairs when that code is unique.
     Repeated code needs a caller that names the function, or, where nobody calls it, its place:
     as many functions as in EUR between the nearest unique neighbours. Else it is no pair.
  2. Map. The two functions of a pair have their relocations at the same offsets, so the n-th
     target in EUR is the n-th target in the region. Every pair votes. An address with votes for
     two places, or a place claimed by two addresses, has NO mapping: it is refused, not guessed.
     Functions that changed but keep their relocations cannot vote, only object: if they name a
     twin and none of them names the one in the map, that one is refused. This is needed where a
     structure field moved, because then one setter has the code of its neighbour's twin.
  3. Proof. Each translated file is compiled on its own and compared with the region's original:
     the size and bytes of every section, every relocation against relocs.txt by name, the
     address of every name it defines. Only a file without a single difference is written.

What a run writes, for the chosen modules:
  * `src/<region>/<module>/*.h` and `src/<region>/game/*.h`, the EUR headers with this region's
    names. A header without address-bound names stays shared in `include/game/`.
  * the proven `.c`/`.cpp` files; one with data only where the region has a file for it. An existing
    file keeps its name (the baselines go by name), and a proven one replaces the `.s` that covered
    the same addresses.
  * their `delinks.txt` entries, with the data each file owns.
  * the EUR name of a symbol where the region only has a placeholder: symbols.txt, sources, file names.
    Names go by the map, never by their text: most placeholders both regions have are different things.
    `_unk` after an address is a placeholder too. Where the region has another real name, EUR's is
    taken only for a function with the same code. A file named in a baseline line keeps its file name. With --module a name still changes everywhere, but
    only files of those modules get the new file name: take names over with a run without --module.
Comments are translated too. A sentence that names an EUR address without a counterpart, or that
is a note about how the work was organised, is left out. Names of types and struct fields are NOT
translated: `Elem0202c46c` keeps its EUR address in every region.

A file that is not proven is left as it is and listed with the reason (`--report`): so C written by
hand for a function whose original code differs from EUR's survives every run, since the EUR text can
never be proven there. Where the code is the same, the EUR text wins over any hand-made change. A
header that says "region_sync: this region's own header" is never replaced or removed. Without that
line, a header goes that EUR once had and has no more, if after the run no file includes it, also not
one of a module that --module leaves out; each is listed. If that is unclear it stays, and the run says
so. Headers go last, so that a run that stops leaves no include without its file. Any other header that only the region has stays. What stays only gets the new names.
Files that reach into an object by `base + offset` need that object in
`config/<region>/proven_objects.txt`. This tool only carries new names into that file and never adds
a line; it reports the lines it would need (`--propose-objects`).

It needs `extract/<region>` (from a configured build) and the compilers in `tools/mwccarm`.
Start --write from a clean git tree: it changes file by file, and `git restore` is the way back.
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
from dataclasses import dataclass, field
from difflib import SequenceMatcher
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
    """Zero a relocated word; an ARM branch keeps its opcode byte, except where the linker turns bl into blx."""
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
        for unit in parse_delinks_file(directory / "delinks.txt")[1]:
            region.units[unit["source"]] = (module, {s: (a, b) for s, a, b in unit["sections"]})
    return region


# --------------------------------------------------------------------------- the map

Code = dict[Key, tuple[int, bytes]]    # function -> size, original bytes without the relocated words


def function_code(region: Region) -> Code:
    return {(m, at): (size, region.original(m, at, at + size)) for m, rows in region.functions.items()
            for at, size in rows if m != "main" or at >= SECURE_AREA_END}


def data_code(region: Region) -> Code:
    """The same for the data objects with contents: each reaches to the next name."""
    code = {}
    functions = {(m, a) for m, rows in region.functions.items() for a, _ in rows}
    keys = sorted(region.symbol_at)
    for (module, at), (after, end) in zip(keys, keys[1:], strict=False):
        base, image = region.images[module]
        if (module, at) not in functions and after == module and end <= base + len(image):
            code[(module, at)] = (end - at, region.original(module, at, end))
    return code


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
    """What a pair says: the two objects themselves, and the targets of their relocations one by one.

    A target in another module than its twin is a mistake of dsd (overlays share addresses): no evidence.
    """
    out = [(at, there)]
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


def map_addresses(eur: Region, other: Region) -> tuple[dict[Key, Key], dict[Key, Key], dict[Key, Key]]:
    """(map, equal pairs, similar pairs). The map holds an address only when every vote agrees, one to one.

    Many small functions have the same code, so a pair is first trusted when its code occurs once in
    each region. The others join when all they say agrees with the map so far: by what a relocation of
    a trusted pair names, else by their place (in_place). Similar pairs do not vote, they can only
    object: when some of them name a twin and none names that of the map, the address is refused.
    A similar pair that the finished map contradicts is dropped.
    """
    ours, theirs = function_code(eur), function_code(other)
    aligned, similar = align_functions(ours, theirs)
    data, other_data = data_code(eur), data_code(other)
    counts = [Counter((k[0], c) for k, c in code.items()) for code in (ours, theirs)]
    once = {k for k in aligned if all(count[(k[0], ours[k])] == 1 for count in counts)}
    says = {}

    def heard(chosen: dict[Key, Key]) -> tuple[dict[Key, set[Key]], dict[Key, set[Key]]]:
        """What these pairs say: all of it, and only what their relocations say."""
        votes: dict[Key, set[Key]] = defaultdict(set)
        named: dict[Key, set[Key]] = defaultdict(set)
        for pair in chosen.items():
            if pair not in says:
                says[pair] = parallel_targets(eur, other, *pair, (ours.get(pair[0]) or data[pair[0]])[0])
            for i, (x, y) in enumerate(says[pair]):
                votes[x].add(y)
                if i:
                    named[x].add(y)
        return votes, named

    def agreed(votes: dict[Key, set[Key]]) -> dict[Key, Key]:
        single = {x: next(iter(v)) for x, v in votes.items() if len(v) == 1}
        claims = Counter(single.values())
        return {x: y for x, y in single.items() if claims[y] == 1}

    objections = heard(similar)[1]
    refused: set[tuple[Key, Key]] = set()
    while True:
        sure = {k for k in once if (k, aligned[k]) not in refused}
        placed = in_place(aligned, sure, ours, theirs)
        pairs = {k: placed[k] for k in sure}
        for _ in range(10):
            votes, named = heard(pairs)
            mapping, called = agreed(votes), agreed(named)
            back = {y: x for x, y in mapping.items()}
            joined = {}
            for key, code in (ours | data).items():
                there = called.get(key) or placed.get(key)
                if there is None or (key, there) in refused or (theirs.get(there) or other_data.get(there)) != code:
                    continue
                said = parallel_targets(eur, other, key, there, code[0])
                if all(mapping.get(x, y) == y and back.get(y, x) == x for x, y in said):
                    joined[key] = there
            if joined == pairs:
                break
            pairs = joined
        wrong = {(x, y) for x, y in mapping.items() if x in objections and y not in objections[x]}
        wrong |= {(k, aligned[k]) for k in sure if mapping.get(k, aligned[k]) != aligned[k]}
        if wrong <= refused:
            # Similar pairs go by size and place alone, so the map knows better where the two disagree.
            similar = {x: y for x, y in similar.items() if mapping.get(x, y) == y and back.get(y, x) == x}
            return mapping, pairs, similar
        refused |= wrong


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


def translate(text: str, names: Names, module: str, own_headers: set[str],
              header: bool = False) -> tuple[str, list[str]]:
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
    out = []
    for i, piece in enumerate(PIECES.split(text)):
        if i % 2 == 0:
            piece = WORD.sub(lambda m: (names.name(m[0]) or m[0]) if m[0] in symbols else m[0], piece)
            if out and out[-1] == "" and i > 1:     # a comment went: take its empty line with it
                piece = re.sub(r"^[ \t]*\n", "", piece) if text_before_is_blank(out) else piece
        elif piece[0] == "/":
            piece = translate_comment(piece, names, module)
        elif piece.startswith('"game/') and piece[1:-1] in own_headers:
            piece = '"../' + piece[1:]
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
    flags, tiers = SETUP.setdefault(root, compiler_setup(root))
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
    defines: list[tuple[str, str, int]] = field(default_factory=list)       # global name, section, offset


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
                name, value, _size, info, _other, index = struct.unpack_from("<IIIBBH", buf, at)
                if info >> 4 == 1 and 0 < index < count:
                    built.defines.append((text(section[6], name), names[index], places[index] + value))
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
    for name, section, offset in built.defines:
        if section in ranges and name in region.address_of:
            if region.address_of[name][1] & ~1 != (ranges[section][0] + offset) & ~1:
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


def plan_unit(root: Path, source: str, names: Names, equal: dict[Key, Key], similar: dict[Key, Key],
              owner: dict[Key, str], renames: dict[str, str], own_headers: set[str]) -> Port:
    eur, region = names.eur, names.other
    module, ranges = eur.units[source]
    code = ".text" if ".text" in ranges else ".init"        # start-up code has a file of its own
    start, end = ranges.get(code, (0, 0))
    port = Port(source, module, end - start)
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
            port.ranges[section] = (there[1], there[1] + b - a)
    port.text, unknown = translate((root / source).read_text(encoding="utf-8"), names, module, own_headers)
    if unknown:
        port.problems.append("unknown names " + " ".join(unknown))
    port.target = target_path(source, region, names, module, renames,
                              owner.get((module, next(iter(port.ranges.values()))[0])))
    return port


def settle(root: Path, ports: list[Port], region: Region, renames: dict[str, str]) -> list[Port]:
    """The ports that can be written together: every entry replaced as a whole, every name still defined.

    A name inside the entry of a file is defined only if that file says so; dsd defines the rest itself.
    So a port may not take a name that its holder lacks, nor hold a name that it lacks and others take.
    """
    known_words: dict[tuple[str, bool], set[str]] = {}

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
        # Data alone is only taken over where the region has a file for it already.
        good = [p for p in good if p.size or p.replaces]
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
        for port in good:
            for name, unit in missing(port.refers):
                if unit != port.target:
                    port.problems.append(f"nobody defines {name}, which lies in {unit}")
                    bad += 1
        # What dsd delinks itself, and the files that stay, take names from the ports.
        takers = {f"the original at 0x{at:08x}": {region.symbol_at.get((modules_of(there)[0], to), "")}
                  for module, relocs in region.relocs.items() for at, _k, to, _a, there in relocs
                  if holder((module, at)) is None}
        takers.update((unit, words(unit, False)) for unit in stays)
        for taker, names in takers.items():
            for name, unit in missing(names):
                # A piece of a cut listing lacks only what the listing lacked before.
                if unit in ported and ported[unit].source.endswith((".c", ".cpp")) and not ported[unit].problems:
                    ported[unit].problems.append(f"nobody would define {name} any more, which {taker} takes")
                    bad += 1
        if not bad:
            return good


BSS_ITEM = re.compile(r"^[ \t]*\.global\s+(\w+)[ \t]*\n\1:[ \t]*\n(?:[ \t]*\.space\s+(0x[0-9a-f]+|\d+)\s*\n)?", re.M)


def cut_bss(text: str, start: int, end: int, taken: list[tuple[int, int]]) -> list[tuple[int, int, str]] | None:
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
        elif item[1].endswith("_alias") and left and left[-1][1] == at:     # a second name outlives its object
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
        for port in ports:
            port.replaces = sorted({unit for section, (a, b) in port.ranges.items()
                                    for unit in over(port.module, section, a, b)})
            for unit in port.replaces:
                users[unit].append(port)
        bad: set[int] = set()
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
                left = cut_bss(text, *ranges[".bss"], [p.ranges[".bss"] for p in wanting])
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
        if not bad:
            return ports + cuts
        ports = [p for p in ports if id(p) not in bad]


def eur_headers(root: Path) -> list[str]:
    folders = [*(root / "src").glob("overlay*"), root / "src/main"]
    return sorted(p.relative_to(root).as_posix() for f in folders for p in f.rglob("*.h"))


def own_game_headers(root: Path, eur: Region) -> set[str]:
    """The headers of include/game that name EUR addresses, and those that include one of them."""
    text = {f"game/{p.name}": "".join(PIECES.split(p.read_text(encoding="utf-8"))[::2])
            for p in (root / "include/game").glob("*.h")}
    includes = {n: set(re.findall(r'#include\s+"([^"]+)"', (root / "include" / n).read_text(encoding="utf-8"))) for n in text}
    own = {n for n, t in text.items() if any(w in eur.address_of for w in WORD.findall(t))}
    while more := {n for n, inc in includes.items() if n not in own and any(i in own or f"game/{i}" in own for i in inc)}:
        own |= more
    return own


def region_headers(root: Path, names: Names, own: set[str]) -> tuple[dict[str, str], list[str]]:
    """Path -> text of every header the region gets, and the ones that name something unmapped."""
    out, bad = {}, []
    region = names.other.name
    for path in [*eur_headers(root), *sorted(f"include/{n}" for n in own)]:
        module = re.search(r"ov(\d{3})_[^/]*$", path)
        text, unknown = translate((root / path).read_text(encoding="utf-8"), names,
                                  f"ov{module[1]}" if module else "main", own, header=True)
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


def take_names(root: Path, eur: Region, other: Region, mapping: dict[Key, Key],
               equal: dict[Key, Key]) -> tuple[dict[str, str], list[str]]:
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
               if old in held else "")
        if why:
            refused.append(f"{old} is {name} in EUR: {why}")
        else:
            out[old] = new
    for old, new in out.items():
        key = other.address_of.pop(old)
        other.address_of[new] = key
        other.symbol_at[key] = new
    return out, refused


def make_plan(root: Path, region: str, modules: set[str], jobs: int) -> dict:
    eur, other = load_region(root, "eur"), load_region(root, region)
    objects = proven_objects.load(root, region)
    mapping, equal, similar = map_addresses(eur, other)
    renames, refused = take_names(root, eur, other, mapping, equal)
    held_files = baselined(root, region)[1]
    file_names = file_renames(renames, held_files)
    names = Names(eur, other, mapping)
    own = own_game_headers(root, eur)
    fakes = {line.split("\t")[1] for line in (root / "tools/fake_match_baseline.txt").read_text(
        encoding="utf-8").splitlines() if "\t" in line}
    headers, unknown = region_headers(root, names, own)
    headers = without_own(root, headers)
    owner = {(m, next(iter(r.values()))[0]): u for u, (m, r) in other.units.items() if r}
    ports = [plan_unit(root, unit, names, equal, similar, owner, file_names, own)
             for unit, (module, ranges) in eur.units.items()
             if ranges and unit.endswith((".c", ".cpp")) and unit.startswith("src/")
             and (module != "main" or min(ranges.values())[0] >= SECURE_AREA_END) and (not modules or module in modules)]
    for port in ports:
        if port.source in fakes and port.target not in fakes:
            port.problems.append("a known fake match")
    with tempfile.TemporaryDirectory() as temporary, ThreadPoolExecutor(jobs) as pool:
        shadow = Path(temporary)
        for path, text in all_headers(root, region, headers, renames).items():
            (shadow / path).parent.mkdir(parents=True, exist_ok=True)
            (shadow / path).write_text(text, encoding="utf-8", newline="\n")

        def prove(port: Port) -> None:
            if not port.problems:
                built = compile_unit(root, shadow, region, port.target, port.text)
                if isinstance(built, str):
                    port.problems.append(f"compile error: {built}")
                    return
                port.problems += differences(other, objects, port.module, port.ranges, built)
                port.defines = {name for name, *_ in read_built(built).defines}
                port.refers = {ref.target for rows in read_object(built).relocs.values() for ref in rows.values()}

        list(pool.map(prove, ports))
        good = settle(root, ports, other, renames)

        # Files of the region that stay as they are must still compile to the same with the new headers.
        gone = {u for p in good for u in p.replaces} | {p.target for p in good}
        after = all_headers(root, region, headers, renames)

        def on_disk(path: str) -> str | None:
            return (root / path).read_text(encoding="utf-8") if (root / path).is_file() else None

        def declared(unit: str) -> str:
            """The text of a file that stays, with the new names and with what its headers no longer declare."""
            text = on_disk(unit)
            return keep_declarations(substitute(text, renames), substitute(reached_headers(unit, text, on_disk), renames),
                                     reached_headers(unit, text, lambda path: after.get(path) or on_disk(path)))

        stays = [Port(u, m, 0, u, r, declared(u))
                 for u, (m, r) in other.units.items() if u.startswith(f"src/{region}/") and u not in gone
                 and u.endswith((".c", ".cpp")) and (not modules or m in modules)]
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
    return {"dropped": dropped, "unclear": unclear, "ports": ports, "good": good, "stays": stays, "headers": headers, "unknown": unknown,
            "renames": renames, "refused": refused, "names": names}


def reached_headers(path: str, text: str, read: Callable[[str], str | None]) -> str:
    """The text of the headers of the region and of include/ that a file includes, also through others."""
    out, todo, seen = [], [(path, text)], set()
    while todo:
        user, content = todo.pop()
        for name in INCLUDE.findall(content):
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
    used, known = set(WORD.findall("".join(PIECES.split(text)[::2]))), set(WORD.findall(new))
    known |= {w for m in EXTERN_ANYWHERE.finditer("".join(PIECES.split(text)[::2])) for w in WORD.findall(m[0])}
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
        if objects.is_file():
            write_text(objects, substitute(objects.read_text(encoding="utf-8"), renames))
    for path, text in plan["headers"].items():
        if in_modules(path, modules):
            done["headers"] += write_text(root / path, text)
    for port in good:
        done["files"] += write_text(root / port.target, port.text)
    for port in plan["stays"]:
        done["declarations kept"] += write_text(root / port.target, port.text)
    for module, directory in dirs.items():
        ports = [p for p in good if p.module == module and not is_entered(p, plan["names"].other)]
        if ports:
            path = directory / "delinks.txt"
            done["delinks"] += write_text(path, new_delinks(path.read_text(encoding="utf-8"), ports))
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
    args = ap.parse_args(argv)
    modules = set(args.module)
    plan = make_plan(ROOT, args.version, modules, args.jobs)
    good: list[Port] = plan["good"]
    left = sorted((p for p in plan["ports"] if p.problems and p.size), key=lambda p: -p.size)
    files = [p for p in good if p.size]
    print(f"{args.version}: {len(files)} files proven, {sum(p.size for p in files)} bytes; "
          f"{sum(p.target not in plan['names'].other.units for p in files)} of them new")
    groups = Counter()
    for p in left:
        kind = reason(p)
        groups[kind, "files"] += 1
        groups[kind, "bytes"] += p.size
    for kind in sorted({k for k, _ in groups}):
        print(f"  left, {kind}: {groups[kind, 'files']} files, {groups[kind, 'bytes']} bytes")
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
    for line in plan["refused"]:
        print(f"  name not taken over: {line}")
    if args.report:
        args.report.write_text(json.dumps([{
            "file": p.source, "size": p.size, "equal_code": p.same_code, "target": p.target,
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
