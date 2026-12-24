#!/usr/bin/env python3
"""
check_open_relocs.py — a name taken from an open relocation is a guess.

Several overlays share the same addresses. Where dsd could not tell which one
the original means, `relocs.txt` keeps the line open: `module:overlays(0,5,9)`.
dsd's delinked object then names the symbol of the FIRST overlay in the list,
and `tools/check_references.py` compares with that name, so a source that
copied a wrong first overlay passes both that check and the SHA-1.

This check finds the open lines inside each source unit of `delinks.txt` and
reports those whose source names a symbol of a listed overlay:

  * the symbol at the line's address, or, if there is none,
  * any other symbol of those overlays that no settled `overlay(N)` line of the
    unit explains (the source may say `base + offset`).

Counted are the names in the source, in a file it includes, and behind each
macro, function or variable of a header that it uses. Not counted: comments, and
a name only declared with `extern` (a prototype without `extern` does count).
Not seen: a name built by token pasting. Units without a source file have no names.
Whether a settled `overlay(N)` line is right is not judged here:
`tools/check_relocs_kept.py` prints each newly settled one for the reviewer.

To repair one, prove the overlay (its number in the code or table, or which
overlays are loaded together), write `module:overlay(N)` in relocs.txt and name
that overlay's symbol in the source.

A finding is a warning while it stands in `tools/open_relocs_baseline.txt`, one
line each (format 2, `tools/baseline_file.py`):
`region<TAB>unit<TAB>from<TAB>to<TAB>overlay named`, so that a rename, or a
neighbour that gets settled, changes nothing. A finding that is not listed, or a
listed one that is gone, fails. The baseline may only shrink: `--prune-baseline`
deletes stale lines and adds nothing, `tools/check_baseline_growth.py` fails CI
on an added one, and `--write-baseline` is for the first fill only.
Plain Python 3.9+: no ROM, no build.

Usage:
    python tools/check_open_relocs.py [--version eur ...] [--prune-baseline]

Exit codes: 0 only listed findings (printed as warnings), 1 a new or stale one,
2 a missing or unreadable input.
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import baseline_file  # noqa: E402
from progress import _strip_c_comments_and_literals, parse_delinks_file  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
BASELINE = Path("tools") / "open_relocs_baseline.txt"
REGIONS = ("eur", "usa", "jpn")
HEADER = [
    "# Open-relocation baseline: sources that name a symbol through a relocs.txt line that is",
    "# still open (module:overlays(...)). region<TAB>unit<TAB>from<TAB>to<TAB>overlay named. It",
    "# may only shrink: `--prune-baseline` removes stale lines, check_baseline_growth.py fails on new ones.",
]
_RELOC_RE = re.compile(r"from:0x([0-9a-f]+)\s.*?\bto:0x([0-9a-f]+)\s.*?\bmodule:overlays?\(([\d,\s]+)\)", re.I)
_SYMBOL_RE = re.compile(r"^(\S+)\s.*?\baddr:0x([0-9a-f]+)", re.I)
_DEFINE_RE = re.compile(r"^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)(.*)$", re.M)
_INCLUDE_RE = re.compile(r"""^[ \t]*[#.]?[ \t]*include[ \t]*["<]([^">]+)[">]""", re.M)
_NAME_RE = re.compile(r"[A-Za-z_]\w*")
_END_RE = re.compile(r"[;{]")
_FUNCTION_RE = re.compile(r"\b(?!__)([A-Za-z_]\w*)\s*\(")
_VARIABLE_RE = re.compile(r"([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*(?:\)\s*\([^()]*\)\s*)?=")
HEADER_SUFFIXES = (".h", ".hpp")
C_SUFFIXES = (*HEADER_SUFFIXES, ".c", ".cpp")

OFFSET = "another address"  # no symbol at the target, but one of a listed overlay stands unexplained

Finding = tuple[str, str, str, str, str]


class InputError(ValueError):
    pass


def _read(path: Path) -> str:
    try:
        return path.read_text(encoding="utf-8")
    except (OSError, UnicodeDecodeError) as e:
        raise InputError(f"{path}: {e}") from e


def _module_dirs(arm9: Path) -> list[Path]:
    return [d for d in (arm9, arm9 / "itcm", arm9 / "dtcm", *sorted(arm9.glob("overlays/ov*")))
            if (d / "relocs.txt").is_file()]


def _strip(path: Path, text: str) -> str:
    """The text without comments and, in C, without strings."""
    if path.suffix in C_SUFFIXES:
        return _strip_c_comments_and_literals(text)
    text = re.sub(r"/\*.*?\*/", " ", text, flags=re.S)  # quotes are no literals here
    return re.sub(r"(?:;|//).*" if path.suffix == ".s" else r"//.*", " ", text)


def _bodies(text: str, out: dict[str, set[str]]) -> None:
    """function -> the names in its body, variable -> the names in its initialiser."""
    start = 0
    while m := _END_RE.search(text, start):
        head, end = text[start:m.start()], m.end()
        if m[0] == "{":
            depth = 1
            while depth and end < len(text):
                depth += {"{": 1, "}": -1}.get(text[end], 0)
                end += 1
        inside = text[m.end():end]
        if "=" in head:
            owner, inside = _VARIABLE_RE.search(head), head.partition("=")[2] + " " + inside
        else:
            owner = _FUNCTION_RE.search(head) if m[0] == "{" else None
        if owner:
            out.setdefault(owner[1], set()).update(_NAME_RE.findall(inside))
        elif m[0] == "{":  # a struct, a namespace, extern "C"
            _bodies(inside, out)
        start = end


def header_names(root: Path) -> dict[str, set[str]]:
    """What a source brings in by using a name of a header: macro, function or variable -> the names behind it."""
    out: dict[str, set[str]] = {}
    for top in ("include", "src", "libs"):
        for path in (root / top).rglob("*"):
            if path.suffix in HEADER_SUFFIXES and path.is_file():
                text = re.sub(r"\\\r?\n", " ", _strip(path, _read(path)))
                for m in _DEFINE_RE.finditer(text):
                    out.setdefault(m[1], set()).update(_NAME_RE.findall(m[2]))
                _bodies(re.sub(r"(?m)^[ \t]*#.*$", "", text), out)
    return out


def _included(root: Path, path: Path, seen: set[Path]) -> str:
    """The text of a source and of the files it includes. A header only leads on: see header_names()."""
    seen.add(path)
    raw = _read(path)
    text = "" if path.suffix in HEADER_SUFFIXES else _strip(path, raw)
    for m in _INCLUDE_RE.finditer(raw):
        found = next((p for p in (path.parent / m[1], root / "include" / m[1], root / m[1]) if p.is_file()), None)
        if found is None and not m[1].endswith(HEADER_SUFFIXES):
            raise InputError(f"{path}: cannot find the included file {m[1]}")
        if found and found.resolve() not in seen:
            text += "\n" + _included(root, found.resolve(), seen)
    return text


def source_names(root: Path, path: Path, headers: dict[str, set[str]]) -> set[str]:
    """Every name the source uses; one that it only declares `extern` is not used."""
    text = _included(root, path.resolve(), set())
    text = re.sub(r"\bextern\b[^;{}=]*;|(?m:^[ \t]*\.extern\b.*$)", " ", text)
    names: set[str] = set()
    todo = set(_NAME_RE.findall(text))
    while todo:
        names |= todo
        todo = {n for t in todo for n in headers.get(t, set())} - names
    return names


def scan(root: Path, region: str, headers: dict[str, set[str]] | None = None) -> tuple[int, dict[Finding, str]]:
    """(open lines, finding -> the names in the source) of one region."""
    arm9 = root / "config" / region / "arm9"
    modules = _module_dirs(arm9)
    if not modules:
        raise InputError(f"{arm9}: no relocs.txt")
    symbols: dict[int, dict[str, int]] = {}  # overlay -> name -> address
    for d in arm9.glob("overlays/ov*"):
        symbols[int(d.name[2:])] = {m[1]: int(m[2], 16) for line in _read(d / "symbols.txt").splitlines()
                                    if (m := _SYMBOL_RE.match(line))}
    count = 0
    findings: dict[Finding, str] = {}
    for d in modules:
        lines = []
        for line in _read(d / "relocs.txt").splitlines():
            if m := _RELOC_RE.search(line):
                lines.append((int(m[1], 16), int(m[2], 16), [int(n) for n in m[3].split(",")]))
            elif "module:overlays" in line:
                raise InputError(f"{d / 'relocs.txt'}: unknown form: {line[:120]!r}")
        is_open = [x for x in lines if len(x[2]) > 1]
        count += len(is_open)
        if not is_open:
            continue
        for unit in parse_delinks_file(d / "delinks.txt")[1]:
            def inside(address: int, sections=unit["sections"]) -> bool:
                return any(a <= address < b for _n, a, b in sections)

            mine = [x for x in is_open if inside(x[0])]
            if not mine or not unit["source"].endswith((".c", ".cpp", ".s")):
                continue
            path = root / unit["source"]
            if not path.is_file():
                raise InputError(f"{d / 'delinks.txt'}: {unit['source']} does not exist")
            if headers is None:
                headers = header_names(root)
            used = source_names(root, path, headers)
            settled = {(x[2][0], x[1]) for x in lines if len(x[2]) == 1 and inside(x[0])}
            for start, target, overlays in mine:
                listed = {(o, n) for o in overlays for n in used & symbols.get(o, {}).keys()}
                exact = {(o, n) for o, n in listed if symbols[o][n] == target}
                if exact:
                    where = "overlay " + ",".join(str(o) for o in sorted({o for o, _n in exact}))
                else:
                    exact = {(o, n) for o, n in listed if (o, symbols[o][n]) not in settled}
                    where = OFFSET
                if exact:
                    key = (region, unit["source"], f"0x{start:08x}", f"0x{target:08x}", where)
                    findings[key] = ",".join(sorted(n for _o, n in exact))
    return count, findings


def main(argv: list[str] | None = None, root: Path = ROOT) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[1])
    ap.add_argument("--version", action="append", choices=REGIONS, help="repeatable; default: all three")
    ap.add_argument("--prune-baseline", action="store_true", help="delete stale baseline lines, add nothing")
    ap.add_argument("--write-baseline", action="store_true", help="first fill only")
    args = ap.parse_args(argv)
    regions = tuple(dict.fromkeys(args.version or REGIONS))
    try:
        listed = baseline_file.load(root / BASELINE)
        headers = header_names(root)
        names: dict[Finding, str] = {}
        for region in regions:
            count, findings = scan(root, region, headers)
            names.update(findings)
            print(f"{region}: {count} open relocation(s), {len(findings)} named by a source")
    except (InputError, baseline_file.BaselineError) as e:
        print(f"open relocations: {e}", file=sys.stderr)
        return 2
    found = set(names)
    others = {e for e in listed if e[0] not in regions}
    here = listed - others
    if args.write_baseline:
        baseline_file.write(root / BASELINE, HEADER, others | found)
        print(f"wrote {BASELINE.as_posix()}: {len(others | found)} line(s)")
        return 0
    stale = here - found
    if args.prune_baseline and stale:
        baseline_file.write(root / BASELINE, HEADER, listed - stale)
        print(f"pruned {len(stale)} stale line(s)")
        stale = set()
    for kind, entries in (("warning", found & here), ("NEW", found - here), ("STALE", stale)):
        for entry in sorted(entries):
            region, unit, start, target, where = entry
            print(f"{kind}: [{region}] {unit}: {start} -> {target} is open, and the source names a symbol of "
                  f"{where}: {names.get(entry, 'no more')}")
    if found - here:
        print("Prove which overlay the original means, then name it in relocs.txt and in the source.")
    if stale:
        print("Stale lines are repaired findings: run with --prune-baseline.")
    print(f"open relocations: {len(found & here)} listed, {len(found - here)} new, {len(stale)} stale")
    return 1 if found - here or stale else 0


if __name__ == "__main__":
    raise SystemExit(main())
