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

and every declaration, in a source file or a header:

  * declared: it gives a result to a function that we define as `void`;
  * no result: it says `void` for a function that gives a result;
  * parameters: it has another number of parameters than the definition;
  * open list: empty brackets for a function that takes something, so that the
    compiler accepts any call;
  * type: a parameter or the result has another size or register: a structure,
    `float`, `double` or 64 bits against anything else;
  * pointer: a pointer against a number, which is the same for the machine.

It trusts the definition: where that is wrong, a right declaration is reported.
Not seen: calls inside macros and through pointers, macros in a source file that
stand for several arguments (those of headers are seen), functions that are still
assembly files, `static` and `inline` functions, names that two files define, a
name on another line than its type, old-style definitions, what a pointer points
to, and `short` or `char` against `int`. A function that returns a structure
through a hidden first parameter looks like a fault in both ways and is none.

The ledger `docs/ledger/call-mismatches.tsv` has one line for each kind,
function and calling (or declaring) file, with a reason. The kinds after
"declared" are not in it: `--list` prints them. `--write` renews EUR only
and keeps the reason of each line that is still there; a new line gets
"not read yet". A reason that starts with "original:" says that the original
game really does this, or that it is no fault. Lines of the kind "unproved" are
written by hand. Only their definition and file can be checked automatically.

`--check` compares EUR with the ledger in both directions. USA and JPN still
have hundreds of differences fixed in EUR. Instead of two more ledgers, scan
each port at the merge base with origin/main and reject additions to that
port. This also covers calls carried over from EUR under other names.
`--base REF` selects the merge base with REF and checks the entire ledger for
growth too, even when checking just one region. Reasons may be edited.
Plain Python 3.9+ and local git: no ROM, no build.

Usage:
    python tools/check_call_mismatches.py [--version eur] [--list] [--write | --check [--base origin/main]]

Exit codes: 0 clean or reporting only, 1 check failed, 2 input or git error.
"""
from __future__ import annotations

import argparse
import bisect
import collections
import hashlib
import re
import subprocess
import sys
import time
from collections.abc import Iterator
from pathlib import Path
from typing import NamedTuple

sys.path.insert(0, str(Path(__file__).resolve().parent))
import baseline_renames as renames  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
LEDGER = Path("docs") / "ledger" / "call-mismatches.tsv"
HEADER = "kind\tfunction\tdefined_in\tcaller\treason"
REGIONS = ("eur", "usa", "jpn")
NEW = "not read yet"
CALLS = ("too few", "too many", "result", "returned")
DECLARATIONS = ("declared", "parameters", "open list", "no result", "type", "pointer")
KINDS = CALLS + DECLARATIONS
IN_LEDGER = (*CALLS, "declared")
BY_HAND = "unproved"
Key = tuple[str, str, str, str]

_BLANK_RE = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)
_DIRECTIVE_RE = re.compile(r"(?m)^[ \t]*#(?:[^\n]*\\\r?\n)*[^\n]*")
_DEFINITION_RE = re.compile(r"(?m)^((?:[A-Za-z_]\w*[ \t*\r\n]+)+?)([A-Za-z_]\w*)[ \t]*\(")
_CALL_RE = re.compile(r"\b([A-Za-z_]\w*)\s*\(")
_DECLARATOR_RE = re.compile(r"(?:^|[;{}\n])\s*(?:[A-Za-z_]\w*[\s*]+)*[A-Za-z_]\w*[\s*]*$")
_DECLARATION_RE = re.compile(r"(?m)(?:^|(?<=[;{}]))[ \t]*((?:[A-Za-z_]\w*[ \t*]+)+?)([A-Za-z_]\w*)[ \t]*\(")
_NEXT_RE = re.compile(r"\s*,([\s*]*)([A-Za-z_]\w*)\s*\(")
_LABEL_RE = re.compile(r"(?:\bcase\s+[^;{}:?]+|\bdefault|[;{}:]\s*\w+)\s*:$")
_EXTERN_C_RE = re.compile(r'\bextern\s+"C"(?=\s*[A-Za-z_])')
_ATTRIBUTE_RE = re.compile(r"\b__attribute__\s*\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\)")
_MACRO_RE = re.compile(r"(?m)^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)[ \t]+([^\n\\]+)$")
_TYPEDEF_RE = re.compile(r"\btypedef\b([^;{}]*)([;{])")
_QUALIFIERS = {"const", "volatile", "register", "extern", "asm"}
_NUMBERS = {"int", "unsigned", "signed", "short", "char", "long", "bool", "_Bool", "enum"}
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
    text = _EXTERN_C_RE.sub(lambda m: "extern" + _spaces(m)[6:], text)
    text = _DIRECTIVE_RE.sub(_spaces, _BLANK_RE.sub(_spaces, text))
    return _ATTRIBUTE_RE.sub(_spaces, text)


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


def typedefs(text: str) -> dict[str, str]:
    """The names that a blanked text gives to types, with what they stand for."""
    found = {}
    for match in _TYPEDEF_RE.finditer(text):
        base, rest = match[1], match[1]
        if match[2] == "{":
            end = closing(text, match.end() - 1)
            if end < 0:
                continue
            base, rest = match[1].split()[0] if match[1].split() else "", text[end + 1:text.find(";", end)]
            rest = f"{base} {rest}"
        if name := re.search(r"\(\s*\*\s*(\w+)\s*\)\s*\(", rest):
            found[name[1]] = "*"
            continue
        first, *others = split_list(rest) or [""]
        if "(" in rest or not (name := re.search(r"(\w+)\s*(\[[^\]]*\]\s*)*$", first)):
            continue
        base = first[:name.start()]
        found[name[1]] = base + ("*" if name[2] else "")
        for other in others:
            if name := re.fullmatch(r"([\s*]*)(\w+)", other):
                found[name[2]] = base.replace("*", " ") + name[1]
    return found


def type_class(text: str, names: dict[str, str]) -> str | None:
    """How a parameter or result is passed: pointer, number, float, double, 64 bits or structure; None if not known."""
    seen = set()
    while True:
        if re.search(r"[*&\[(]", text):
            return "pointer"
        words = [w for w in text.split() if w not in _QUALIFIERS]
        if not words or words[0] == "void":
            return None
        if words[0] in ("struct", "union"):
            return "structure"
        if words[0] in ("float", "double"):
            return words[0]
        if words[0] in _NUMBERS:
            if words.count("long") == 2:
                return "64 bits"
            return "double" if "double" in words else "number"
        if words[0] in seen or words[0] not in names:
            return None
        seen.add(words[0])
        text = names[words[0]]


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


class Declaration(NamedTuple):
    function: str
    result: str
    parameters: str
    start: int  # of the name
    end: int  # after the closing bracket


def declarations(text: str) -> Iterator[Declaration]:
    """The declarations of functions in blanked text; one line may declare several."""
    for match in _DECLARATION_RE.finditer(text):
        words = match[1].replace("*", " * ").split()
        if (_KEYWORDS | {"static", "inline", "operator", "new"}) & set(words) or match[2] in _KEYWORDS:
            continue
        words = [w for w in words if w not in ("extern", "asm")]
        if not words:
            continue
        base = [w for w in words if w != "*"]
        found, name = [], match
        while name:
            end = closing(text, name.end() - 1)
            if end < 0 or re.search(r"[;{}]", text[name.end():end]):
                break
            result = words if name is match else base + ["*"] * name[1].count("*")
            found.append(Declaration(name[2], " ".join(result), text[name.end():end], name.start(2), end + 1))
            name = _NEXT_RE.match(text, end + 1)
        if found and re.match(r"\s*;", text[found[-1].end:]):
            yield from found


def wrong_declaration(item: Declaration, target: Definition, names: dict[str, str] | None = None,
                      target_names: dict[str, str] | None = None, *, ledger_only: bool = False) -> Iterator[str]:
    """What a declaration says that is not so. `names`: the type names that its file and that of the definition know."""
    if target.result == "void" and item.result != "void":
        yield "declared"
    if ledger_only:
        return
    if target.result != "void" and item.result == "void":
        yield "no result"
    pairs = [(item.result, target.result)]
    if not item.parameters.strip():
        if target.parameters:
            yield "open list"
    elif not any("..." in p for p in (item.parameters, *target.parameters)):
        parameters = split_list(item.parameters)
        if len(parameters) != len(target.parameters):
            yield "parameters"
        else:
            pairs += [(p, target.parameters[i]) for i, p in enumerate(parameters)]
    different = [{one, two} for a, b in pairs
                 if (one := type_class(a, names or {})) and (two := type_class(b, target_names or {})) and one != two]
    if any(pair != {"pointer", "number"} for pair in different):
        yield "type"
    if {"pointer", "number"} in different:
        yield "pointer"


def mismatches(sources: dict[str, str], *, ledger_only: bool = False,
               manual: set[Key] | None = None) -> Iterator[Mismatch]:
    """Every call and declaration that does not fit. `sources`: file name to blanked text."""
    found, local = definitions(sources)
    if manual is not None:
        manual.update((BY_HAND, name, d.file, d.file) for name, d in found.items())
    names = {} if ledger_only else {file: typedefs(text) for file, text in sources.items()}
    shared: dict[str, str] = {}
    for file in names:
        if file.endswith(".h"):
            for name, base in names[file].items():
                # two headers that disagree: not known
                shared[name] = base if type_class(shared.get(name, base), {}) == type_class(base, {}) else ""
    names = {file: {**shared, **own} for file, own in names.items()}
    for file, text in sources.items():
        for item in declarations(text):
            if item.function in found and item.function not in local[file]:
                line = text.count("\n", 0, item.start) + 1
                target = found[item.function]
                for kind in wrong_declaration(item, target, names.get(file), names.get(target.file),
                                              ledger_only=ledger_only):
                    yield Mismatch(kind, item.function, target.file, file, line)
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


def list_macros(headers: list[str]) -> dict[str, str]:
    """The macros of headers that stand for several arguments, with as many commas in a text of the same length.
    Left out: names too short for that, and names that two headers define in another way."""
    sizes: dict[str, set[int]] = collections.defaultdict(set)
    for text in headers:
        for match in _MACRO_RE.finditer(_BLANK_RE.sub(_spaces, text)):
            sizes[match[1]].add(len(split_list(match[2])))
    return {name: ",".join("0" * size).ljust(len(name)) for name, (size, *more) in sizes.items()
            if size > 1 and not more and 2 * size - 1 <= len(name)}


def region_of(file: str) -> str:
    match = re.match(r"src/(usa|jpn)/", file)
    return match[1] if match else "eur"


def source_files(root: Path, region: str) -> dict[str, bytes]:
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
                sources[name] = path.read_bytes()
    return sources


def prepare(files: dict[str, bytes]) -> dict[str, str]:
    headers = []
    sources = {}
    for name, raw in files.items():
        text = raw.decode("utf-8", errors="replace").replace("\r\n", "\n")
        sources[name] = blank(text)
        if name.endswith(".h"):
            headers.append(text)
    if lists := list_macros(headers):
        names = re.compile(r"\b(?:" + "|".join(lists) + r")\b")
        sources = {name: names.sub(lambda m: lists[m[0]], text) for name, text in sources.items()}
    return sources


def read_sources(root: Path, region: str) -> dict[str, str]:
    return prepare(source_files(root, region))


def git(root: Path, *args: str, data: bytes = b"") -> bytes:
    return subprocess.run(["git", *args], cwd=root, input=data, capture_output=True, check=True).stdout


def port_sources_at(root: Path, region: str, commit: str, files: dict[str, bytes]) -> dict[str, str]:
    """Read the port and shared libraries without a checkout. Reuse byte-identical
    files to avoid unpacking thousands of blobs on every run."""
    tree = git(root, "ls-tree", "-rz", commit, f"src/{region}", "libs")
    before = {}
    needed = {}
    for entry in tree.split(b"\0"):
        if not entry.endswith((b".h", b".c", b".cpp")):
            continue
        info, path = entry.split(b"\t", 1)
        name, oid = path.decode(), info.split()[2]
        raw = files.get(name)
        if raw is not None and hashlib.sha1(f"blob {len(raw)}\0".encode() + raw).hexdigest().encode() == oid:
            before[name] = raw
        else:
            needed[name] = oid
    if needed:
        out = git(root, "cat-file", "--batch", data=b"".join(oid + b"\n" for oid in needed.values()))
        at = 0
        for name, oid in needed.items():
            end = out.index(b"\n", at)
            actual, kind, size = out[at:end].split()
            at = end + 1 + int(size)
            if actual != oid or kind != b"blob" or out[at:at + 1] != b"\n":
                raise ValueError(f"cannot read {commit}:{name}")
            before[name] = out[end + 1:at]
            at += 1
    return prepare(before)


def parse_ledger(text: str, source: str) -> dict[Key, str]:
    """(kind, function, defined_in, caller) to reason."""
    lines = text.splitlines()
    if lines[:1] != [HEADER]:
        raise ValueError(f"{source}: not the known five columns")
    ledger = {}
    for number, line in enumerate(lines[1:], 2):
        row = line.split("\t")
        if len(row) != 5 or not all(field.strip() for field in row) or row[0] not in (*IN_LEDGER, BY_HAND):
            raise ValueError(f"{source}:{number}: invalid ledger row")
        key = (row[0], row[1], row[2], row[3])
        if key in ledger:
            raise ValueError(f"{source}:{number}: duplicate ledger row")
        ledger[key] = row[4]
    return ledger


def read_ledger(path: Path) -> dict[Key, str]:
    if not path.exists():
        return {}
    return parse_ledger(path.read_text(encoding="utf-8"), str(path))


def follow(key: Key, region: str, before: renames.Tree, now: renames.Tree) -> Key | None:
    """One symbol and two file names. A reused name cannot inherit a finding."""
    kind, name, definition, caller = key
    symbol = renames._symbol(name, before[region], now[region])
    target = renames.follow((kind, definition), before, now)
    site = renames.follow((kind, caller), before, now)
    if symbol is None or target is None or site is None:
        return None
    return kind, symbol, target[1], site[1]


def report(label: str, keys: set[Key]) -> int:
    for key in sorted(keys):
        print(f"  {label}: " + "\t".join(key))
    return len(keys)


def check(root: Path, regions: list[str], base: str | None, listing: bool) -> int:
    ledger = parse_ledger((root / LEDGER).read_text(encoding="utf-8"), LEDGER.as_posix())
    failures = 0
    if base is not None or any(r != "eur" for r in regions):
        ref = base if base is not None else "origin/main"
        commit = git(root, "merge-base", ref, "HEAD").decode().strip()
        if not commit:
            raise ValueError("no merge base")
        before = renames.from_commit(root, commit)
        now = renames.from_disk(root)
        if base is not None:
            path = f"{commit}:{LEDGER.as_posix()}"
            old = parse_ledger(git(root, "show", path).decode(), path)
            allowed = {follow(k, region_of(k[3]), before, now) for k in old}
            added = ledger.keys() - allowed
            renamed = (ledger.keys() & allowed) - old.keys()
            print(f"ledger: {len(added)} added since {commit[:12]}, {len(renamed)} renamed")
            failures += report("ADDED", added)
    for region in regions:
        start = time.monotonic()
        files = source_files(root, region)
        manual: set[Key] = set()
        items = list(mismatches(prepare(files), ledger_only=not listing, manual=manual))
        if listing:
            show(items)
        found = {m[:4] for m in items if m.kind in IN_LEDGER}
        recorded = {k for k in ledger if region_of(k[3]) == region}
        failures += report("STALE", recorded - found - manual)
        if region == "eur":
            failures += report("NEW", found - recorded)
        else:
            old_keys = {m[:4] for m in mismatches(port_sources_at(root, region, commit, files), ledger_only=True)}
            allowed = {follow(k, region, before, now) for k in old_keys}
            print(f"{region}: {len(old_keys)} at {commit[:12]}, {len(found - allowed)} added")
            failures += report("NEW", found - allowed)
        print(f"{region}: {len(found)} distinct findings in {time.monotonic() - start:.2f}s", flush=True)
    print(f"check_call_mismatches: FAIL ({failures})" if failures else "check_call_mismatches: OK")
    return int(bool(failures))


def show(items: list[Mismatch]) -> None:
    for item in items:
        print(f"{item.caller}:{item.line}: {item.kind}: {item.function} ({item.defined_in})")


def renew(old: dict[tuple[str, str, str, str], str], found: list[Mismatch],
          regions: list[str]) -> dict[tuple[str, str, str, str], str]:
    """The ledger after a run: lines of other regions stay, a line that is still found keeps its reason."""
    # a definition may move to another file: the reason belongs to the call
    reasons = {(kind, function, caller): reason for (kind, function, _, caller), reason in old.items()}
    new = {key: reason for key, reason in old.items() if region_of(key[3]) not in regions or key[0] == BY_HAND}
    for item in found:
        if item.kind not in IN_LEDGER:
            continue
        new[item[:4]] = reasons.get((item.kind, item.function, item.caller), NEW)
    return new


def main(argv: list[str] | None = None, root: Path = ROOT) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[1],
                                     epilog="Kinds, limits and the ledger: see the top of this file.")
    parser.add_argument("--version", choices=REGIONS, action="append", help="read this region only (default: all)")
    parser.add_argument("--list", action="store_true", help="print each call and declaration")
    parser.add_argument("--write", action="store_true", help=f"renew EUR in {LEDGER.as_posix()}")
    parser.add_argument("--check", action="store_true", help="check EUR ledger and port changes")
    parser.add_argument("--base", help="check ledger growth and port changes against the merge base with REF")
    args = parser.parse_args(argv)
    checking = args.check or args.base is not None
    if args.write and (checking or (args.version and args.version != ["eur"])):
        parser.error("--write is for EUR only and cannot be combined with --check or --base")
    regions = args.version or (["eur"] if args.write else list(REGIONS))
    found: list[Mismatch] = []
    try:
        if checking:
            return check(root, regions, args.base, args.list)
        ledger = read_ledger(root / LEDGER)
        for region in regions:
            items = list(mismatches(read_sources(root, region)))
            if args.list:
                show(items)
            if region == "eur":
                found += items
            text = ", ".join(f"{kind} {sum(i.kind == kind for i in items)}"
                             f" ({len({i.function for i in items if i.kind == kind})})" for kind in KINDS)
            print(f"check_call_mismatches: {region}: calls and declarations (functions): {text}")
    except (OSError, ValueError, subprocess.CalledProcessError) as exc:
        print(f"check_call_mismatches: {exc}", file=sys.stderr)
        if isinstance(exc, subprocess.CalledProcessError) and exc.stderr:
            print(exc.stderr.decode(errors="replace").strip(), file=sys.stderr)
        return 2
    if "eur" not in regions:
        return 0
    ledger = renew(ledger, found, ["eur"])
    lines = [key for key in ledger if region_of(key[3]) == "eur"]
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
