#!/usr/bin/env python3

"""
rename_symbol.py — rename one symbol across the dsd config.

Every time the decomper matches a function, the placeholder name
(`func_020abcde`) gets promoted to a real name (e.g. `Duel_DrawCard`).
That means editing a line in exactly one `config/<ver>/**/symbols.txt`
file — easy to miss, easy to edit the wrong overlay's file by accident,
easy to clobber an existing symbol. This tool automates the edit with
safety checks so you can't silently corrupt the config.

Usage:
    python tools/rename_symbol.py <old_name> <new_name>
    python tools/rename_symbol.py <old_name> <new_name> --version eur
    python tools/rename_symbol.py <old_name> <new_name> --dry
    python tools/rename_symbol.py <old_name> <new_name> --cascade
    python tools/rename_symbol.py func_0200634c <new_name> --cascade --version eur
    python tools/rename_symbol.py --list names.tsv --version eur --cascade [--dry-run]
    python tools/rename_symbol.py --undo

Safety checks:
  - Without --cascade, <old_name> must exist in exactly ONE symbols.txt
    under config/. If it's not found or ambiguous, the tool refuses to
    edit anything.
  - --cascade plans the rename independently for each selected region,
    then updates matching source content, filenames, delinks.txt,
    proven_objects.txt, the two baselines, the matched-pairs corpus and
    docs/ledger/call-mismatches.tsv.
    Nothing is written unless the whole plan is valid, and if a write
    then fails, every file is put back. With no --version it covers EUR,
    USA, and JPN.
  - A name that ends in an address (`func_...`, `data_...`, or a partial
    name such as `Text_02005088`) means a different object in each
    region, so --cascade refuses it without --version. Find the twins
    with find_region_siblings.py and rename each region on its own.
  - --cascade refuses names the C++ compiler makes (`_Z...`,
    `__sinit_<file>.cpp`), and a rename that would change one of them.
  - --cascade refuses to edit a libs/ or include/ file that another
    region also uses while that region has its own symbol `<old_name>`.
  - In the baselines it changes names only, never adds or removes a line;
    tools/check_baseline_growth.py checks that against symbols.txt.
  - It warns when a fake-match line quotes source with the old name (that
    counts as growth), when the address has a second name (rename only
    one of the two per pull request), or when the cross-region alias
    list stores the old name.
  - <new_name> must not already be used by any other symbol anywhere
    in config/ (collisions would break the linker / objdiff).
  - <new_name> must be a valid C identifier
    (`[A-Za-z_][A-Za-z0-9_]*`).

--list renames many symbols of one region at once (always a cascade; --batch is the same option):
one plan, the same checks, one write. Each line of the file is `<old_name><TAB><new_name>`; a
header line and lines starting with `#` are skipped. A file with more columns is refused: one of
them may say "do not take". All names change at the same moment, so a new name must be free before
the run: no chains (a to b, b to c) in one list. Every refused line is reported, and one refused
line refuses the whole list. --dry-run reports what the rest would change.

If a list stops half-way: Ctrl-C and write errors put every file back. After a kill or a power cut:

    python tools/rename_symbol.py --undo

It gives back the files that the list was changing, as they are in the last commit, and touches no
other file. So the tool starts a list only when config, src, libs, include, tools and the ledger
have no uncommitted or untracked file, and stops if a commit arrives while it plans.

Without --cascade or --list only symbols.txt changes; update the source yourself.
relocs.txt never needs a change: it holds addresses, not names. Tests, tools and other docs that quote an
old name are not changed; --list names them.

Exit codes:
    0 - renamed (or --dry would have renamed)
    1 - validation error (bad identifier, collision)
    2 - <old_name> not found, or ambiguous across files
"""

from __future__ import annotations

import argparse
import json
import os
import re
import subprocess
import sys
from collections.abc import Callable, Iterator
from concurrent.futures import ThreadPoolExecutor
from contextlib import contextmanager
from dataclasses import dataclass, field
from pathlib import Path
from typing import TypeVar, cast

sys.path.insert(0, str(Path(__file__).resolve().parent))
import baseline_file  # noqa: E402
import check_call_mismatches as calls  # noqa: E402
from progress import _strip_c_comments_and_literals  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
CONFIG = ROOT / "config"
T = TypeVar("T")

# mwldarm/mwccarm accept the full C identifier set; `.` also appears
# inside some dsd-synthetic names (e.g. `.L_02021008`), so we permit
# that as a leading character too — but the linker treats it as a local
# label, so renaming *into* `.L_*` makes no sense. Keep new_name strict.
IDENT_RE = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")


# The last part of a placeholder or partial name: an address, which is only
# true for one region.
ADDRESS_RE = re.compile(r"_[0-9a-f]{8}$")


# While a cascade is planned nothing is written, so each file and folder is read once (60 MB).
_seen: dict[tuple[str, Path], object] | None = None


@contextmanager
def _reading_once() -> Iterator[None]:
    global _seen
    outer, _seen = _seen, {} if _seen is None else _seen
    try:
        yield
    finally:
        _seen = outer


def _once(kind: str, path: Path, load: Callable[[], T]) -> T:
    if _seen is None:
        return load()
    if (kind, path) not in _seen:
        _seen[(kind, path)] = load()
    return cast(T, _seen[(kind, path)])


def _read(path: Path) -> str:
    # Not the platform's default encoding: on Windows that is cp1252.
    return _once("text", path, lambda: path.read_text(encoding="utf-8", errors="surrogateescape"))


def _write(path: Path, text: str) -> None:
    # LF on every platform (.editorconfig); Windows would write CRLF.
    with path.open("w", encoding="utf-8", errors="surrogateescape", newline="\n") as f:
        f.write(text)


def _relative(path: Path) -> str:
    return path.relative_to(ROOT).as_posix()


def find_symbol(name: str, version_filter: str | None) -> list[tuple[Path, int]]:
    """Return (symbols_file, line_number) for every non-comment line
    in config/**/symbols.txt whose first whitespace-separated token is
    exactly `name`. Line numbers are 1-indexed."""
    scope = CONFIG / version_filter if version_filter else CONFIG
    if not scope.is_dir():
        return []
    hits: list[tuple[Path, int]] = []
    for symbols_file in scope.rglob("symbols.txt"):
        with symbols_file.open(encoding="utf-8", errors="surrogateescape") as f:
            for line_no, line in enumerate(f, start=1):
                stripped = line.strip()
                if not stripped or stripped.startswith("#"):
                    continue
                first_token = stripped.split(None, 1)[0]
                if first_token == name:
                    hits.append((symbols_file, line_no))
    return hits


def rewrite_first_token(path: Path, line_no: int, old: str, new: str) -> None:
    """Replace the first token of line `line_no` (1-indexed) in `path`."""
    _write(path, _with_first_tokens(path, [(line_no, old)], {old: new}))


def _with_first_tokens(path: Path, hits: list[tuple[int, str]], names: dict[str, str]) -> str:
    """The text of `path` with the new name as the first token of each (line, old name).
    Asserts that the first token is the old name; everything after it is
    preserved verbatim."""
    lines = _read(path).splitlines(keepends=True)
    for line_no, old in hits:
        target = lines[line_no - 1]
        lead_len = len(target) - len(target.lstrip())
        end = lead_len + len(old)
        assert target[lead_len:end] == old, (
            f"token mismatch at {path}:{line_no} "
            f"(expected {old!r} as first token)"
        )
        lines[line_no - 1] = target[:lead_len] + names[old] + target[end:]
    return "".join(lines)


REGIONS = ("eur", "usa", "jpn")
# Valid identifiers that no symbol can have.
KEYWORDS = frozenset(
    "asm auto bool break case catch char class const continue default delete do double else enum extern "
    "false float for friend goto if inline int long namespace new operator private protected public "
    "register return short signed sizeof static struct switch template this throw true try typedef "
    "typename union unsigned using virtual void volatile wchar_t while".split())
CPP_SUFFIXES = {".cpp", ".hpp"}
SOURCE_SUFFIXES = {".c", ".s", ".h", ".inc"} | CPP_SUFFIXES
_INCLUDE_RE = re.compile(r'^\s*#\s*include\s*["<]([^">]+)[">]', re.MULTILINE)


class Refused(ValueError):
    """What forbids the renames: (old name, reason) each."""

    def __init__(self, problems: list[tuple[str, str]]) -> None:
        self.problems = problems
        super().__init__("\n".join(dict.fromkeys(text for _, text in problems)))


@dataclass
class Plan:
    """Every edit of one cascade. Building it writes nothing."""

    symbols: list[tuple[Path, int, str]] = field(default_factory=list)
    renames: list[tuple[Path, Path]] = field(default_factory=list)
    sources: list[Path] = field(default_factory=list)
    delinks: list[Path] = field(default_factory=list)
    proven: list[Path] = field(default_factory=list)
    corpora: list[Path] = field(default_factory=list)
    baselines: dict[Path, str] = field(default_factory=dict)  # new text
    baseline_lines: int = 0
    ledger: str | None = None  # new text
    ledger_lines: int = 0
    warnings: list[str] = field(default_factory=list)


def _files(root: Path) -> list[Path]:
    if not root.is_dir():
        return []
    return _once("files", root, lambda: sorted(
        p for p in root.rglob("*") if p.suffix in SOURCE_SUFFIXES and p.is_file()))


def _region_files(region: str) -> list[Path]:
    """The src/ files that belong to one region only."""
    src_root = ROOT / "src"
    # EUR compiles the shared src/main + src/overlay* tree; USA/JPN compile
    # their complete region-specific mirror. Do not mix the trees: the same
    # placeholder token can name different functions at the same address in
    # each region.
    if region != "eur":
        return _files(src_root / region)
    return [
        path for path in _files(src_root)
        if path.relative_to(src_root).parts[0] not in ("usa", "jpn")
    ]


def _delinks_files(region: str) -> list[Path]:
    return sorted((CONFIG / region).rglob("delinks.txt"))


def _shared_files_used(region: str) -> set[Path]:
    """The libs/ files that `region` compiles, and the headers that its files include."""
    shared = [*_files(ROOT / "libs"), *_files(ROOT / "include")]
    units = {line for path in _delinks_files(region) for line in _read(path).splitlines()}
    used = {path for path in shared if f"{_relative(path)}:" in units}
    by_name: dict[str, list[Path]] = {}
    for path in shared:
        by_name.setdefault(path.name, []).append(path)
    # Follow headers that include a header: the file beside the including one (a region has its
    # own copy of some headers, src/usa/game/), or else any shared file of that name.
    pending = [*_region_files(region), *used]
    while pending:
        source = pending.pop()
        for name in _INCLUDE_RE.findall(_read(source)):
            beside = Path(os.path.normpath(source.parent / name))
            for path in [beside] if beside.is_file() else by_name.get(Path(name).name, []):
                if path not in by_name.get(path.name, []):
                    continue
                if path not in used:
                    used.add(path)
                    pending.append(path)
    return used


def _file_stems(name: str) -> tuple[str, ...]:
    """File names that stand for a symbol: func_ov020_X.c, and also ov020_X.c, main_X.c."""
    match = re.fullmatch(r"func_(ov\d{3}_)?([0-9a-f]{8})", name)
    return (name, f"{match[1] or 'main_'}{match[2]}") if match else (name,)


_WORD_RE = re.compile(r"[A-Za-z0-9_]+")


def _words(text: str) -> set[str]:
    return set(_WORD_RE.findall(text))


def _rename_words(text: str, names: dict[str, str]) -> str:
    return _WORD_RE.sub(lambda match: names.get(match[0], match[0]), text)


def _cpp_problems(names: dict[str, str], regions: tuple[str, ...]) -> list[tuple[str, str]]:
    """C++ symbols are made from the source, so a word swap cannot rename them."""
    problems = [
        (pair[0], f"'{name}' is made by the C++ compiler from the class, function or file "
         "name. Change that name in the .cpp file, then rename the symbols.txt "
         "line without --cascade")
        for pair in names.items() for name in pair
        if name.startswith("_Z") or ".cpp" in name
    ]
    for region in regions:
        for symbols in sorted((CONFIG / region).rglob("symbols.txt")):
            for line in _read(symbols).splitlines():
                name = line.split(None, 1)[0] if line.strip() else ""
                if not name.startswith(("_Z", "__sinit_")):
                    continue
                problems += [
                    (old, f"'{old}' is also part of the C++ symbol '{name}' in {region}, "
                     "which the compiler makes; rename both by hand")
                    for old in names
                    if (name.startswith("_Z") and old in name)
                    or name.startswith(f"__sinit_{old}.")
                ]
    return problems


def _plan_baselines(names: dict[str, str], regions: tuple[str, ...], plan: Plan) -> None:
    """Spell the baseline lines with the new names; warn about what stays text."""
    units = {_relative(source): _relative(destination) for source, destination in plan.renames}
    for name in ("reference_baseline.txt", "fake_match_baseline.txt"):
        path = ROOT / "tools" / name
        if not path.is_file():
            continue
        comments = [line for line in _read(path).splitlines() if line.startswith("#")]
        entries, changed = [], 0
        for entry in baseline_file.parse(_read(path), source=name)[1]:
            fields = list(entry)
            if len(fields) == 4:
                fields[1] = units.get(fields[1], fields[1])
                if fields[0] in regions:
                    fields[3] = _rename_words(fields[3], names)
                elif fields[0] not in REGIONS and names.keys() & _words(fields[3]):
                    plan.warnings.append(
                        "this fake-match line quotes source with the old name; the new "
                        f"line counts as baseline growth: {' '.join(entry)}"
                    )
            changed += tuple(fields) != entry
            entries.append(fields)
        if changed:
            plan.baselines[path] = "\n".join([*comments, *map("\t".join, sorted(entries))]) + "\n"
            plan.baseline_lines += changed
    if plan.baselines:
        plan.warnings += _second_names(names, plan)
    aliases = ROOT / "tools" / "cross_region_aliases.json"
    listed = {row.get("name") for row in json.loads(_read(aliases))} if aliases.is_file() else set()
    plan.warnings += [
        f"'{old}' is in tools/cross_region_aliases.json; regenerate it with "
        "tools/cross_region_aliases.py --write"
        for old in names if old in listed
    ]


def _second_names(names: dict[str, str], plan: Plan) -> list[str]:
    """Warn about addresses with two names: only one of them can be followed at a time."""
    warnings: list[str] = []
    for path in dict.fromkeys(path for path, _, _ in plan.symbols):
        at: dict[str, list[str]] = {}
        for row in (line.split() for line in _read(path).splitlines()):
            if len(row) > 2:
                at.setdefault(row[2], []).append(row[0])
        for found in at.values():
            if len(found) > 1 and names.keys() & set(found):
                listed = " and ".join(f"'{name}'" for name in found)
                warnings.append(
                    f"{listed} are names of one address. Rename only one of them in a pull request: "
                    "check_baseline_growth.py cannot tell which is which and refuses it"
                )
    return warnings


_CORPUS_RE = re.compile(r'"(name|c_path)":"([^"]*)"')


def _corpus_text(text: str, names: dict[str, str], plan: Plan) -> str:
    """tools/corpus/ text with the JSON fields that the renames change."""
    paths = {_relative(source): _relative(destination) for source, destination in plan.renames}

    def field_text(match: re.Match[str]) -> str:
        new = (names if match[1] == "name" else paths).get(match[2], match[2])
        return f'"{match[1]}":"{new}"'

    return _CORPUS_RE.sub(field_text, text)


def _plan_ledger(names: dict[str, str], regions: tuple[str, ...], plan: Plan) -> None:
    """Names and paths in the ledger of call mismatches; its next --write finds each reason by them."""
    path = ROOT / calls.LEDGER
    if not path.is_file():
        return
    paths = {_relative(source): _relative(destination) for source, destination in plan.renames}
    edited = {_relative(source) for source in plan.sources}
    head, *old = _read(path).splitlines()
    new = []
    for line in old:
        fields = line.split("\t")
        if len(fields) != 5:
            raise ValueError(f"{_relative(path)}: not the known five columns: {line[:80]!r}")
        if calls.region_of(fields[3]) in regions or fields[3] in edited:
            fields[1] = names.get(fields[1], fields[1])
        fields[2:4] = [paths.get(name, name) for name in fields[2:4]]
        new.append("\t".join(fields))
    plan.ledger_lines = sum(a != b for a, b in zip(old, new, strict=True))
    if plan.ledger_lines:
        new.sort(key=lambda line: line.split("\t")[:4])  # as --write does
        plan.ledger = "\n".join([head, *new]) + "\n"


def _symbol_lines(region: str, wanted: set[str]) -> dict[str, list[tuple[Path, int, str]]]:
    """name -> (file, line number, kind) for the wanted names of one region."""
    hits: dict[str, list[tuple[Path, int, str]]] = {}
    for path in sorted((CONFIG / region).rglob("symbols.txt")):
        for line_no, line in enumerate(_read(path).splitlines(), start=1):
            token, *rest = line.split(None, 2) or ["#"]
            if token in wanted:
                hits.setdefault(token, []).append((path, line_no, "".join(rest[:1]).split("(")[0]))
    return hits


def _symbol_problems(
    names: dict[str, str], regions: tuple[str, ...], plan: Plan,
) -> list[tuple[str, str]]:
    """Add the symbols.txt lines to the plan; return what forbids the renames."""
    wanted = names.keys() | set(names.values())
    lines = {region: _symbol_lines(region, wanted) for region in REGIONS}
    problems: list[tuple[str, str]] = []
    for old, new in names.items():
        homes = set()
        for region in regions:
            old_hits, new_hits = lines[region].get(old, []), lines[region].get(new, [])
            if len(old_hits) > 1:
                locations = ", ".join(f"{_relative(p)}:{line}" for p, line, _ in old_hits)
                problems.append((old, f"symbol '{old}' is ambiguous in {region}: {locations}"))
            if old_hits and new_hits:
                locations = ", ".join(f"{_relative(p)}:{line}" for p, line, _ in new_hits)
                problems.append((old, f"target name '{new}' already in use in {region}: {locations}"))
            plan.symbols.extend((path, line_no, old) for path, line_no, _ in old_hits)
            homes |= {(path.relative_to(CONFIG / region), kind) for path, _, kind in old_hits}
        if not homes:
            problems.append((old, f"symbol '{old}' not found in selected region(s)"))
            continue
        for region in REGIONS:
            for path, line_no, kind in lines[region].get(new, []) if region not in regions else []:
                where = f"'{new}' already exists in {region}: {_relative(path)}:{line_no}"
                if (path.relative_to(CONFIG / region), kind) in homes:
                    plan.warnings.append(f"{where}. Right only if '{old}' is its twin")
                else:
                    problems.append((old, f"{where}, in another module or of another kind"))
    return problems


def _source_problems(
    names: dict[str, str], regions: tuple[str, ...], plan: Plan,
) -> list[tuple[str, str]]:
    """Add the source edits and file renames to the plan; return what forbids them."""
    shared = {*_files(ROOT / "libs"), *_files(ROOT / "include")}
    stems = {stem: old for old in names for stem in _file_stems(old)}
    olds = {new: old for old, new in names.items()}
    others = {
        region: _symbol_lines(region, names.keys() | olds.keys()).keys()
        for region in REGIONS if region not in regions
    }
    elsewhere = {name for own in others.values() for name in own}
    used: dict[str, set[Path]] = {}
    problems: list[tuple[str, str]] = []
    files = [*(p for r in regions for p in _region_files(r)), *sorted(shared)]
    # Some file systems do not tell upper and lower case apart.
    taken = {_relative(path).lower(): path for path in files}
    clashes: dict[str, Path] = {}
    if _seen is not None:
        with ThreadPoolExecutor(8) as pool:  # nearly all the time is waiting for the disk
            list(pool.map(_read, files))
    for path in files:
        text = _read(path)
        words = _words(text)
        touched = names.keys() & words
        # The new name of a function that another region already has may stand in a shared header.
        doubtful = {new for new in olds.keys() & words - clashes.keys()
                    if path not in shared or new not in elsewhere}
        if doubtful:
            for new in sorted(doubtful & _words(_strip_c_comments_and_literals(text))):
                clashes[new] = path
                problems.append((olds[new], f"'{new}' already stands in the code of {_relative(path)}"))
        # The name, then the tier and the extension: func_X.legacy_sp3.c
        stem = path.name.split(".", 1)[0]
        named = stems.get(stem)
        if touched:
            plan.sources.append(path)
        if not touched and not named:
            continue
        if path in shared:
            for region, own in others.items():
                clash = sorted(own & (touched | ({named} if named else set())))
                if clash and path in used.setdefault(region, _shared_files_used(region)):
                    text = (f"{_relative(path)} is also used by {region}, which has its own "
                            f"{', '.join(repr(name) for name in clash)}; settle that file by hand first")
                    problems += [(name, text) for name in clash]
        if named:
            destination = path.with_name(names[named] + path.name[len(stem):])
            key = _relative(destination).lower()
            other = taken.setdefault(key, path)
            if other != path:
                problems.append((named, f"cascade filename collision: {_relative(destination)} "
                                 f"and {_relative(other)}"))
            plan.renames.append((path, destination))
    return problems


def _cascade_plan(names: dict[str, str], version_filter: str | None) -> Plan:
    """Validate all renames together and return their edits."""
    regions = (version_filter,) if version_filter else REGIONS
    problems = [
        (old, f"'{old}' contains an address, so it can be a different object in each region. "
         "Give --version, and rename the twins (tools/find_region_siblings.py) one "
         "region at a time")
        for old in names if version_filter is None and ADDRESS_RE.search(old)
    ]
    problems += [(old, f"'{new}' is a word of the language") for old, new in names.items() if new in KEYWORDS]
    if problems:
        raise Refused(problems)
    plan = Plan()
    problems = _cpp_problems(names, regions) + _symbol_problems(names, regions, plan)
    if problems:
        raise Refused(problems)
    problems = _source_problems(names, regions, plan)
    if problems:
        raise Refused(problems)
    for region in regions:
        proven = CONFIG / region / "proven_objects.txt"
        if proven.is_file() and names.keys() & _words(_read(proven)):
            plan.proven.append(proven)

    units = {f"{_relative(source)}:" for source, _ in plan.renames}
    if units:
        # Every region: another one may build the same libs/ file.
        plan.delinks = [
            path for region in REGIONS for path in _delinks_files(region)
            if units & set(_read(path).splitlines())
        ]
    for region in regions:
        corpus = ROOT / "tools" / "corpus" / f"matched-pairs-{region}.jsonl"
        if corpus.is_file():
            text = _read(corpus)
            if _corpus_text(text, names, plan) != text:
                plan.corpora.append(corpus)
    _plan_baselines(names, regions, plan)
    _plan_ledger(names, regions, plan)
    return plan


def _new_texts(names: dict[str, str], plan: Plan) -> dict[Path, str]:
    """The new content of every file that the plan edits."""
    symbols: dict[Path, list[tuple[int, str]]] = {}
    for path, line_no, old in plan.symbols:
        symbols.setdefault(path, []).append((line_no, old))
    texts = {path: _with_first_tokens(path, hits, names) for path, hits in symbols.items()}
    texts.update(plan.baselines)
    if plan.ledger is not None:
        texts[ROOT / calls.LEDGER] = plan.ledger
    for path in [*plan.sources, *plan.proven]:
        texts[path] = _rename_words(_read(path), names)
    for path in plan.corpora:
        texts[path] = _corpus_text(_read(path), names, plan)
    units = {f"{_relative(src)}:": f"{_relative(dst)}:" for src, dst in plan.renames}
    for path in plan.delinks:
        texts[path] = "\n".join(units.get(line, line) for line in _read(path).split("\n"))
    return texts


def _apply(texts: dict[Path, str], renames: list[tuple[Path, Path]]) -> None:
    """Write everything, or put everything back and raise."""
    originals = {path: path.read_bytes() for path in texts}
    touched: list[Path] = []
    moved: list[tuple[Path, Path]] = []
    try:
        for path, text in texts.items():
            touched.append(path)
            _write(path, text)
        for source, destination in renames:
            moved.append((source, destination))
            source.rename(destination)
    except BaseException as exc:  # Ctrl-C too
        left: list[str] = []
        for source, destination in reversed(moved):
            try:
                destination.rename(source)
            except OSError:
                if source.exists():
                    continue  # this one had not moved yet
                left.append(f"{_relative(destination)} (was {_relative(source)})")
        for path in touched:
            try:
                if path.read_bytes() != originals[path]:
                    path.write_bytes(originals[path])
            except OSError:
                left.append(_relative(path))
        if left:
            raise ValueError(
                f"{exc}. The rename is half done; these files are still changed, "
                f"restore them with git: {', '.join(left)}"
            ) from exc
        if not isinstance(exc, OSError):
            raise
        raise ValueError(f"{exc}. Nothing was renamed; every file is as it was") from exc


def cascade_rename(
    old: str, new: str, version_filter: str | None = None, dry: bool = False,
) -> list[str]:
    """Apply a validated symbol + source cascade, or return its dry plan."""
    return cascade_rename_many({old: new}, version_filter, dry)


def cascade_rename_many(
    names: dict[str, str], version_filter: str | None = None, dry: bool = False,
) -> list[str]:
    """The same for many symbols: one plan, one write, all or nothing."""
    with _reading_once():
        plan = _cascade_plan(names, version_filter)
        texts = {} if dry else _new_texts(names, plan)
    warnings = [f"WARNING: {text}" for text in plan.warnings]
    if dry:
        return [
            *warnings,
            f"[dry] symbols={len(plan.symbols)} source_files={len(plan.sources)} "
            f"filenames={len(plan.renames)} delinks={len(plan.delinks)} "
            f"proven_objects={len(plan.proven)} corpora={len(plan.corpora)} "
            f"baseline_lines={plan.baseline_lines} ledger_lines={plan.ledger_lines}",
        ]

    _apply(texts, plan.renames)
    what = f"{len(names)} symbols"
    if len(names) == 1:
        [(old, new)] = names.items()
        what = f"'{old}' -> '{new}'"
    return [
        *warnings,
        f"Renamed {what} with cascade: "
        f"{len({path for path, _, _ in plan.symbols})} symbol table(s), {len(plan.sources)} source file(s), "
        f"{len(plan.renames)} filename(s), {len(plan.delinks)} delink file(s), "
        f"{len(plan.proven)} proven-object file(s), {len(plan.corpora)} corpus file(s), "
        f"{plan.baseline_lines} baseline line(s), {plan.ledger_lines} ledger line(s)",
    ]


HEADER_WORDS = {"old", "old_name", "old name", "name", "symbol", "address"}


def read_list(path: Path) -> tuple[dict[str, str], list[str]]:
    """The renames of a --list file, and its lines that are wrong in themselves."""
    names: dict[str, str] = {}
    refused: list[str] = []
    seen: dict[str, str] = {}
    first = True
    for line_no, line in enumerate(_read(path).split("\n"), start=1):
        if not line.strip() or line.startswith("#"):
            continue
        fields = [field.strip() for field in line.split("\t")]
        if len(fields) > 2:
            return {}, [f"line {line_no}: {len(fields)} columns. A list has two, old and new name: "
                        "keep only the accepted rows, and cut the other columns"]
        old, new = [*fields, ""][:2]
        header, first = first and old.lower() in HEADER_WORDS, False
        if header:
            continue
        if not IDENT_RE.fullmatch(old) or not IDENT_RE.fullmatch(new):
            refused.append(f"line {line_no}: not '<old_name><TAB><new_name>': {line[:80]!r}")
        elif old in names:
            refused.append(f"line {line_no}: '{old}' is renamed twice")
        elif new in seen:
            refused.append(f"line {line_no}: '{new}' is also the new name of '{seen[new]}'")
        else:
            names[old] = new
            seen[new] = old
    if not names and not refused:
        refused.append("no renames in the file")
    return names, refused


def _quoting_files(names: dict[str, str], plan: Plan) -> list[str]:
    """Tests, tools and docs that quote an old name; no rename changes them."""
    files = [*sorted((ROOT / "tests").rglob("*.*")), *sorted((ROOT / "tools").glob("*.*")),
             *sorted((ROOT / "docs").rglob("*.*"))]
    text = {".py", ".md", ".tsv", ".txt", ".json"}
    return [_relative(path) for path in files if path.suffix in text and path not in (*plan.baselines, ROOT / calls.LEDGER)
            and names.keys() & _words(_read(path))]


WRITTEN = ("config", "src", "libs", "include", "tools", calls.LEDGER.as_posix())


def _git(*args: str, text: str | None = None) -> str:
    done = subprocess.run(["git", *args], cwd=ROOT, input=text, capture_output=True, encoding="utf-8")
    if done.returncode:
        raise ValueError(f"git {args[0]}: {done.stderr.strip()}")
    return done.stdout


def _uncommitted() -> str:
    """The first uncommitted or untracked path among those that a cascade can write to."""
    return _git("status", "--porcelain", "--untracked-files=all", "--", *WRITTEN).split("\n")[0].strip()


def _journal() -> Path:
    """What a running list changes, for --undo; inside .git, so that it is never committed."""
    return ROOT / _git("rev-parse", "--git-path", "rename-list-undo.json").strip()


def undo() -> int:
    """Put back the files of a list that was stopped half-way, and no other file."""
    try:
        journal = _journal()
        if not journal.exists():
            print("ERROR: nothing to undo: no list was stopped half-way", file=sys.stderr)
            return 1
        stopped = json.loads(_read(journal))
        if _git("rev-parse", "HEAD").strip() != stopped["head"]:
            print(f"ERROR: there are commits since the list was stopped (at {stopped['head'][:9]}); "
                  "look at `git status` and restore by hand. Nothing was written", file=sys.stderr)
            return 1
        for name in stopped["new_files"]:
            (ROOT / name).unlink(missing_ok=True)
        _git("restore", f"--source={stopped['head']}", "--staged", "--worktree", "--pathspec-from-file=-",
             text="\n".join(stopped["files"]) + "\n")
        journal.unlink()
        print(f"Undone: {len(stopped['files'])} files are as in the last commit")
        return 0
    except (OSError, ValueError) as exc:
        print(f"ERROR: {exc}", file=sys.stderr)
        return 1


def _some(lines: list[str], most: int = 10) -> list[str]:
    return [*lines[:most], *([f"... and {len(lines) - most} more"] if len(lines) > most else [])]


def list_main(path: Path, version: str, dry: bool) -> int:
    """Rename every line of the file, or nothing; report every line that is refused."""
    try:
        head = "" if dry else _git("rev-parse", "HEAD").strip()
        with _reading_once():
            count, refused, plan, texts = _list_report(path, version)
        if refused or dry:
            print("Nothing was written" + (": one refused line refuses the list" if refused else ""))
            return 1 if refused else 0
        if changed := _uncommitted():
            print(f"ERROR: commit your changes first ({changed}); --undo needs that. "
                  "Nothing was written", file=sys.stderr)
            return 1
        if _git("rev-parse", "HEAD").strip() != head:
            print("ERROR: a commit arrived while the list was planned; run it again. Nothing was written",
                  file=sys.stderr)
            return 1
        journal = _journal()
        _write(journal, json.dumps({
            "head": head,
            "files": sorted({_relative(path) for path in [*texts, *(source for source, _ in plan.renames)]}),
            "new_files": [_relative(destination) for _, destination in plan.renames],
        }))
        try:
            _apply(texts, plan.renames)
        except BaseException:
            if not _uncommitted():  # every file is back
                journal.unlink()
            raise
        journal.unlink()
        print(f"Done: {count} symbols renamed")
        return 0
    except (OSError, ValueError) as exc:
        print(f"ERROR: {exc}", file=sys.stderr)
        return 1


def _list_report(path: Path, version: str) -> tuple[int, list[str], Plan, dict[Path, str]]:
    """Plan the list and print it. The refused lines are left out, so that every check speaks."""
    names, refused = read_list(path)
    total = len(names) + len(refused)
    plan = Plan()
    while names:
        try:
            plan = _cascade_plan(names, version)
            break
        except Refused as exc:
            reasons: dict[str, list[str]] = {}
            for old, text in exc.problems:
                reasons.setdefault(old, []).append(text)
            refused += [f"{old} -> {names[old]}: {'; '.join(texts)}" for old, texts in reasons.items()]
            names = {old: new for old, new in names.items() if old not in reasons}
    texts = _new_texts(names, plan) if names else {}
    print(f"{total} names: {len(names)} can be renamed, {len(refused)} refused")
    for line in refused:
        print(f"  REFUSED {line}")
    print(f"Files with new content: {len(texts)} ({len({path for path, _, _ in plan.symbols})} symbols.txt, "
          f"{len(plan.sources)} source, {len(plan.delinks)} delinks.txt, {len(plan.proven)} proven objects, "
          f"{len(plan.corpora)} corpus, {len(plan.baselines)} baselines with {plan.baseline_lines} lines, "
          f"{plan.ledger_lines} lines of {calls.LEDGER.as_posix()})")
    print(f"Files with a new name: {len(plan.renames)}")
    for line in plan.warnings:
        print(f"  WARNING: {line}")
    if quoting := _quoting_files(names, plan):
        print(f"Files that quote an old name and stay as they are: {len(quoting)}")
        for line in _some(quoting):
            print(f"  {line}")
    return len(names), refused, plan, texts


def cascade_main(names: dict[str, str], version_filter: str | None, dry: bool) -> int:
    try:
        for message in cascade_rename_many(names, version_filter, dry):
            print(message)
        return 0
    except (OSError, ValueError) as exc:
        print(f"ERROR: {exc}", file=sys.stderr)
        return 1


def main() -> int:
    ap = argparse.ArgumentParser(
        description="Rename one symbol in dsd config and optionally its source cascade"
    )
    ap.add_argument("old_name", nargs="?", help="Current symbol name, e.g. func_020abcde")
    ap.add_argument("new_name", nargs="?", help="Target symbol name, e.g. Duel_DrawCard")
    ap.add_argument(
        "--version",
        choices=REGIONS,
        help="Limit the rename to one region; required for placeholders with --cascade",
    )
    ap.add_argument(
        "--dry", "--dry-run",
        action="store_true",
        help="Show the planned edit without writing",
    )
    ap.add_argument(
        "--cascade",
        action="store_true",
        help="Also rename in the source, file names, delinks.txt, proven_objects.txt and baselines",
    )
    ap.add_argument(
        "--list", "--batch",
        dest="list",
        type=Path,
        metavar="FILE",
        help="Cascade every '<old_name><TAB><new_name>' line of FILE as one rename; needs --version",
    )
    ap.add_argument("--undo", action="store_true", help="Put back the files of a --list that was stopped half-way")
    args = ap.parse_args()

    if args.undo:
        return undo()
    if args.list:
        if args.old_name or not args.version:
            ap.error("--list takes its names from the file, and needs --version")
        return list_main(args.list, args.version, args.dry)
    if not args.new_name:
        ap.error("give <old_name> and <new_name>, or --list FILE")

    if not IDENT_RE.match(args.new_name):
        print(
            f"ERROR: new name '{args.new_name}' is not a valid C identifier.",
            file=sys.stderr,
        )
        print(
            "  Must match [A-Za-z_][A-Za-z0-9_]*  (no dots, dashes, or "
            "leading digit).",
            file=sys.stderr,
        )
        return 1

    if args.cascade:
        return cascade_main({args.old_name: args.new_name}, args.version, args.dry)

    old_hits = find_symbol(args.old_name, args.version)
    if len(old_hits) == 0:
        scope = f"config/{args.version}/" if args.version else "config/"
        print(
            f"ERROR: symbol '{args.old_name}' not found under {scope}",
            file=sys.stderr,
        )
        return 2
    if len(old_hits) > 1:
        print(
            f"ERROR: symbol '{args.old_name}' found in multiple files:",
            file=sys.stderr,
        )
        for path, line in old_hits:
            print(f"  {path.relative_to(ROOT)}:{line}", file=sys.stderr)
        print(
            "  Narrow with --version, or edit the intended file by hand.",
            file=sys.stderr,
        )
        return 2

    new_hits = find_symbol(args.new_name, args.version)
    if new_hits:
        print(
            f"ERROR: target name '{args.new_name}' already in use:",
            file=sys.stderr,
        )
        for path, line in new_hits:
            print(f"  {path.relative_to(ROOT)}:{line}", file=sys.stderr)
        print(
            "  Symbol names must be globally unique. Pick another.",
            file=sys.stderr,
        )
        return 1

    path, line_no = old_hits[0]
    rel = path.relative_to(ROOT)

    if args.dry:
        print(
            f"[dry] would rename '{args.old_name}' -> '{args.new_name}' "
            f"in {rel}:{line_no}"
        )
        return 0

    rewrite_first_token(path, line_no, args.old_name, args.new_name)
    print(f"Renamed '{args.old_name}' -> '{args.new_name}' in {rel}:{line_no}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
