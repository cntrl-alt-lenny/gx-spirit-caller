#!/usr/bin/env python3
"""
check_call_mismatches.py — calls that do not fit the function they call.

Each source file declares the functions it calls itself, so the compiler never
compares a call with the definition in another file. A wrong call still matches
when the missing value happens to be in its register. This tool compares every
call in our C and C++ files with our own definition of the function:

  * too few, too many: another number of arguments than the definition takes;
  * result: the caller uses the result of a function that we define as `void`;
  * returned: the caller returns the result of such a function;
  * declared: a declaration, in a source file or a header, says that such a
    function has a result. The call still matches, but the line is wrong.

It reads text, not types. Not seen: calls inside macros and through pointers,
functions that are still assembly files, `static` and `inline` functions, and
names that two files define. A function that returns a structure through a
hidden first parameter looks like a fault in both ways and is none.

The ledger `docs/ledger/call-mismatches.tsv` has one line for each kind,
function and calling (or declaring) file, with a reason. `--write` renews the lines of the
regions it reads and keeps the reason of each line that is still there; a new
line gets "not read yet". A reason that starts with "original:" says that the
original game really does this, or that it is no fault.
Plain Python 3.9+: no ROM, no build.

Usage:
    python tools/check_call_mismatches.py [--version eur] [--list] [--write]

Exit codes: 0 always, whatever it finds (this is a list to work from, not yet a
check), 2 a missing folder or an unreadable ledger.
"""
from __future__ import annotations

import argparse
import bisect
import collections
import re
import sys
from collections.abc import Iterator
from pathlib import Path
from typing import NamedTuple

ROOT = Path(__file__).resolve().parent.parent
LEDGER = Path("docs") / "ledger" / "call-mismatches.tsv"
HEADER = "kind\tfunction\tdefined_in\tcaller\treason"
REGIONS = ("eur", "usa", "jpn")
NEW = "not read yet"
KINDS = ("too few", "too many", "result", "returned", "declared")

_BLANK_RE = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)
_DIRECTIVE_RE = re.compile(r"(?m)^[ \t]*#(?:[^\n]*\\\r?\n)*[^\n]*")
_DEFINITION_RE = re.compile(r"(?m)^((?:[A-Za-z_]\w*[ \t*\r\n]+)+?)([A-Za-z_]\w*)[ \t]*\(")
_CALL_RE = re.compile(r"\b([A-Za-z_]\w*)\s*\(")
_DECLARATOR_RE = re.compile(r"(?:^|[;{}\n])\s*(?:[A-Za-z_]\w*[\s*]+)*[A-Za-z_]\w*[\s*]*$")
_DECLARATION_RE = re.compile(r"(?m)(?:^|(?<=[;{}]))[ \t]*((?:[A-Za-z_]\w*[ \t*]+)+?)([A-Za-z_]\w*)[ \t]*\([^;{}]*\)\s*;")
_LABEL_RE = re.compile(r"(?:\bcase\s+[\w\s\-]+|\bdefault|[;{}:]\s*\w+)\s*:$")
_KEYWORDS = {"if", "while", "for", "switch", "return", "sizeof", "else", "do", "typedef", "case"}


class Definition(NamedTuple):
    file: str
    result: str
    parameters: list[str]


class Mismatch(NamedTuple):
    kind: str
    function: str
    defined_in: str
    caller: str
    line: int


def _spaces(match: re.Match[str]) -> str:
    text = match[0]
    if text[0] in "\"'":
        return "0".ljust(len(text))
    return re.sub(r"[^\n]", " ", text)


def blank(text: str) -> str:
    """The text without comments, literals and directives; every other character keeps its place."""
    return _DIRECTIVE_RE.sub(_spaces, _BLANK_RE.sub(_spaces, text))


def closing(text: str, start: int) -> int:
    """The index of the bracket that closes the one at `start`, or -1."""
    depth = 0
    for i in range(start, len(text)):
        if text[i] in "([{":
            depth += 1
        elif text[i] in ")]}":
            depth -= 1
            if depth == 0:
                return i
    return -1


def split_list(text: str) -> list[str]:
    """The arguments or parameters between two brackets."""
    text = text.strip()
    if text in ("", "void"):
        return []
    parts, depth = [""], 0
    for char in text:
        depth += (char in "([{") - (char in ")]}")
        if char == "," and depth == 0:
            parts.append("")
        else:
            parts[-1] += char
    return [part.strip() for part in parts]


def definitions(sources: dict[str, str]) -> tuple[dict[str, Definition], dict[str, set[str]]]:
    """The functions that one file defines for all, and for each file the names that only it knows."""
    found: dict[str, Definition] = {}
    twice: set[str] = set()
    local: dict[str, set[str]] = collections.defaultdict(set)
    for file, text in sources.items():
        for match in _DEFINITION_RE.finditer(text):
            words = match[1].split()
            if match[2] in _KEYWORDS or _KEYWORDS & set(words):
                continue
            end = closing(text, match.end() - 1)
            if end < 0 or not text[end + 1:].lstrip().startswith("{"):
                continue
            if "static" in words or "inline" in words:
                local[file].add(match[2])
                continue
            if match[2] in found and found[match[2]].file != file:
                twice.add(match[2])
            result = [w for w in match[1].replace("*", " * ").split()
                      if w not in ("asm", "extern", "const", "volatile")]
            found[match[2]] = Definition(file, " ".join(result), split_list(text[match.end():end]))
    for name in twice:
        del found[name]
    return found, local


def result_use(before: str, after: str) -> str | None:
    """What a call does with the result: 'no', 'return' or 'yes'; None if it is a declaration."""
    before, after = before.rstrip(), after.lstrip()
    if _DECLARATOR_RE.search(before) and not re.search(r"\b(?:return|else|do|case)\b[^;{}]*$", before):
        return None
    if re.search(r"\(\s*void\s*\)$", before):
        return "no"
    if re.search(r"\breturn$", before):
        return "return"
    ends = after[:1] in (";", ",")
    # a word before the call is `else`, `do` or a macro that is a statement
    if before[-1:] in ("", ";", "{", "}") or re.search(r"\w$", before) or _LABEL_RE.search(before):
        return "no" if ends else "yes"
    if before[-1] == ")":
        depth = 0
        for i in range(len(before) - 1, -1, -1):
            depth += (before[i] == ")") - (before[i] == "(")
            if depth == 0:
                # after `if (x)`, `for (...)` or a macro that is a statement; without a word it is a cast
                return "no" if ends and re.search(r"\w$", before[:i].rstrip()) else "yes"
    return "yes"


def wrong_declarations(file: str, text: str, found: dict[str, Definition]) -> Iterator[Mismatch]:
    """Declarations that give a result to a function that has none."""
    for match in _DECLARATION_RE.finditer(text):
        words = set(match[1].replace("*", " * ").split())
        if match[2] in found and found[match[2]].result == "void" and not words & (_KEYWORDS | {"static"}) \
                and ("void" not in words or "*" in words):
            line = text.count("\n", 0, match.start(2)) + 1
            yield Mismatch("declared", match[2], found[match[2]].file, file, line)


def mismatches(sources: dict[str, str]) -> Iterator[Mismatch]:
    """Every call and declaration that does not fit. `sources`: file name to blanked text."""
    found, local = definitions(sources)
    for file, text in sources.items():
        yield from wrong_declarations(file, text, found)
        braces = [m.start() for m in re.finditer(r"[{}]", text)]
        depth = [0]
        for i in braces:
            depth.append(depth[-1] + (1 if text[i] == "{" else -1))
        for match in _CALL_RE.finditer(text):
            name = match[1]
            if name not in found or name in local[file] or not depth[bisect.bisect(braces, match.start())]:
                continue
            target = found[name]
            end = closing(text, match.end() - 1)
            use = result_use(text[max(0, match.start() - 2000):match.start()], text[end + 1:end + 200])
            if use is None:
                continue
            line = text.count("\n", 0, match.start()) + 1
            count = len(split_list(text[match.end():end]))
            if count != len(target.parameters) and not any("..." in p for p in target.parameters):
                yield Mismatch(KINDS[count > len(target.parameters)], name, target.file, file, line)
            if target.result == "void" and use != "no":
                yield Mismatch("returned" if use == "return" else "result", name, target.file, file, line)


def region_of(file: str) -> str:
    match = re.match(r"src/(usa|jpn)/", file)
    return match[1] if match else "eur"


def read_sources(root: Path, region: str) -> dict[str, str]:
    """The C and C++ files and headers of a region, with libs/, which all regions share, and with
    include/ for EUR: its names are the EUR ones."""
    top = root / "src" if region == "eur" else root / "src" / region
    if not top.is_dir():
        raise FileNotFoundError(f"{top} is missing")
    sources = {}
    for folder in (top, root / "libs", *([root / "include"] if region == "eur" else [])):
        for path in sorted(folder.rglob("*.[ch]*")):
            name = path.relative_to(root).as_posix()
            if path.suffix in (".c", ".cpp", ".h") and (folder != top or region_of(name) == region):
                sources[name] = blank(path.read_text(encoding="utf-8", errors="replace"))
    return sources


def read_ledger(path: Path) -> dict[tuple[str, str, str, str], str]:
    """(kind, function, defined_in, caller) to reason."""
    if not path.exists():
        return {}
    lines = path.read_text(encoding="utf-8").splitlines()
    rows = [line.split("\t") for line in lines[1:]]
    if lines[:1] != [HEADER] or any(len(row) != 5 for row in rows):
        raise ValueError(f"{path}: not the known five columns")
    return {(row[0], row[1], row[2], row[3]): row[4] for row in rows}


def renew(old: dict[tuple[str, str, str, str], str], found: list[Mismatch],
          regions: list[str]) -> dict[tuple[str, str, str, str], str]:
    """The ledger after a run: lines of other regions stay, a line that is still found keeps its reason."""
    # a definition may move to another file: the reason belongs to the call
    reasons = {(kind, function, caller): reason for (kind, function, _, caller), reason in old.items()}
    new = {key: reason for key, reason in old.items() if region_of(key[3]) not in regions}
    for item in found:
        new[item[:4]] = reasons.get((item.kind, item.function, item.caller), NEW)
    return new


def main(argv: list[str] | None = None, root: Path = ROOT) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[1],
                                     epilog="Kinds, limits and the ledger: see the top of this file.")
    parser.add_argument("--version", choices=REGIONS, action="append", help="read this region only (default: all)")
    parser.add_argument("--list", action="store_true", help="print each call")
    parser.add_argument("--write", action="store_true", help=f"renew {LEDGER.as_posix()} for the regions read")
    args = parser.parse_args(argv)
    regions = args.version or list(REGIONS)
    found: list[Mismatch] = []
    try:
        ledger = read_ledger(root / LEDGER)
        for region in regions:
            items = list(mismatches(read_sources(root, region)))
            if region != "eur":  # libs/ is counted once, with EUR
                items = [item for item in items if region_of(item.caller) == region]
            found += items
            text = ", ".join(f"{kind} {sum(i.kind == kind for i in items)}"
                             f" ({len({i.function for i in items if i.kind == kind})})" for kind in KINDS)
            print(f"check_call_mismatches: {region}: calls (functions): {text}")
    except (OSError, ValueError) as exc:
        print(f"check_call_mismatches: {exc}", file=sys.stderr)
        return 2
    if args.list:
        for item in found:
            print(f"{item.caller}:{item.line}: {item.kind}: {item.function} ({item.defined_in})")
    ledger = renew(ledger, found, regions)
    lines = [key for key in ledger if region_of(key[3]) in regions]
    known = sum(ledger[key].startswith("original:") for key in lines)
    unread = sum(ledger[key] == NEW for key in lines)
    print(f"check_call_mismatches: {len(lines)} ledger lines: {known} no fault, {unread} not read yet")
    if args.write:
        body = "".join("\t".join((*key, ledger[key])) + "\n" for key in sorted(ledger))
        with open(root / LEDGER, "w", encoding="utf-8", newline="\n") as handle:
            handle.write(HEADER + "\n" + body)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
