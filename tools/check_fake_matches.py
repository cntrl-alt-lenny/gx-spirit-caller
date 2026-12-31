#!/usr/bin/env python3
"""
check_fake_matches.py — fail source that reaches identical bytes by something
other than real C.

The three-ROM SHA-1 proves the bytes; it cannot prove the bytes came from code.
A "fake match" is source that makes the build byte-identical without being a
decompilation of the function. This lint names the patterns that mean that in
this project, each for a reason (rounds 004 and 005). Eight are lexical (they
read every source and every header, so inline functions too) and one reads the
built objects:

  raw-data-directive
      A data directive in an `asm` body: mwcc's assembler accepts only `dcd`
      (checked round 005: `dcb`, `dcw`, `opword`, `.word`, `.long`, `.4byte`,
      `space`, `fill` are all "unknown assembler instruction mnemonic"), but
      `dcd` compiles after a label, behind a `#define` alias, through a
      function-like macro, and through token pasting (`CAT(d,cd)`), and every
      spelling emits a raw word into `.text`. The lexical rule catches the
      label, every macro alias (macros are collected tree-wide, headers
      included) and `dcd` after `;` `{` `}` or `:`. It cannot see token
      pasting; `data-in-text` does.
  data-in-text  (object check, `--version`)
      A `$d` (data) mapping symbol in a code section of a C/C++ unit's built
      object whose words are neither loaded by a pc-relative `ldr`/`add` of
      that section nor relocated. That is a raw word in code however it was
      spelled. Literal pools and jump tables are referenced, so honest code is
      clean: 0 findings over the 7,867 C units of the EUR build.
  section-override
      An explicit section attribute, including a __declspec name from
      #pragma define_section, or a #pragma section data_type/code_type
      selection. Follows attribute lists and simple macros across headers,
      but not every macro that stands for __attribute__ or wraps its list.
  data-in-pragma-section
      A statement with `=` between the begin and end of a `#pragma section X`
      region, outside plain function bodies, unless it starts with extern or
      typedef. The project uses those regions only to put static-initializer
      functions in `.init`; data there is bytes planted in a code section.
      An object written without `=` is not seen.
  text-unit-without-function
      A `.c`/`.cpp` unit whose `delinks.txt` entry claims `.text` but whose
      source defines no function: the `.text` bytes cannot come from code.
  register-pin
      A GCC-style register variable, `register T x asm("r4")`, also through
      a macro: forcing a register with no meaning in C.
  do-while-zero
      `do { ... } while (0);` in a function body (not a macro): a no-op
      wrapper that exists only to perturb scheduling, the permuter-noise
      pattern. The zero may be `0`, `0U`, `0x0`, `((0))`, `false`, `FALSE`, `!1`
      or a macro defined as one of those.
  volatile-local
      A `volatile` scalar local, or a volatile local pointer: forces a stack
      slot and ordering that the original program had no reason for. Reached
      as `volatile T x`, `T volatile x`, `T * volatile p`, in the head of a `for`,
      after the body of a struct, or through any name of a `typedef` or a macro
      for such a type. A pointer TO volatile (`volatile T *p`, hardware
      registers) is not flagged, but a scalar beside it (`volatile T *p, x`) or
      in brackets (`volatile T (x)`) is. Nor is a struct with a volatile member.
      The owner allowed one exception: three functions whose original code writes
      a local to the stack and reads it back at every use. `ALLOWED_VOLATILE_LOCALS`
      names the file, the function and the whole declaration of each. An entry
      accepts one declaration, and one more in the USA and in the JPN copy of the
      file, if there is one. Everything else is a finding as before, and an entry
      that the EUR file does not need is a failure. Nothing is accepted where a
      directive of the file or a macro of any header could change the declaration
      or its function (`_may_be_rewritten`). `--list` prints each one that was
      accepted. What the value reads is not checked: other code gives other bytes.
  inline-asm
      `asm` inside the body of a C function, or in a macro: an instruction chosen
      by hand among compiled ones. The owner allowed one, the `clz` helper in
      `ALLOWED_INLINE_ASM`, in that one header, on the same terms.

A source that a `delinks.txt` names and that is not there is an input error, and
so is a region with `--version` that registers no unit.

Not flagged here, by design:

  * The Metrowerks `asm` function escape hatch (`asm void f(void) { ... }`)
    with real mnemonics. `progress.py` counts it as asm-C; it is honest.
  * Hardcoded addresses. Whether `(int *)0x0219a934` is fake depends on what
    the original referenced, which only the relocation tables know; that is
    `tools/check_references.py`'s job.

Known limits: a lexical rule cannot see every macro trick, such as a macro with
a whole block in it or an `#include` within a function, and the object check
trusts a pc-relative load to make a word honest, so a `dcd` word that a real
`ldr` in the same section also happens to load passes. A `$d` word the
original also has as data would need the reference check to catch.

Baseline (format 2, `tools/baseline_file.py`): `tools/fake_match_baseline.txt`
lists the findings on `main` when the lint arrived, ONE LINE PER FINDING:
`rule<TAB>path<TAB>ordinal<TAB>text`, the text being the offending line. The
lint fails on a finding that is not listed and on a listed one that is gone.
A baseline can only shrink: `--prune-baseline` deletes stale lines and adds
nothing, and `tools/check_baseline_growth.py` fails CI on any added line.
`--write-baseline` exists to fill a baseline the first time.

Usage:
    python tools/check_fake_matches.py                 # lint include/, src/ and libs/
    python tools/check_fake_matches.py --version eur --version usa --version jpn
                                                       # ...and the built objects
    python tools/check_fake_matches.py --list          # print every finding
    python tools/check_fake_matches.py --prune-baseline
    python tools/check_fake_matches.py --root DIR      # lint another tree

Exit codes: 0 clean against the baseline, 1 new or stale findings,
2 missing inputs (no src/ or libs/, a registered source that is gone, or a version
that was not built or registers nothing).
"""
from __future__ import annotations

import argparse
import functools
import re
import struct
import sys
from collections import Counter
from dataclasses import dataclass, field
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import baseline_file  # noqa: E402
from check_references import built_units, unit_problems  # noqa: E402
from progress import _strip_c_comments_and_literals, parse_delinks_file  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
BASELINE = Path("tools") / "fake_match_baseline.txt"
SOURCE_DIRS = ("src", "libs")
MACRO_DIRS = ("include", "src", "libs")
SUFFIXES = (".c", ".cpp")
MACRO_SUFFIXES = (".c", ".cpp", ".h", ".hpp", ".inc")
REGIONS = ("eur", "usa", "jpn")
HEADER = [
    "# Fake-match lint baseline: findings on main that CI tolerates, one per line.",
    "# rule<TAB>path<TAB>ordinal<TAB>text. It may only shrink: `--prune-baseline` removes",
    "# stale lines, and tools/check_baseline_growth.py fails CI on any added line.",
]

RULES = (
    "raw-data-directive",
    "data-in-text",
    "section-override",
    "data-in-pragma-section",
    "text-unit-without-function",
    "register-pin",
    "do-while-zero",
    "volatile-local",
    "inline-asm",
)

# The owner's exception, see volatile-local above: file, function, whole declaration (one
# space between words). Nothing may be added without the owner's word.
ALLOWED_VOLATILE_LOCALS = frozenset({
    ("src/main/CARDi_CheckPulledOutCore.legacy.c", "CARDi_CheckPulledOutCore",
     "volatile unsigned int expected = "
     "*(unsigned int *)(CARD_ID_SELECTOR == 0 ? 0x027ff800 : 0x027ffc00);"),
    ("src/main/OS_GetTick.legacy.c", "OS_GetTick", "volatile u16 low;"),
    ("src/main/OS_GetTick.legacy.c", "OS_GetTick", "volatile u64 overflows;"),
    ("src/main/PM_GoSleepMode.legacy.c", "PM_GoSleepMode", "volatile u32 frame;"),
})
# The same for inline-asm: file, function, the whole block.
ALLOWED_INLINE_ASM = frozenset({
    ("include/game/object_size.h", "CountLeadingZeros", "asm { clz x, x }"),
})

_DIRECTIVE_WORDS = (
    r"\.(?:word|byte|hword|short|long|4byte|2byte|incbin|space|fill|int)"
    r"|dcd|dcb|dcw|opword"
)
# A directive with an operand, at the start of a statement or line, or after a
# label (`lbl:`), `;`, `{` or `}`.
_DIRECTIVE_RE = re.compile(
    r"(?:^|[;{}:])\s*(?:" + _DIRECTIVE_WORDS + r")\b(?=[ \t]+[^\s=])",
    re.MULTILINE | re.IGNORECASE,
)
# The same, without the operand requirement: how a macro BODY spells one.
_DIRECTIVE_BODY_RE = re.compile(
    r"(?:^|[;{}:])\s*(?:" + _DIRECTIVE_WORDS + r")\b", re.MULTILINE | re.IGNORECASE
)
_DEFINE_SECTION_RE = re.compile(r"^[ \t]*#[ \t]*pragma[ \t]+define_section[ \t]+(\w+)", re.M)
_SECTION_TYPE_RE = re.compile(
    r"^[ \t]*#[ \t]*pragma[ \t]+section[ \t]+(?:data|code)_type\b", re.M)
_ATTRIBUTE_TOKEN_RE = re.compile(r"[A-Za-z_]\w*|[();{}]")
_PRAGMA_SECTION_RE = re.compile(r"^[ \t]*#[ \t]*pragma[ \t]+section[ \t]+(\w+)[ \t]+(begin|end)\b",
                                re.MULTILINE)
_REGISTER_PIN_RE = re.compile(r"\bregister\b[^;(){}]*\b(?:__asm__|__asm|asm)\s*\(")
_ASM_SUFFIX_RE = re.compile(r"\b(?:__asm__|__asm|asm)\s*\(")
_ZERO_LITERAL = r"\(*\s*(?:0[xX]0+|0[bB]0+|0+)[uUlL]*\s*\)*|false|FALSE|!\s*(?:1|true|TRUE)"
_ZERO_BODY_RE = re.compile(r"\s*(?:" + _ZERO_LITERAL + r")\s*\Z")
_FUNCTION_DEF_RE = re.compile(r"\b[A-Za-z_]\w*\s*\([^;{}()]*(?:\([^;{}()]*\)[^;{}()]*)*\)\s*\{")
# `extern "C" {` (the literal is blanked before this runs) and `namespace x {`:
# what they hold is still at file scope.
_LINKAGE_BLOCK_RE = re.compile(r"\bextern\s*\{|\bnamespace\b(?:\s+[A-Za-z_]\w*)?\s*\{")
_DEFINE_RE = re.compile(r"^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)(\([^)]*\))?[ \t]*(.*)$")
_TYPEDEF_RE = re.compile(r"\btypedef\b([^;{}]*);")
_IDENT_RE = re.compile(r"[A-Za-z_]\w*")
_QUALIFIERS = frozenset("const volatile static register auto inline constexpr".split())
_TYPE_WORDS = frozenset("void bool char short int long float double signed unsigned wchar_t".split())
# `x(value)` at the end of a declarator. What follows `(*x)` in `T (*x)[4]` shows that it is none.
_VALUE_IN_BRACKETS_RE = re.compile(r"\b(\w+)\s*\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\)(?=\s*(?:[,;]|\Z))")
_CONDITIONAL_RE = re.compile(r"^[ \t]*#[ \t]*(?:if|el|endif)", re.MULTILINE)
_INCLUDE_GUARD_RE = re.compile(r"\A\s*#ifndef (\w+)\s+#define \1\n(.*)#endif\s*\Z", re.DOTALL)
_INLINE_ASM_RE = re.compile(r"\b(?:__asm__|__asm|asm)\b(?:\s*\{[^{}]*\})?")
_AGGREGATE_RE = re.compile(r"(\b(?:struct|union|enum)\b[\w\s]*)(\{[^{}]*\})")
# Where a declaration may start: a statement, the head of a `for`, after a label or a condition.
_STATEMENT_RE = re.compile(r"(?:^|[;{}:)]|\bfor\s*\()\s*(?=([A-Za-z_][\w\s]*[;=,\[*(][^;]*))")


@dataclass(frozen=True)
class Finding:
    rule: str
    path: str
    line: int
    text: str
    function: str = ""     # volatile-local and inline-asm only: the function it is in
    declaration: str = ""  # the same: up to the `;` or the `}`, or "" if it may be rewritten


@dataclass
class Aliases:
    """Names that stand for a suspicious token: macros and typedefs, tree-wide."""

    directive: set[str] = field(default_factory=set)   # expands to a data directive
    section: set[str] = field(default_factory=set)     # expands to a section override
    section_names: set[str] = field(default_factory=set)  # only inside __declspec
    attributes: set[str] = field(default_factory=lambda: {"__section__", "__section", "section__"})
    declspec: set[str] = field(default_factory=set)    # wrappers such as ATTR(x)
    pin: set[str] = field(default_factory=set)         # expands to a whole register pin
    asm_suffix: set[str] = field(default_factory=set)  # expands to `asm("r4")`
    volatile: set[str] = field(default_factory=lambda: {"volatile"})  # and each macro or typedef for such a type
    zero: set[str] = field(default_factory=set)        # macro for a zero constant
    header_macros: set[str] = field(default_factory=set)  # every macro that a header defines


def _splice(source: str) -> str:
    """Join backslash-continued lines, as the preprocessor does before lexing:
    a directive split over two lines is still `dcd` (mwcc compiles it)."""
    return re.sub(r"\\[ \t]*\r?\n", "", source)


@functools.cache  # a whole tree needs each text up to three times
def _clean(source: str) -> str:
    """The spliced source with blanks for comments and literals."""
    return _strip_c_comments_and_literals(_splice(source))


def _fold_aggregates(code: str) -> str:
    """Blank the body of every struct, union and enum, so that a declaration with one is a plain
    statement and a member is none. Offsets are unchanged."""
    while True:
        folded = _AGGREGATE_RE.sub(lambda m: m[1] + re.sub(r"[^\n]", " ", m[2]), code)
        if folded == code:
            return code
        code = folded


def _blank_preprocessor(clean: str) -> str:
    """Blank preprocessor lines (macros included) so they are not scanned as code."""
    out = []
    continuing = False
    for line in clean.split("\n"):
        directive = continuing or line.lstrip().startswith("#")
        continuing = directive and line.rstrip().endswith("\\")
        out.append(" " * len(line) if directive else line)
    return "\n".join(out)


def _macro_definitions(clean: str) -> list[tuple[str, str]]:
    """Return (name, body) for each `#define` in comment-stripped source."""
    found = []
    lines = clean.split("\n")
    i = 0
    while i < len(lines):
        line = lines[i]
        while line.rstrip().endswith("\\") and i + 1 < len(lines):
            i += 1
            line = line.rstrip()[:-1] + " " + lines[i]
        m = _DEFINE_RE.match(line)
        if m:
            found.append((m.group(1), m.group(3).strip()))
        i += 1
    return found


def _has_section(code: str, start: int, names: set[str]) -> bool:
    """Read only outer attributes. An argument to align() is not an attribute."""
    depth = 0
    for token in _ATTRIBUTE_TOKEN_RE.finditer(code, start):
        word = token.group()
        if word in ";{}" or (word == ")" and not depth):
            break
        if word == "(":
            depth += 1
        elif word == ")":
            depth -= 1
        elif not depth and (word == "section" or word in names):
            return True
    return False


def _section_offsets(code: str, aliases: Aliases):
    if "__declspec" not in code and "__attribute__" not in code and not any(
            name in code for name in aliases.declspec):
        return
    names = "|".join([r"\b" + re.escape(name) for name in sorted(aliases.declspec)] + ["__declspec"])
    for match in re.finditer(r"(?:" + names + r")\s*\(|(__attribute__)\s*\(\s*\(", code):
        attrs = aliases.attributes if match[1] else aliases.section_names
        if _has_section(code, match.end(), attrs):
            yield match.start()


def collect_aliases(sources: list[str]) -> Aliases:
    """Collect the macro and typedef names that hide a suspicious token.

    Runs to a fixed point, so an alias of an alias (`#define W2 W`) counts.
    """
    macros: list[tuple[str, str]] = []
    typedefs: list[str] = []
    aliases = Aliases()
    for source in sources:
        clean = _clean(source)
        if "define_section" in clean:
            aliases.section_names.update(_DEFINE_SECTION_RE.findall(clean))
        if "__declspec" in clean:
            for line in clean.splitlines():
                m = _DEFINE_RE.match(line)
                if m and m[2] and "".join(m[3].split()) == "__declspec" + "".join(m[2].split()):
                    aliases.declspec.add(m[1])
        macros.extend(_macro_definitions(clean))
        if "typedef" in clean:
            typedefs += _TYPEDEF_RE.findall(_fold_aggregates(_blank_preprocessor(clean)))
    # Expand the pragma name first, then aliases used within attribute lists.
    links = [(name, body) for name, body in macros if _IDENT_RE.fullmatch(body)]
    while True:
        before = len(aliases.section_names) + len(aliases.declspec)
        for name, body in links:
            if name in aliases.section_names:
                aliases.section_names.add(body)
            if body == "__declspec" or body in aliases.declspec:
                aliases.declspec.add(name)
        if len(aliases.section_names) + len(aliases.declspec) == before:
            break
    for names in (aliases.section_names, aliases.attributes):
        while True:
            before = len(names)
            for name, body in macros:
                if _has_section(body, 0, names):
                    names.add(name)
            if len(names) == before:
                break
    while True:
        before = sum(len(getattr(aliases, f)) for f in aliases.__dataclass_fields__)
        for name, body in macros:
            if _DIRECTIVE_BODY_RE.search(body) or _uses(body, aliases.directive):
                aliases.directive.add(name)
            if next(_section_offsets(body, aliases), None) is not None or _uses(body, aliases.section):
                aliases.section.add(name)
            if _REGISTER_PIN_RE.search(body) or (
                    re.search(r"\bregister\b", body) and _uses(body, aliases.asm_suffix)):
                aliases.pin.add(name)
            elif _ASM_SUFFIX_RE.match(body) or _uses(body, aliases.asm_suffix):
                aliases.asm_suffix.add(name)
            if _volatile_names(body + " x", aliases.volatile):
                aliases.volatile.add(name)
            if _ZERO_BODY_RE.match(body) or (
                    body and re.fullmatch(r"\(*\s*[A-Za-z_]\w*\s*\)*", body)
                    and _uses(body, aliases.zero)):
                aliases.zero.add(name)
        for decl in typedefs:
            aliases.volatile.update(_volatile_names(decl, aliases.volatile))
        if sum(len(getattr(aliases, f)) for f in aliases.__dataclass_fields__) == before:
            break
    aliases.zero.discard("")
    return aliases


def _uses(body: str, names: set[str]) -> bool:
    return bool(names) and any(w in names for w in _IDENT_RE.findall(body))


def _name_regex(names: set[str]) -> re.Pattern[str] | None:
    if not names:
        return None
    return re.compile(r"(?<![\w.>])(?:" + "|".join(map(re.escape, sorted(names))) + r")\b")


def _open_linkage_blocks(code: str) -> str:
    """Turn the braces of every `extern "C" { ... }` and namespace into `;`.

    A function inside such a block is a file-scope function; with the braces
    left in, it looked nested and no rule saw its body. Offsets are unchanged.
    """
    chars = list(code)
    for match in _LINKAGE_BLOCK_RE.finditer(code):
        depth = 0
        for i in range(match.end() - 1, len(code)):
            if code[i] == "{":
                depth += 1
            elif code[i] == "}":
                depth -= 1
                if depth == 0:
                    chars[match.end() - 1] = chars[i] = ";"
                    break
    return "".join(chars)


def _function_body_spans(code: str) -> list[tuple[int, int]]:
    """Return (open, close) offsets of every file-scope function body."""
    return _body_spans(_open_linkage_blocks(code))


def _body_spans(code: str) -> list[tuple[int, int]]:
    spans = []
    for match in _FUNCTION_DEF_RE.finditer(code):
        start = match.end() - 1
        if any(a <= start < b for a, b in spans):
            continue
        # Only a brace at file scope opens a function body.
        if code.count("{", 0, start) - code.count("}", 0, start) != 0:
            continue
        depth = 0
        for i in range(start, len(code)):
            if code[i] == "{":
                depth += 1
            elif code[i] == "}":
                depth -= 1
                if depth == 0:
                    spans.append((start, i + 1))
                    break
    return spans


def _function_around(code: str, offset: int, bodies: list[tuple[int, int]]) -> str:
    """Return the name of the function whose body holds `offset`."""
    for match in _FUNCTION_DEF_RE.finditer(code):
        if any(a == match.end() - 1 and a < offset < b for a, b in bodies):
            return _IDENT_RE.match(match.group(0)).group(0)
    return ""


def _line_of(text: str, offset: int) -> int:
    return text.count("\n", 0, offset) + 1


def _snippet(source: str, line: int) -> str:
    lines = source.splitlines()
    return re.sub(r"\s+", " ", lines[line - 1]).strip()[:100] if 0 < line <= len(lines) else ""


def _volatile_names(statement: str, names: set[str]) -> list[str]:
    """The names of the volatile objects that `statement` declares, first in it or not:
    `volatile T x`, `T volatile x`, `T * volatile p`, `volatile T *p, x`, `volatile T (x)`, `volatile T x(*p)`.
    `names` are the words for volatile. After `typedef`, the names of volatile types.

    Without the types, `T x(*p)` can be a value in brackets or not. Both readings count, so the second
    never hides what the first finds; an odd spelling such as `V T (*p);` can be reported for nothing."""
    if not _uses(statement, names):
        return []
    plain = _VALUE_IN_BRACKETS_RE.sub(
        lambda m: m[0] if m[1] in _QUALIFIERS or m[1] in _TYPE_WORDS else m[1], statement)
    return list(dict.fromkeys(_declared_volatile(statement, names) + _declared_volatile(plain, names)))


def _declared_volatile(statement: str, names: set[str]) -> list[str]:
    """One reading of the statement for _volatile_names()."""
    head = re.match(r"[\w\s]*", statement).group()
    words, rest = head.split(), statement[len(head):]
    if not words or words[0] in ("extern", "typedef"):
        return []
    if rest[:1] not in ("*", "("):  # the last word is the first name, not a part of the type
        rest = words.pop() + rest
    declarators, depth = [""], 0
    for c in rest:
        depth += (c in "([{") - (c in ")]}")
        declarators[-1] += c
        if c == "," and not depth:
            declarators.append("")
    found: list[str] = []
    for declarator in declarators:
        # Without its value, array sizes, parameters of a function pointer, or the block of an `if`.
        _, star, after = re.split(r"[=\[;]|\)\s*[({]", declarator)[0].rpartition("*")
        if _uses(after, names) if star else not names.isdisjoint(words):
            found += _IDENT_RE.findall(after)[-1:] or words[-1:]  # the last word in `volatile int x(0)`
    return found


def _may_be_rewritten(clean: str, function: str, declaration: str, header_macros: set[str]) -> bool:
    """True with a conditional directive other than an include guard, or a macro named like the
    function or a word of the declaration. Its value may use a macro of the file (`CARD_ID_SELECTOR`),
    so none may hold what ends a value. No macro of a header may stand in any of that."""
    guard = _INCLUDE_GUARD_RE.match(clean)
    clean = guard[2] if guard else clean
    macros = _macro_definitions(clean)
    fixed = {function, *_IDENT_RE.findall(declaration.partition("=")[0])}
    words = {function, *_IDENT_RE.findall(" ".join([declaration, *(body for _, body in macros)]))}
    return _CONDITIONAL_RE.search(clean) is not None or not words.isdisjoint(header_macros) or any(
        name in fixed or re.search(r"[,;{}]", body) for name, body in macros)


def scan_source(rel: str, source: str, aliases: Aliases | None = None) -> list[Finding]:
    """Return every lexical fake-match finding in one source file.

    `aliases` are the tree-wide macro and typedef names (`collect_aliases`);
    without them only this file's own definitions are known.
    """
    clean = _clean(source)
    source = _splice(source)
    code = _blank_preprocessor(clean)
    if aliases is None:
        aliases = collect_aliases([source])
    findings: list[Finding] = []

    def add(rule: str, offset: int, declaration: str = "") -> None:
        line = _line_of(clean, offset)
        function = _function_around(code, offset, bodies) if declaration else ""
        if declaration and _may_be_rewritten(clean, function, declaration, aliases.header_macros):
            declaration = ""
        findings.append(Finding(rule, rel, line, _snippet(source, line), function, declaration))

    for m in _DIRECTIVE_RE.finditer(code):
        add("raw-data-directive", m.end() - 1)
    if (rx := _name_regex(aliases.directive)):
        for m in rx.finditer(code):
            add("raw-data-directive", m.start())
    for offset in _section_offsets(code, aliases):
        add("section-override", offset)
    if "section" in clean:
        for m in _SECTION_TYPE_RE.finditer(clean):
            add("section-override", m.start())
    if (rx := _name_regex(aliases.section)):
        for m in rx.finditer(code):
            add("section-override", m.start())
    for m in _REGISTER_PIN_RE.finditer(code):
        add("register-pin", m.start())
    if (rx := _name_regex(aliases.pin)):
        for m in rx.finditer(code):
            add("register-pin", m.start())
    if aliases.asm_suffix:
        names = "|".join(map(re.escape, sorted(aliases.asm_suffix)))
        for m in re.finditer(r"\bregister\b[^;(){}]*\b(?:" + names + r")\b", code):
            add("register-pin", m.start())

    bodies = _function_body_spans(code)

    def in_body(offset: int) -> bool:
        return any(a < offset < b for a, b in bodies)

    zero = _ZERO_LITERAL + "".join("|" + re.escape(n) for n in sorted(aliases.zero))
    for m in re.finditer(r"[};]\s*(while\s*\(\s*(?:" + zero + r")\s*\)\s*;)", code):
        if in_body(m.start()):
            add("do-while-zero", m.start(1))
    if bodies and _name_regex(aliases.volatile).search(code):
        for m in _STATEMENT_RE.finditer(_fold_aggregates(code)):
            offset = m.start(1)
            if in_body(offset) and _volatile_names(m.group(1), aliases.volatile):
                add("volatile-local", offset, " ".join(code[offset:code.find(";", offset) + 1].split()))
    for m in _INLINE_ASM_RE.finditer(clean):
        if in_body(m.start()) or code[m.start()] == " ":  # blank: it is in a directive
            add("inline-asm", m.start(), " ".join(m.group().split()))

    # Data defined inside `#pragma section X begin ... end`.
    open_at: int | None = None
    for m in _PRAGMA_SECTION_RE.finditer(clean):
        if m.group(2) == "begin":
            open_at = m.end()
        elif open_at is not None:
            # Without the bodies inside `extern "C" {}`: a data section must
            # not become quieter than it was before those were recognised.
            region = _mask_spans(code, _body_spans(code))[open_at:m.start()]
            for stmt in re.finditer(r"[^;{}]*=[^;]*;", region):
                if not re.match(r"\s*(?:extern|typedef)\b", stmt.group(0)):
                    add("data-in-pragma-section", open_at + stmt.start()
                        + len(stmt.group(0)) - len(stmt.group(0).lstrip()))
            open_at = None
    return findings


def _mask_spans(code: str, spans: list[tuple[int, int]]) -> str:
    chars = list(code)
    for a, b in spans:
        for i in range(a, b):
            if chars[i] != "\n":
                chars[i] = " "
    return "".join(chars)


def defines_function(source: str) -> bool:
    return bool(_function_body_spans(_blank_preprocessor(_clean(source))))


def text_units(root: Path) -> dict[str, list[str]]:
    """Map each C/C++ source claiming `.text` to the delinks files that say so."""
    units: dict[str, list[str]] = {}
    for delinks in sorted((root / "config").rglob("delinks.txt")):
        _module, tus = parse_delinks_file(delinks)
        for tu in tus:
            source = tu.get("source", "")
            if not source.endswith(SUFFIXES):
                continue
            if any(name == ".text" and end > start for name, start, end in tu["sections"]):
                units.setdefault(source, []).append(delinks.relative_to(root).as_posix())
    return units


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8", errors="replace")


def tree_aliases(texts: dict[str, str]) -> Aliases:
    """Collect macro and typedef aliases from every header and source: path -> text."""
    aliases = collect_aliases(list(texts.values()))
    for path, text in texts.items():
        if not path.endswith(SUFFIXES):
            aliases.header_macros.update(name for name, _body in _macro_definitions(_clean(text)))
    return aliases


def scan_tree(root: Path) -> list[Finding]:
    """Every lexical finding of the tree, headers included. main() has looked for missing sources."""
    texts = {path.relative_to(root).as_posix(): _read(path)
             for top in MACRO_DIRS for path in sorted((root / top).rglob("*"))
             if path.suffix in MACRO_SUFFIXES and path.is_file()}
    aliases = tree_aliases(texts)
    findings: list[Finding] = []
    for rel, text in texts.items():
        findings.extend(scan_source(rel, text, aliases))
    for source, _where in sorted(text_units(root).items()):
        if not defines_function(texts.get(source) or _read(root / source)):
            findings.append(Finding("text-unit-without-function", source, 1,
                                    "delinks.txt gives this unit .text; it defines no function"))
    return findings


# --- the object check ------------------------------------------------------

SHF_EXECINSTR = 0x4


class ObjectError(ValueError):
    pass


def _ror(value: int, amount: int) -> int:
    amount %= 32
    return ((value >> amount) | (value << (32 - amount))) & 0xFFFFFFFF


def data_words_in_code(path: Path) -> list[tuple[str, int]]:
    """Return (section, offset) of every raw data word in a code section.

    A `$d` mapping symbol marks data in a code section. A word there is
    honest when a pc-relative `ldr` or `add` in the same section loads it (a
    literal pool) or a relocation covers it (a pointer the linker fills in).
    Anything else is a word somebody wrote into `.text`.
    """
    buf = path.read_bytes()
    if buf[:4] != b"\x7fELF" or buf[4] != 1 or buf[5] != 1:
        raise ObjectError(f"{path}: not a 32-bit little-endian ELF")
    try:
        shoff, = struct.unpack_from("<I", buf, 0x20)
        shentsize, shnum, shstrndx = struct.unpack_from("<HHH", buf, 0x2E)
        sections = [struct.unpack_from("<IIIIIIIIII", buf, shoff + i * shentsize)
                    for i in range(shnum)]
    except struct.error as exc:
        raise ObjectError(f"{path}: truncated ELF ({exc})") from exc

    def cstr(table: bytes, offset: int) -> str:
        end = table.find(b"\0", offset)
        return table[offset:end if end >= 0 else None].decode("utf-8", "replace")

    def strtab(index: int) -> bytes:
        s = sections[index]
        return buf[s[4]:s[4] + s[5]]

    shstr = strtab(shstrndx)
    marks: dict[int, list[tuple[int, str]]] = {}
    for s in sections:
        if s[1] != 2:  # SHT_SYMTAB
            continue
        table = strtab(s[6])
        for off in range(s[4], s[4] + s[5], 16):
            st_name, st_value, _size, _info, _other, st_shndx = struct.unpack_from("<IIIBBH", buf, off)
            name = cstr(table, st_name)
            if name in ("$a", "$t", "$d") and 0 < st_shndx < shnum \
                    and sections[st_shndx][8] & SHF_EXECINSTR:
                marks.setdefault(st_shndx, []).append((st_value, name))
    relocated: dict[int, set[int]] = {}
    for s in sections:
        if s[1] in (4, 9) and 0 < s[7] < shnum:  # SHT_RELA, SHT_REL
            size = 12 if s[1] == 4 else 8
            relocated.setdefault(s[7], set()).update(
                struct.unpack_from("<I", buf, off)[0] for off in range(s[4], s[4] + s[5], size))

    bad: list[tuple[str, int]] = []
    for index, points in marks.items():
        section = sections[index]
        data = buf[section[4]:section[4] + section[5]]
        points.sort()
        spans = [(start, points[i + 1][0] if i + 1 < len(points) else len(data), kind)
                 for i, (start, kind) in enumerate(points)]
        loaded: set[int] = set()
        for start, end, kind in spans:
            if kind == "$a":
                for off in range(start, end - 3, 4):
                    word, = struct.unpack_from("<I", data, off)
                    if word & 0x0F5F0000 == 0x051F0000:            # ldr rd, [pc, #+-imm12]
                        imm = word & 0xFFF
                        loaded.add(off + 8 + (imm if word & 0x00800000 else -imm))
                    elif word & 0x0FEF0000 in (0x028F0000, 0x024F0000):  # add/sub rd, pc, #imm
                        imm = _ror(word & 0xFF, ((word >> 8) & 0xF) * 2)
                        loaded.add(off + 8 + (imm if word & 0x0FEF0000 == 0x028F0000 else -imm))
            elif kind == "$t":
                for off in range(start, end - 1, 2):
                    half, = struct.unpack_from("<H", data, off)
                    if half >> 11 in (0x09, 0x14):                  # ldr rd, [pc, #imm8*4] / add rd, pc, #
                        loaded.add(((off + 4) & ~3) + (half & 0xFF) * 4)
        section_name = cstr(shstr, section[0])
        for start, end, kind in spans:
            if kind != "$d":
                continue
            for off in range(start, end, 4):
                if off not in loaded and off not in relocated.get(index, ()):
                    bad.append((section_name, off))
    return bad


def scan_objects(root: Path, regions: tuple[str, ...]) -> tuple[list[Finding], list[str]]:
    """Run the object check over every built C/C++ unit of each region."""
    findings: list[Finding] = []
    problems: list[str] = []
    for region in regions:
        if not (root / "build" / region / "delinks").is_dir():
            problems.append(f"[{region}] no build/{region}: build the region first")
            continue
        for unit in built_units(root, region):
            if not unit.endswith(SUFFIXES):
                continue
            obj = root / "build" / region / Path(unit).with_suffix(".o")
            if not obj.is_file():
                problems.append(f"[{region}] {unit}: missing {obj.relative_to(root).as_posix()}")
                continue
            try:
                for section, off in data_words_in_code(obj):
                    findings.append(Finding("data-in-text", unit, 0,
                                            f"{region} {section}+0x{off:x}"))
            except ObjectError as exc:
                problems.append(f"[{region}] {unit}: unreadable object ({exc})")
    return findings, problems


# --- the owner's exceptions ------------------------------------------------

def split_allowed(findings: list[Finding]) -> tuple[list[Finding], list[Finding],
                                                    list[tuple[str, ...]]]:
    """Return (accepted, the rest, unused entries) for the two ALLOWED_ lists.

    The USA and JPN copy of a source may have the same volatile locals; such a copy may be missing."""
    volatile = {("volatile-local", *entry) for entry in ALLOWED_VOLATILE_LOCALS}
    allowed = volatile | {("inline-asm", *entry) for entry in ALLOWED_INLINE_ASM}
    left = allowed | {(rule, path.replace("src/", f"src/{region}/", 1), *what)
                      for region in ("usa", "jpn") for rule, path, *what in volatile}
    accepted: list[Finding] = []
    rest: list[Finding] = []
    for f in findings:
        entry = (f.rule, f.path, f.function, f.declaration)
        if entry in left:
            left.remove(entry)  # a second one like it is a finding
            accepted.append(f)
        else:
            rest.append(f)
    return accepted, rest, sorted(left & allowed)


# --- the baseline ----------------------------------------------------------

def entries_of(findings: list[Finding]) -> set[tuple[str, ...]]:
    """One baseline entry per finding: rule, path, ordinal among equal lines, text."""
    seen: Counter = Counter()
    entries = set()
    for f in sorted(findings, key=lambda f: (f.path, f.line, f.rule, f.text)):
        key = (f.rule, f.path, f.text)
        seen[key] += 1
        entries.add((f.rule, f.path, str(seen[key]), f.text))
    return entries


def compare(found: set[tuple[str, ...]], baseline: set[tuple[str, ...]],
            rules: set[str]) -> tuple[list[tuple[str, ...]], list[tuple[str, ...]]]:
    """Return (new, stale), looking only at the rules this run could observe."""
    new = sorted(e for e in found - baseline if e[0] in rules)
    stale = sorted(e for e in baseline - found if e[0] in rules)
    return new, stale


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--root", type=Path, default=ROOT, help="tree to lint (default: this repo)")
    ap.add_argument("--baseline", type=Path, help="baseline file (default: <root>/" + BASELINE.as_posix() + ")")
    ap.add_argument("--version", action="append", choices=REGIONS,
                    help="also check the built objects of this region (repeatable)")
    ap.add_argument("--list", action="store_true", help="print every finding")
    ap.add_argument("--write-baseline", action="store_true",
                    help="record today's findings as the tolerated baseline (first fill only; "
                         "CI fails a baseline that gains lines)")
    ap.add_argument("--prune-baseline", action="store_true",
                    help="delete baseline lines that are no longer found; adds nothing")
    args = ap.parse_args(argv)

    root = args.root.resolve()
    if not any((root / d).is_dir() for d in SOURCE_DIRS):
        print(f"check_fake_matches: no src/ or libs/ under {root}", file=sys.stderr)
        return 2
    baseline_path = args.baseline or root / BASELINE
    regions = tuple(dict.fromkeys(args.version or ()))
    problems = [p for region in REGIONS if region in regions or (root / "config" / region).is_dir()
                for p in unit_problems(root, region, built_units(root, region))]
    object_findings, object_problems = scan_objects(root, regions)
    problems += object_problems
    for p in problems:
        print(f"  INPUT: {p}")
    if problems:
        print("check_fake_matches: INPUT ERROR - no verdict")
        return 2
    accepted, findings, unused = split_allowed(scan_tree(root))
    findings += object_findings
    rules = set(RULES) if regions else set(RULES) - {"data-in-text"}
    found = entries_of(findings)

    if args.list:
        for f in findings:
            print(f"{f.path}:{f.line}: {f.rule}: {f.text}")
        for f in accepted:
            print(f"ACCEPTED {f.path}:{f.line}: {f.rule} in {f.function}: {f.declaration}")
    for rule, path, function, declaration in unused:
        print(f"  UNUSED: {path}: {function}: {declaration} - nothing needs it, "
              f"delete it from the list for {rule}")
    if args.write_baseline and unused:
        print("check_fake_matches: FAIL - the baseline is unchanged")
        return 1
    if args.write_baseline:
        try:
            kept = {e for e in baseline_file.load(baseline_path) if e[0] not in rules}
        except baseline_file.BaselineError:
            kept = set()  # a format-1 file is being replaced
        written = {e for e in found if e[0] in rules} | kept
        baseline_file.write(baseline_path, HEADER, written)
        print(f"check_fake_matches: wrote {len(written)} baseline entries to {baseline_path}")
        return 0

    try:
        baseline = baseline_file.load(baseline_path)
    except baseline_file.BaselineError as exc:
        print(f"check_fake_matches: {exc}", file=sys.stderr)
        return 2
    new, stale = compare(found, baseline, rules)
    if args.prune_baseline:
        baseline_file.write(baseline_path, HEADER, baseline - set(stale))
        print(f"check_fake_matches: pruned {len(stale)} stale baseline entries")
        return 1 if new or unused else 0
    per_rule = Counter(f.rule for f in findings)
    print("check_fake_matches: " + ", ".join(f"{r} {per_rule.get(r, 0)}" for r in RULES if r in rules)
          + f" (baseline entries {len(baseline)})")
    for e in new:
        print(f"  NEW: {e[0]} {e[1]}: {e[3]}")
    for e in stale:
        print(f"  STALE: {e[0]} {e[1]}: {e[3]} - delete the line, or run --prune-baseline")
    for rule, what in (("volatile-local", "volatile locals"), ("inline-asm", "inline assembly")):
        if count := sum(f.rule == rule for f in accepted):
            print(f"  allowed {what}: {count} accepted")
    if new or stale or unused:
        print("check_fake_matches: FAIL")
        return 1
    print("check_fake_matches: OK")
    return 0


if __name__ == "__main__":
    sys.exit(main())
