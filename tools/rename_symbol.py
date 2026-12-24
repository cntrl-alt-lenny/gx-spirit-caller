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
    python tools/rename_symbol.py --batch names.tsv --version eur [--dry]

Safety checks:
  - Without --cascade, <old_name> must exist in exactly ONE symbols.txt
    under config/. If it's not found or ambiguous, the tool refuses to
    edit anything.
  - --cascade plans the rename independently for each selected region,
    then updates matching source content, filenames, delinks.txt,
    proven_objects.txt, the two baselines and the matched-pairs corpus.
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

--batch renames many symbols of one region at once: one plan, the same checks, one write.
Each line of the file is `<old_name><TAB><new_name>`; a line starting with `#` is skipped. All
names change at the same moment, every problem is listed, and one problem refuses the batch.

Without --cascade or --batch only symbols.txt changes; update the source yourself.
relocs.txt never needs a change: it holds addresses, not names.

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
import sys
from dataclasses import dataclass, field
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import baseline_file  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
CONFIG = ROOT / "config"

# mwldarm/mwccarm accept the full C identifier set; `.` also appears
# inside some dsd-synthetic names (e.g. `.L_02021008`), so we permit
# that as a leading character too — but the linker treats it as a local
# label, so renaming *into* `.L_*` makes no sense. Keep new_name strict.
IDENT_RE = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")


# The last part of a placeholder or partial name: an address, which is only
# true for one region.
ADDRESS_RE = re.compile(r"_[0-9a-f]{8}$")


def _read(path: Path) -> str:
    # Not the platform's default encoding: on Windows that is cp1252.
    return path.read_text(encoding="utf-8", errors="surrogateescape")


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
CPP_SUFFIXES = {".cpp", ".hpp"}
SOURCE_SUFFIXES = {".c", ".s", ".h", ".inc"} | CPP_SUFFIXES
_INCLUDE_RE = re.compile(r'^\s*#\s*include\s*["<]([^">]+)[">]', re.MULTILINE)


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
    warnings: list[str] = field(default_factory=list)


def _files(root: Path) -> list[Path]:
    if not root.is_dir():
        return []
    return sorted(p for p in root.rglob("*") if p.suffix in SOURCE_SUFFIXES and p.is_file())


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


def _cpp_problems(names: dict[str, str], regions: tuple[str, ...]) -> list[str]:
    """C++ symbols are made from the source, so a word swap cannot rename them."""
    problems = [
        f"'{name}' is made by the C++ compiler from the class, function or file "
        "name. Change that name in the .cpp file, then rename the symbols.txt "
        "line without --cascade"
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
                    f"'{old}' is also part of the C++ symbol '{name}' in {region}, "
                    "which the compiler makes; rename both by hand"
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


def _symbol_problems(names: dict[str, str], region: str, plan: Plan) -> list[str]:
    """Add this region's symbols.txt lines to the plan; return what forbids the renames."""
    hits: dict[str, list[tuple[Path, int]]] = {}
    wanted = names.keys() | set(names.values())
    for path in sorted((CONFIG / region).rglob("symbols.txt")):
        for line_no, line in enumerate(_read(path).splitlines(), start=1):
            token = line.split(None, 1)[0] if line.strip() else "#"
            if token in wanted:
                hits.setdefault(token, []).append((path, line_no))
    problems: list[str] = []
    for old, new in names.items():
        old_hits, new_hits = hits.get(old, []), hits.get(new, [])
        if len(old_hits) > 1:
            locations = ", ".join(f"{_relative(p)}:{line}" for p, line in old_hits)
            problems.append(f"symbol '{old}' is ambiguous in {region}: {locations}")
        if old_hits and new_hits:
            locations = ", ".join(f"{_relative(p)}:{line}" for p, line in new_hits)
            problems.append(f"target name '{new}' already in use in {region}: {locations}")
        plan.symbols.extend((path, line_no, old) for path, line_no in old_hits)
    return problems


def _source_problems(names: dict[str, str], regions: tuple[str, ...], plan: Plan) -> list[str]:
    """Add the source edits and file renames to the plan; return what forbids them."""
    shared = {*_files(ROOT / "libs"), *_files(ROOT / "include")}
    stems = {stem: old for old in names for stem in _file_stems(old)}
    others = {
        region: {line.split(None, 1)[0] for path in (CONFIG / region).rglob("symbols.txt")
                 for line in _read(path).splitlines() if line.strip()} & names.keys()
        for region in REGIONS if region not in regions
    }
    used: dict[str, set[Path]] = {}
    problems: list[str] = []
    taken: dict[str, Path] = {}
    for path in [*(p for r in regions for p in _region_files(r)), *sorted(shared)]:
        touched = names.keys() & _words(_read(path))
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
                    problems.append(
                        f"{_relative(path)} is also used by {region}, which has its own "
                        f"{', '.join(repr(name) for name in clash)}; settle that file by hand first"
                    )
        if named:
            destination = path.with_name(names[named] + path.name[len(stem):])
            # Some file systems do not tell upper and lower case apart.
            key = _relative(destination).lower()
            if destination.exists() or key in taken:
                problems.append(f"cascade filename collision: {_relative(destination)}")
            taken[key] = path
            plan.renames.append((path, destination))
    return problems


def _cascade_plan(names: dict[str, str], version_filter: str | None) -> Plan:
    """Validate all renames together and return their edits."""
    regions = (version_filter,) if version_filter else REGIONS
    problems = [
        f"'{old}' contains an address, so it can be a different object in each region. "
        "Give --version, and rename the twins (tools/find_region_siblings.py) one "
        "region at a time"
        for old in names if version_filter is None and ADDRESS_RE.search(old)
    ]
    if problems:
        raise ValueError("\n".join(problems))
    problems = _cpp_problems(names, regions)
    plan = Plan()
    for region in regions:
        problems += _symbol_problems(names, region, plan)
        proven = CONFIG / region / "proven_objects.txt"
        if proven.is_file() and names.keys() & _words(_read(proven)):
            plan.proven.append(proven)
    found = {old for _, _, old in plan.symbols}
    problems += [
        f"symbol '{old}' not found in selected region(s)" for old in names if old not in found
    ]
    if problems:
        raise ValueError("\n".join(problems))
    problems = _source_problems(names, regions, plan)
    if problems:
        raise ValueError("\n".join(problems))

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
    return plan


def _new_texts(names: dict[str, str], plan: Plan) -> dict[Path, str]:
    """The new content of every file that the plan edits."""
    symbols: dict[Path, list[tuple[int, str]]] = {}
    for path, line_no, old in plan.symbols:
        symbols.setdefault(path, []).append((line_no, old))
    texts = {path: _with_first_tokens(path, hits, names) for path, hits in symbols.items()}
    texts.update(plan.baselines)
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
            source.rename(destination)
            moved.append((source, destination))
    except OSError as exc:
        left: list[str] = []
        for source, destination in reversed(moved):
            try:
                destination.rename(source)
            except OSError:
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
    plan = _cascade_plan(names, version_filter)
    warnings = [f"WARNING: {text}" for text in plan.warnings]
    if dry:
        return [
            *warnings,
            f"[dry] symbols={len(plan.symbols)} source_files={len(plan.sources)} "
            f"filenames={len(plan.renames)} delinks={len(plan.delinks)} "
            f"proven_objects={len(plan.proven)} corpora={len(plan.corpora)} "
            f"baseline_lines={plan.baseline_lines}",
        ]

    _apply(_new_texts(names, plan), plan.renames)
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
        f"{plan.baseline_lines} baseline line(s)",
    ]


def read_batch(path: Path) -> dict[str, str]:
    """The renames of a --batch file, checked against each other."""
    names: dict[str, str] = {}
    problems: list[str] = []
    seen: dict[str, str] = {}
    for line_no, line in enumerate(_read(path).splitlines(), start=1):
        if not line.strip() or line.startswith("#"):
            continue
        fields = line.split("\t")
        if len(fields) != 2 or not IDENT_RE.match(fields[0]) or not IDENT_RE.match(fields[1]):
            problems.append(f"line {line_no}: not '<old_name><TAB><new_name>': {line!r}")
            continue
        old, new = fields
        if old in names:
            problems.append(f"line {line_no}: '{old}' is renamed twice")
        if new in seen:
            problems.append(f"line {line_no}: '{new}' is also the new name of '{seen[new]}'")
        names[old] = new
        seen[new] = old
    if not names and not problems:
        problems.append("no renames in the file")
    if problems:
        raise ValueError("\n".join(problems))
    return names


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
        "--dry",
        action="store_true",
        help="Show the planned edit without writing",
    )
    ap.add_argument(
        "--cascade",
        action="store_true",
        help="Also rename in the source, file names, delinks.txt, proven_objects.txt and baselines",
    )
    ap.add_argument(
        "--batch",
        type=Path,
        metavar="FILE",
        help="Cascade every '<old_name><TAB><new_name>' line of FILE as one rename; needs --version",
    )
    args = ap.parse_args()

    if args.batch:
        if args.old_name or not args.version:
            ap.error("--batch takes its names from the file, and needs --version")
        try:
            names = read_batch(args.batch)
        except (OSError, ValueError) as exc:
            print(f"ERROR: {exc}", file=sys.stderr)
            return 1
        return cascade_main(names, args.version, args.dry)
    if not args.new_name:
        ap.error("give <old_name> and <new_name>, or --batch FILE")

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
