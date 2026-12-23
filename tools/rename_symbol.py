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

Safety checks:
  - Without --cascade, <old_name> must exist in exactly ONE symbols.txt
    under config/. If it's not found or ambiguous, the tool refuses to
    edit anything.
  - --cascade plans the rename independently for each selected region,
    then updates matching source content, filenames, delinks.txt,
    proven_objects.txt and the matched-pairs corpus. Nothing is written unless the whole plan is
    valid, and if a write then fails, every file is put back. With no
    --version it covers EUR, USA, and JPN.
  - A name that ends in an address (`func_...`, `data_...`, or a partial
    name such as `Text_02005088`) means a different object in each
    region, so --cascade refuses it without --version. Find the twins
    with find_region_siblings.py and rename each region on its own.
  - --cascade refuses names the C++ compiler makes (`_Z...`,
    `__sinit_<file>.cpp`), and a rename that would change one of them.
  - --cascade refuses to edit a libs/ or include/ file that another
    region also uses while that region has its own symbol `<old_name>`.
  - It warns when the rename changes a line of the reference baseline or
    the cross-region alias list, which both store names.
  - <new_name> must not already be used by any other symbol anywhere
    in config/ (collisions would break the linker / objdiff).
  - <new_name> must be a valid C identifier
    (`[A-Za-z_][A-Za-z0-9_]*`).

Without --cascade only symbols.txt changes; update the source yourself.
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
    _write(path, _with_first_token(path, line_no, old, new))


def _with_first_token(path: Path, line_no: int, old: str, new: str) -> str:
    """The text of `path` with `new` as the first token of line `line_no`.
    Asserts the first token is `old`; everything after the first token is
    preserved verbatim."""
    content = _read(path)
    lines = content.splitlines(keepends=True)
    target = lines[line_no - 1]
    lead_len = len(target) - len(target.lstrip())
    leading = target[:lead_len]
    after_old = target[lead_len + len(old):]
    assert target[lead_len:lead_len + len(old)] == old, (
        f"token mismatch at {path}:{line_no} "
        f"(expected {old!r} as first token)"
    )
    lines[line_no - 1] = leading + new + after_old
    return "".join(lines)


REGIONS = ("eur", "usa", "jpn")
CPP_SUFFIXES = {".cpp", ".hpp"}
SOURCE_SUFFIXES = {".c", ".s", ".h", ".inc"} | CPP_SUFFIXES
_INCLUDE_RE = re.compile(r'^\s*#\s*include\s*["<]([^">]+)[">]', re.MULTILINE)


@dataclass
class Plan:
    """Every edit of one cascade. Building it writes nothing."""

    symbols: list[tuple[Path, int]] = field(default_factory=list)
    renames: list[tuple[Path, Path]] = field(default_factory=list)
    sources: list[Path] = field(default_factory=list)
    delinks: list[Path] = field(default_factory=list)
    proven: list[Path] = field(default_factory=list)
    corpora: list[Path] = field(default_factory=list)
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


def _uses_shared_file(region: str, shared: Path) -> bool:
    """Does `region` compile this libs/ file, or include this header?"""
    unit = _relative(shared)
    if any(f"{unit}:" in _read(path).splitlines() for path in _delinks_files(region)):
        return True
    pending = [*_region_files(region), *_files(ROOT / "libs"), *_files(ROOT / "include")]
    known = {os.path.normpath(path) for path in pending}

    def target(path: Path, name: str) -> str:
        """The file beside `path` that the text names, else only the file name."""
        beside = os.path.normpath(path.parent / name)
        return beside if beside in known else Path(name).name

    # Follow headers that include the header. A region has its own copy of some
    # headers, so the file name alone decides only when the path leads nowhere.
    includes = {
        path: {target(path, name) for name in _INCLUDE_RE.findall(_read(path))}
        for path in pending
    }
    names = {os.path.normpath(shared), shared.name}
    while True:
        users = [path for path, found in includes.items() if found & names]
        if any(path.is_relative_to(ROOT / "src") for path in users):
            return True
        units = {f"{_relative(path)}:" for path in users}
        if any(units & set(_read(path).splitlines()) for path in _delinks_files(region)):
            return True
        headers = [path for path in users if path.suffix in (".h", ".hpp", ".inc")]
        grown = names | {os.path.normpath(path) for path in headers}
        grown |= {path.name for path in headers}
        if grown == names:
            return False
        names = grown


def _file_stems(name: str) -> tuple[str, ...]:
    """File names that stand for a symbol: func_ov020_X.c, and also ov020_X.c, main_X.c."""
    match = re.fullmatch(r"func_(ov\d{3}_)?([0-9a-f]{8})", name)
    return (name, f"{match[1] or 'main_'}{match[2]}") if match else (name,)


def _word(name: str) -> re.Pattern[str]:
    return re.compile(rf"(?<![A-Za-z0-9_]){re.escape(name)}(?![A-Za-z0-9_])")


def _refuse_cpp_names(old: str, new: str, regions: tuple[str, ...]) -> None:
    """C++ symbols are made from the source, so a word swap cannot rename them."""
    for name in (old, new):
        if name.startswith("_Z") or ".cpp" in name:
            raise ValueError(
                f"'{name}' is made by the C++ compiler from the class, function or file "
                "name. Change that name in the .cpp file, then rename the symbols.txt "
                "line without --cascade"
            )
    for region in regions:
        for symbols in sorted((CONFIG / region).rglob("symbols.txt")):
            for line in _read(symbols).splitlines():
                name = line.split(None, 1)[0] if line.strip() else ""
                if (name.startswith("_Z") and old in name) or (
                    name.startswith(f"__sinit_{old}.")
                ):
                    raise ValueError(
                        f"'{old}' is also part of the C++ symbol '{name}' in {region}, "
                        "which the compiler makes; rename both by hand"
                    )


def _baseline_warnings(old: str, regions: tuple[str, ...], renamed: list[Path]) -> list[str]:
    """Names in these files are compared as text, so a rename changes the lines."""
    warnings: list[str] = []
    units = {_relative(path) for path in renamed}
    baseline = ROOT / "tools" / "reference_baseline.txt"
    if baseline.is_file():
        for line in _read(baseline).splitlines():
            fields = line.split("\t")
            if line.startswith("#") or len(fields) < 4 or fields[0] not in regions:
                continue
            if fields[1] in units or _word(old).search(fields[3]):
                warnings.append(
                    "this rename changes a reference-baseline line, which counts as "
                    f"baseline growth: {' '.join(fields)}"
                )
    aliases = ROOT / "tools" / "cross_region_aliases.json"
    if aliases.is_file() and any(row.get("name") == old for row in json.loads(_read(aliases))):
        warnings.append(
            f"'{old}' is in tools/cross_region_aliases.json; regenerate it with "
            "tools/cross_region_aliases.py --write"
        )
    return warnings


def _corpus_changes(old: str, new: str, plan: Plan) -> dict[str, str]:
    """The JSON fields of tools/corpus/ that a rename changes, as text."""
    changes = {f'"name":"{old}"': f'"name":"{new}"'}
    for source, destination in plan.renames:
        changes[f'"c_path":"{_relative(source)}"'] = f'"c_path":"{_relative(destination)}"'
    return changes


def _cascade_plan(old: str, new: str, version_filter: str | None) -> Plan:
    """Validate the whole rename and return its edits."""
    if version_filter is None and ADDRESS_RE.search(old):
        raise ValueError(
            f"'{old}' contains an address, so it can be a different object in each region. "
            "Give --version, and rename the twins (tools/find_region_siblings.py) one "
            "region at a time"
        )
    regions = (version_filter,) if version_filter else REGIONS
    _refuse_cpp_names(old, new, regions)
    plan = Plan()

    for region in regions:
        old_hits = find_symbol(old, region)
        new_hits = find_symbol(new, region)
        if len(old_hits) > 1:
            locations = ", ".join(f"{_relative(p)}:{line}" for p, line in old_hits)
            raise ValueError(f"symbol '{old}' is ambiguous in {region}: {locations}")
        if old_hits and new_hits:
            locations = ", ".join(f"{_relative(p)}:{line}" for p, line in new_hits)
            raise ValueError(f"target name '{new}' already in use in {region}: {locations}")
        plan.symbols.extend(old_hits)
        proven = CONFIG / region / "proven_objects.txt"
        if proven.is_file() and _word(old).search(_read(proven)):
            plan.proven.append(proven)
    if not plan.symbols:
        raise ValueError(f"symbol '{old}' not found in selected region(s)")

    shared = [*_files(ROOT / "libs"), *_files(ROOT / "include")]
    stems = _file_stems(old)
    others = [r for r in REGIONS if r not in regions and find_symbol(old, r)]
    for path in [*(p for r in regions for p in _region_files(r)), *shared]:
        in_text = bool(_word(old).search(_read(path)))
        # The name, then the tier and the extension: func_X.legacy_sp3.c
        stem = next((s for s in stems if path.name.startswith(s + ".")), None)
        if not in_text and not stem:
            continue
        if path in shared:
            for other in others:
                if _uses_shared_file(other, path):
                    raise ValueError(
                        f"{_relative(path)} is also used by {other}, which has its own "
                        f"'{old}'; settle that file by hand first"
                    )
        if in_text:
            plan.sources.append(path)
        if stem:
            destination = path.with_name(new + path.name[len(stem):])
            if destination.exists():
                raise ValueError(f"cascade filename collision: {_relative(destination)}")
            plan.renames.append((path, destination))

    units = {f"{_relative(source)}:" for source, _ in plan.renames}
    if units:
        # Every region: another one may build the same libs/ file.
        plan.delinks = [
            path for region in REGIONS for path in _delinks_files(region)
            if units & set(_read(path).splitlines())
        ]
    changes = _corpus_changes(old, new, plan)
    for region in regions:
        corpus = ROOT / "tools" / "corpus" / f"matched-pairs-{region}.jsonl"
        if corpus.is_file() and any(text in _read(corpus) for text in changes):
            plan.corpora.append(corpus)
    plan.warnings = _baseline_warnings(old, regions, [source for source, _ in plan.renames])
    return plan


def _new_texts(old: str, new: str, plan: Plan) -> dict[Path, str]:
    """The new content of every file that the plan edits."""
    texts = {path: _with_first_token(path, line, old, new) for path, line in plan.symbols}
    for path in [*plan.sources, *plan.proven]:
        texts[path] = _word(old).sub(new, _read(path))
    changes = _corpus_changes(old, new, plan)
    for path in plan.corpora:
        text = _read(path)
        for before, after in changes.items():
            text = text.replace(before, after)
        texts[path] = text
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
    plan = _cascade_plan(old, new, version_filter)
    warnings = [f"WARNING: {text}" for text in plan.warnings]
    if dry:
        return [
            *warnings,
            f"[dry] symbols={len(plan.symbols)} source_files={len(plan.sources)} "
            f"filenames={len(plan.renames)} delinks={len(plan.delinks)} "
            f"proven_objects={len(plan.proven)} corpora={len(plan.corpora)}",
        ]

    _apply(_new_texts(old, new, plan), plan.renames)
    return [
        *warnings,
        f"Renamed '{old}' -> '{new}' with cascade: "
        f"{len(plan.symbols)} symbol table(s), {len(plan.sources)} source file(s), "
        f"{len(plan.renames)} filename(s), {len(plan.delinks)} delink file(s), "
        f"{len(plan.proven)} proven-object file(s), {len(plan.corpora)} corpus file(s)",
    ]


def cascade_main(
    old: str, new: str, version_filter: str | None, dry: bool,
) -> int:
    try:
        for message in cascade_rename(old, new, version_filter, dry):
            print(message)
        return 0
    except (OSError, ValueError) as exc:
        print(f"ERROR: {exc}", file=sys.stderr)
        return 1


def main() -> int:
    ap = argparse.ArgumentParser(
        description="Rename one symbol in dsd config and optionally its source cascade"
    )
    ap.add_argument("old_name", help="Current symbol name, e.g. func_020abcde")
    ap.add_argument("new_name", help="Target symbol name, e.g. Duel_DrawCard")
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
        help="Also rename in the source, file names, delinks.txt and proven_objects.txt",
    )
    args = ap.parse_args()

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
        return cascade_main(args.old_name, args.new_name, args.version, args.dry)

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
