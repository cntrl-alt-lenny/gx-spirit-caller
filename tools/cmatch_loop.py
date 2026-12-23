#!/usr/bin/env python3
"""cmatch_loop.py — the production c-match loop (brief 619, r7-2).

Composes four already-built pieces that nothing currently chains:

    1. DOSSIER  — retrieve_fewshot (m2c_feed.py, the retriever) + struct
       decls (the module's *_core.h, brief 286+/609/613) + an m2c draft
       skeleton (m2c_feed.py's render/build_context/run_m2c) [+ suggest_
       coercion hints, added AFTER the first compile attempt — see
       `enrich_with_coercion`'s docstring for why suggest_coercion can't
       run pre-compile no matter how step-1/step-2 is phrased].
    2. ONE SERIALIZED compile + fastmatch sweep — fastmatch.match_one(),
       one candidate at a time, no parallel wine calls from this tool.
    3. CLASSIFY each candidate accept / iterate / park.
    4. HAND ACCEPTS to batch_sha1.py for the real gate (opt-in --gate;
       never automatic — see "NOT AUTO-SHIP" below).

NOT AUTO-SHIP (r7-26: "two gate gaps survive fastmatch-RESOLVED"). This
loop's default behavior stops at draft/compile/score: it writes no git
commits, and by default does not even invoke batch_sha1.py. batch_sha1.py
itself never commits either (confirmed by reading it — zero `git`
occurrences) — getting from "accepted" to "shipped" is a deliberate,
separate, brain-gated step, matching docs/research/tool-scout-swarm-
2026-06-19.md's "gate gap is load-bearing" finding: objdiff/fastmatch-
100% is necessary, never sufficient; only the linked 3-region `ninja
sha1` is truth.

PERSISTENCE — "queue re-injection, not a prompt" (the brief's own
phrase). A JSON state file (`--state`, default under build/, gitignored
by convention) tracks each candidate's status (pending / accepted /
iterate / parked) and attempt count across invocations. A plain re-run
with the SAME candidate list automatically skips already-resolved
(accepted/parked) candidates and retries "iterate" ones — no special
"re-inject" code path is needed, since an iterate candidate simply never
leaves the loop's effective queue until it resolves. This deliberately
diverges from batch_carve.py's pattern (confirmed by reading it: batch_
carve keeps NO JSON state file at all — its "done" record is git commits,
since it auto-commits on every green gate, and its "parked" record is a
flat skip-list text file). This loop explicitly does not auto-commit, so
it has no git-based ground truth to derive state from and must track its
own — the same DURABLE, INSPECTABLE, HARNESS-not-PROMPT spirit, adapted
to a tool that stops short of shipping.

r9 CAUTION (brief 611, AGENTS.md LANE STATE): the retriever's HONEST
baseline is family-hit@5 = 53.5%, not the earlier (miscounted, 24-query)
95.8% figure. The dossier's few-shot sibling is a comprehension aid for
a human/agent writing the next draft, never a signal this loop's own
classify() trusts — classify() looks ONLY at fastmatch's real compiled
match_percent. Over-trusting the retriever here would be exactly the
mistake r9 flags.

ATTEMPT_CAP = 3 (r7-10: "attempt-cap = 3, not the peer's 28 — one lane
makes long-tail attempt economics infeasible"). A candidate that hasn't
reached 100% after 3 attempts auto-parks rather than looping forever.

TWO TIERS PER ATTEMPT: a source that compiles on the default tier but does
not match is compiled once more as `.sp1p2.c` (mwcc 2.0/sp1p2). 14 functions
match only there. Only an exact match keeps the suffix; otherwise the default
tier's result is the one that counts. Both compiles are one attempt.

THE C-MATCH SCENARIO (brief 620): an already-.s-matched candidate --
the readable-C conversion target this whole tool exists to drain -- has
NO gap object (dsd only emits one for byte ranges no TU claims, and an
already-matched TU claims its own). `s_routed_complete_tu()` detects
this and `process_candidate` wraps dossier-build + compile + fastmatch
in a per-candidate TemporaryGap, additionally displacing the still-
present `.s` sibling for the compile window (writing a draft `.c` next
to it otherwise produces a real ninja "multiple rules generate the same
output" error -- confirmed on the first real attempt against this
scenario, not a hypothetical). Both are restored unless the candidate
is accepted, in which case the `.s` stays removed (matching the
project's own convention: no already-.c-converted function anywhere in
this tree keeps a sibling `.s`) and the winning draft is left on disk
for batch_sha1.py to find-and-flip. `--source-overrides-dir DIR` feeds
a hand-improved `<func>.c` back through this same path -- the CLI-level
version of "iterate the iterate-class ones with judgment"; the plain
positional-args/`--candidates-file` path alone had no way to do this
short of the Python API's `source_overrides` parameter.

Usage:
    python tools/cmatch_loop.py eur func_02000e34 func_02001e5c \\
        --state build/cmatch_loop/state.json

    python tools/cmatch_loop.py eur --candidates-file queue.txt --gate

    python tools/cmatch_loop.py --canary eur func_0201b6c4 func_0201ada0 \\
        func_020215d8 func_02022260 func_02033f10
"""

from __future__ import annotations

import argparse
import dataclasses
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
_TOOLS = ROOT / "tools"
if str(_TOOLS) not in sys.path:
    sys.path.insert(0, str(_TOOLS))

import fastmatch  # noqa: E402
import m2c_feed  # noqa: E402
import progress  # noqa: E402
import suggest_coercion  # noqa: E402

DEFAULT_STATE_PATH = ROOT / "build" / "cmatch_loop" / "state.json"
SECOND_TIER_SUFFIX = ".sp1p2.c"
ATTEMPT_CAP = 3  # r7-10


# m2c deliberately leaves uncertain types as `?` and uses `void *` for
# pointer-shaped values. That is useful for a human draft, but MWCC rejects
# the placeholders before it can produce an object for fastmatch. The
# compile probe gets a conservative, named-field scaffold: it is explicitly
# a drafting aid, not a claim that these inferred types are byte-correct.
_UNKNOWN_FIELD_RE = re.compile(r"(?:->|\.)\s*(unk[0-9A-Fa-f]+)\b")
_FIELD_BASE_RE = re.compile(
    r"\b([A-Za-z_]\w*)\s*(?:->|\.)\s*unk[0-9A-Fa-f]+\b"
)
_STANDALONE_UNKNOWN_RE = re.compile(r"(?<![A-Za-z0-9_])\?(?![A-Za-z0-9_])")
_RAW_ADDRESS_FIELD_RE = re.compile(
    r"\((?:void|u8|u16|u32|s8|s16|s32)\s+\*\)"
    r"(0x[0-9A-Fa-f]+)->(unk[0-9A-Fa-f]+)"
)
_ADDRESS_DEREF_RE = re.compile(
    r"\*\(&([A-Za-z_]\w*)\s+\+\s+([^;]+?)\)"
)

# m2c's --context feeds it every module core-header struct, including the
# brief-609/613 mined per-player field-table banks (Ov002D016c, Ov002Ce288,
# etc.) whose fields are named `f_<hex offset>` -- a DIFFERENT convention
# from the plain `unkNN` scaffold above. Those banks are declared as the
# real mined struct only under `#ifdef M2C_CONTEXT_BUILD`; a normal (non-
# context) compile sees the SAME global as `extern char NAME[]` instead
# (ov002_core.h's own documented reason: the char[] form is what ~20
# already-shipped TUs cast-offset into, so the struct form can't also be
# in scope). m2c's context-informed draft still emits `NAME.f_XXX` /
# `NAME->f_XXX` regardless -- a guaranteed "not a struct/union/class"
# error confirmed against a real mwcc run (round 0907, 6+ independent
# ov002 candidates). `TYPE field_name;` in the header names the field's
# real width; default to `int` (the documented majority case) only when
# the field can't be found.
_MINED_FIELD_RE = re.compile(
    r"\b([A-Za-z_]\w*)\s*(->|\.)\s*f_([0-9A-Fa-f]+)\b"
)
_MINED_FIELD_DECL_RE = re.compile(
    r"^\s*(u8|u16|u32|s8|s16|s32|int|unsigned\s+\w+)\s+f_([0-9A-Fa-f]+)\s*;",
    re.M,
)


def skeleton_includes(struct_header_path, struct_header_text) -> list[str]:
    """Choose the m2c skeleton's type-declaration preamble.

    Round 0908 correction: this selection used to be inline in
    `build_dossier`, whose only regression test needs a configured EUR
    build, vendored m2c and `arm-none-eabi-objdump` -- so it is SKIPPED
    both in CI and on the Windows brain host, and a mutation reverting the
    fix left the suite green. The rule is pure string logic, so it is
    lifted here where it can be tested on any host.

    Prepending `<nitro/types.h>` unconditionally is a 100% compile blocker
    for any module whose own `*_core.h` redeclares `u32` (mwcc: "identifier
    'u32' redeclared"). No shipped .c in this tree includes both. When the
    module header already supplies the unsigned widths, fall back to the
    project's own third precedent -- self-contained local typedefs for just
    the signed widths the core header omits.
    """
    header_redeclares_u32 = bool(
        struct_header_text
        and re.search(r"typedef\s+.+\bu32\s*;", struct_header_text)
    )
    if header_redeclares_u32:
        includes = ["typedef signed char s8;", "typedef signed short s16;",
                    "typedef signed int s32;", "typedef signed long long s64;"]
    else:
        includes = ["#include <nitro/types.h>"]
    if struct_header_path:
        includes.append(f'#include "{Path(struct_header_path).name}"')
    return includes


# Round 0908 correction: the real ov002_core.h declares 162 `f_<hex>` fields
# across several mined banks over only 144 distinct offsets, and three of them
# (f_0, f_4, f_c) are declared BOTH `int` and `u16` in different banks. Keying
# the lookup on the offset alone let whichever bank parsed last win, so a
# 2-byte field could be read as 4 and over-read its neighbour -- exactly the
# failure this width lookup exists to prevent. Keep the NARROWEST declared
# width on a collision: reading a field too narrow shows up as a mismatch on
# the next iteration, over-reading a neighbour silently corrupts the draft.
_C_WIDTHS = {
    "u8": 1, "s8": 1, "char": 1, "unsigned char": 1,
    "u16": 2, "s16": 2, "short": 2, "unsigned short": 2,
    "u32": 4, "s32": 4, "int": 4, "unsigned int": 4, "unsigned long": 4,
}


def _mined_field_types(header_text: str | None) -> dict[str, str]:
    if not header_text:
        return {}
    narrowest: dict[str, tuple[int, str]] = {}
    for ctype, offset in _MINED_FIELD_DECL_RE.findall(header_text):
        key = offset.lower()
        normalised = " ".join(ctype.split())
        width = _C_WIDTHS.get(normalised, 4)
        if key not in narrowest or width < narrowest[key][0]:
            narrowest[key] = (width, normalised)
    return {key: value[1] for key, value in narrowest.items()}


def prepare_compile_source(source: str, header_text: str | None = None) -> str:
    """Make an m2c draft syntactically compilable for the first probe.

    m2c's `?` and `unkNNN` markers are honest uncertainty markers, not C
    syntax. Give them a small MWCC-compatible scaffold so cmatch_loop can
    distinguish "draft compiled, now iterate on bytes" from "the tool could
    not even create an object". The transformation intentionally preserves
    the function body and does not promise a match.

    `header_text` (the module's own *_core.h, when available) supplies real
    field widths for the mined `f_<hex>` field-table rewrite above -- pass
    it whenever the caller has a dossier's struct_header_text on hand.
    """
    field_names = set(_UNKNOWN_FIELD_RE.findall(source))
    field_bases = set(_FIELD_BASE_RE.findall(source))
    address_bases = set(re.findall(r"&([A-Za-z_]\w*)", source))

    lines = [
        "struct M2CUnknown {",
    ]
    # m2c's `unkNN` name IS the field's real byte offset into the struct
    # (hex). Emitting one sequential `int` per field with no gap makes every
    # field after the first real gap land 4+ bytes short of its true offset
    # -- confirmed regression, see the padding-bug canary in this module's
    # test coverage. Insert explicit padding to close each gap.
    # Round 0908 correction: one bare `int` per field assumes every field is
    # 4 bytes wide, so any halfword or byte access silently OVERLAPS -- `unk2`
    # after `unk0` gives gap = 2 - 4 = -2, no padding is emitted, no error is
    # raised, and `unk2` lands at byte 4 instead of byte 2. That is the same
    # silent-wrong-offset class the padding fix exists to close, and 9 files
    # in this tree carry unkNN offsets spaced under 4 bytes apart. Size each
    # field to the room actually available before the next referenced offset.
    offsets = sorted(int(field[3:], 16) for field in field_names)
    by_offset = {int(field[3:], 16): field for field in field_names}
    prev_end = 0
    for index, offset in enumerate(offsets):
        gap = offset - prev_end
        if gap > 0:
            lines.append(f"    char _pad{prev_end:x}[{gap}];")
        room = offsets[index + 1] - offset if index + 1 < len(offsets) else 4
        width = 4 if room >= 4 else 2 if room >= 2 else 1
        ctype = {4: "int", 2: "short", 1: "char"}[width]
        lines.append(f"    {ctype} {by_offset[offset]};")
        prev_end = offset + width
    lines.extend(["};", ""])

    # Pointer-shaped unknown parameters are more useful as the scaffold type
    # than as int pointers, while scalar unknowns remain int-sized MWCC args.
    text = source.replace("? *", "struct M2CUnknown *")
    text = _STANDALONE_UNKNOWN_RE.sub("int", text)

    for name in sorted(field_bases, key=len, reverse=True):
        text = re.sub(rf"\bvoid \*{re.escape(name)}\b",
                      f"struct M2CUnknown *{name}", text)
        text = re.sub(rf"\bint {re.escape(name)}\b",
                      f"struct M2CUnknown {name}", text)
        text = re.sub(rf"\bextern int {re.escape(name)}\b",
                      f"extern struct M2CUnknown {name}", text)
        # --context (build_context()) sometimes gives m2c enough to infer a
        # real, already-named core-header struct (e.g. `struct Ov002Self
        # *arg0`) for a parameter the body ALSO accesses via `unkNN` fields
        # that struct doesn't have -- confirmed against a real mwcc run
        # ("'unk2' is not a member of class 'struct Ov002Self'", round
        # 0907). The named type is m2c's inference, not ground truth; the
        # scaffold wins the same way it already does for the void*/int
        # cases above.
        text = re.sub(rf"\bstruct \w+ \*{re.escape(name)}\b",
                      f"struct M2CUnknown *{name}", text)

    # An unknown local passed by address needs the aggregate scaffold too;
    # otherwise a generated `? local` becomes `int local` and cannot satisfy
    # a generated unknown-pointer helper prototype.
    for name in sorted(address_bases, key=len, reverse=True):
        text = re.sub(rf"\bint {re.escape(name)}\b",
                      f"struct M2CUnknown {name}", text)

    # m2c emits `(type *)ADDR->unkN` for unknown MMIO bases. Make the
    # intended pointer/member operation explicit so MWCC accepts it.
    text = _RAW_ADDRESS_FIELD_RE.sub(
        r"((struct M2CUnknown *)\1)->\2", text
    )

    # A few pool/stack expressions dereference an unknown aggregate address.
    # Read those words through a byte-addressed int pointer in the scaffold.
    text = _ADDRESS_DEREF_RE.sub(
        r"*(int *)((char *)&\1 + \2)", text
    )

    # Mined per-player field-table access (see _MINED_FIELD_RE above):
    # rewrite NAME.f_XXX / NAME->f_XXX into the byte-offset-cast form that
    # already compiles against the char[]-declared global (matching the
    # project's own documented convention -- ov002_core.h literally spells
    # out `CE288->f_5a8 // was *(int*)(data_ov002_022ce288+0x5a8)`).
    field_types = _mined_field_types(header_text)

    def _mined_field_sub(m: re.Match) -> str:
        name, offset_hex = m.group(1), m.group(3)
        ctype = field_types.get(offset_hex.lower(), "int")
        return f"(*({ctype} *)({name} + 0x{offset_hex}))"

    text = _MINED_FIELD_RE.sub(_mined_field_sub, text)
    return "\n".join(lines) + text


# --------------------------------------------------------------------------- #
# Path derivation (mirrors m2c_feed.find_core_header / fastmatch.ninja_target_path)
# --------------------------------------------------------------------------- #

def module_dir(module: str) -> str:
    """'main' -> 'main'; 'ov002' -> 'overlay002' (m2c_feed.find_core_header's
    own convention, verbatim)."""
    return "main" if module == "main" else f"overlay{module[2:]}"


def src_path(region: str, module: str, func: str, suffix: str = ".c") -> Path:
    """The canonical source path a matched TU for `func` lives (or would
    live) at. EUR is unprefixed; USA/JPN are region-ported copies under
    src/<region>/ (CLAUDE.md's documented convention)."""
    base = ROOT / "src" if region == "eur" else ROOT / "src" / region
    return base / module_dir(module) / f"{func}{suffix}"


# --------------------------------------------------------------------------- #
# Dossier
# --------------------------------------------------------------------------- #

@dataclasses.dataclass
class Dossier:
    """The per-candidate reference bundle (r7-6): a matched-sibling .c via
    the retriever, the module's struct decls, an m2c draft skeleton, and
    (once a compile has happened) suggest_coercion wall hints."""
    func: str
    region: str
    module: str
    fewshot: list[dict] = dataclasses.field(default_factory=list)
    fewshot_error: str | None = None
    struct_header_path: str | None = None
    struct_header_text: str | None = None
    m2c_skeleton: str | None = None
    m2c_error: str | None = None
    context_error: str | None = None
    coercion_hits: list[dict] | None = None
    coercion_error: str | None = None
    unresolved_types_patched: int = 0

    def render_markdown(self) -> str:
        parts = [f"# Dossier: {self.func} ({self.region}/{self.module})", ""]
        parts.append("## Retrieved matched siblings (BM25 few-shot, r9: honest "
                      "baseline family-hit@5 = 53.5% -- a comprehension aid, "
                      "not an oracle)")
        if self.fewshot:
            for ex in self.fewshot:
                parts.append(f"- `{ex['name']}` ({ex['module']}, 0x{ex['addr']:x})")
        elif self.fewshot_error:
            parts.append(f"- (unavailable: {self.fewshot_error})")
        else:
            parts.append("- (none retrieved)")
        parts.append("")
        parts.append("## Struct decls")
        if self.struct_header_path:
            parts.append(f"- `{self.struct_header_path}`")
        else:
            parts.append("- (module has no consolidated *_core.h)")
        parts.append("")
        parts.append("## m2c draft skeleton")
        if self.context_error:
            parts.append(f"_(no --context: {self.context_error} -- drafted "
                          "context-less, same as a module with no *_core.h)_")
        if self.m2c_skeleton:
            if self.unresolved_types_patched:
                parts.append(f"_({self.unresolved_types_patched} unresolved-type `?` "
                              "placeholder(s) patched to `int` so this compiles at all "
                              "-- likely WRONG types worth checking by hand, not a real "
                              "fix; see suggest_coercion hints below once compiled.)_")
            parts.append("```c")
            parts.append(self.m2c_skeleton.rstrip("\n"))
            parts.append("```")
        else:
            parts.append(f"- draft failed: {self.m2c_error}")
        parts.append("")
        parts.append("## suggest_coercion wall hints")
        if self.coercion_hits:
            for hit in self.coercion_hits:
                parts.append(f"- **{hit['wall_id']}** ({hit['confidence']}): "
                              f"{hit['recipe']} — {hit['anchor']}")
        elif self.coercion_error:
            parts.append(f"- (unavailable: {self.coercion_error})")
        else:
            parts.append("- (not yet run — needs a compiled .o; populated after "
                          "the first compile attempt, see enrich_with_coercion)")
        return "\n".join(parts) + "\n"


_UNRESOLVED_TYPE_RE = re.compile(r"(?<![\w?])\?(?=\s+\w+\s*\()")


def patch_unresolved_types(text: str) -> tuple[str, int]:
    """Replace m2c's `?` unresolved-type placeholder with `int` wherever
    it stands in for a function's return type (`? func_X(...)`), and
    report how many replacements were made.

    `?` is not valid C -- m2c prints it when it cannot infer a type
    (r7-6's documented limitation: "mis-resolves pool literals ->
    ?/void*"), and a raw `?`-carrying draft is a hard compile error, not
    a partial match (confirmed against real mwcc: `declaration syntax
    error` / `expression syntax error`, not a diff). This does not fix
    the underlying unresolved-type problem -- the substituted `int` may
    well be the wrong type (a pointer, a different width) -- it only
    gets the draft to a state fastmatch can score at all, converting a
    guaranteed 0%/compile_error into a real, if likely imperfect,
    percentage a human can iterate from. Only matches `?` immediately
    followed by whitespace-then-identifier-then-`(` (a declaration/call
    return-type position) to avoid mangling a `?` that might legitimately
    appear elsewhere (e.g. inside a string or comment m2c happened to
    emit) -- deliberately narrow rather than a blanket find-replace.
    """
    patched, count = _UNRESOLVED_TYPE_RE.subn("int", text)
    return patched, count


def build_dossier(region: str, func: str, module: str, *, k: int = 3,
                   objdump: str = "arm-none-eabi-objdump") -> Dossier:
    """Assemble the pre-compile portion of a candidate's dossier: the
    retriever's top-k matched siblings, the module's struct-decl header
    (if any), and an m2c draft skeleton. All three are build-free (need
    only the delinked gap object, not a compile) — coercion hints are
    NOT part of this function; see `enrich_with_coercion`.
    """
    dossier = Dossier(func=func, region=region, module=module)

    # Resolved once, shared by both the retriever and m2c-skeleton steps
    # below (both need the candidate's OWN gap object to disassemble).
    # An earlier version of this function passed retrieve_fewshot an
    # empty-string `obj` instead of this resolved path -- retrieve_fewshot
    # takes `obj` as a caller-supplied object PATH, not something it
    # looks up itself (confirmed by reading its body: it runs
    # `objdump -d <obj>` directly), so that call silently disassembled
    # nothing and every dossier reported "no siblings retrieved" — not a
    # real absence of matches, an unhandled FeedError being swallowed by
    # a too-broad `except Exception: dossier.fewshot = []`. Caught by
    # directly inspecting a real dossier's rendered output and finding
    # "(none retrieved)" for a function objdump could plainly disassemble
    # by hand; fixed by resolving obj_path first and recording any
    # genuine failure in fewshot_error instead of masking it as empty.
    try:
        obj_path = m2c_feed.find_object(region, func, objdump, module=module)
    except Exception as exc:  # noqa: BLE001
        dossier.fewshot_error = f"{type(exc).__name__}: {exc}"
        dossier.m2c_error = f"{type(exc).__name__}: {exc}"
        return dossier

    try:
        examples = m2c_feed.retrieve_fewshot(region, obj_path, func, k, objdump=objdump)
        dossier.fewshot = [
            {"name": ex.name, "module": ex.module, "addr": ex.addr}
            for ex in examples
        ]
    except Exception as exc:  # noqa: BLE001 — advisory; record, don't sink
        # the candidate over a retrieval failure (r9: the retriever is a
        # comprehension aid, not load-bearing for classify()).
        dossier.fewshot_error = f"{type(exc).__name__}: {exc}"

    header = m2c_feed.find_core_header(region, module)
    if header is not None:
        dossier.struct_header_path = str(header.relative_to(ROOT))
        try:
            dossier.struct_header_text = header.read_text()
        except OSError:
            dossier.struct_header_text = None

    try:
        s_text = _disasm_to_s(region, func, obj_path, objdump)
        # build_context() already returns None gracefully when a module has
        # no *_core.h; it does NOT do the same when the header exists but
        # m2ctx.py's `gcc -E` preprocess step fails (e.g. no host gcc on
        # PATH, hit on a real Windows lane with no MinGW installed) -- that
        # raises instead. Left uncaught, that exception used to escape this
        # whole try block and drop the dossier's m2c_skeleton to None
        # entirely, contradicting this function's own "proceeds context-
        # less" docstring/comment below: a missing context is advisory (m2c
        # falls back to `?`/unkNNN placeholders same as the no-header case),
        # not a reason to lose the skeleton.
        try:
            context = m2c_feed.build_context(region, module)
        except Exception as exc:  # noqa: BLE001
            context = None
            dossier.context_error = f"{type(exc).__name__}: {exc}"
        raw_skeleton = m2c_feed.run_m2c(func, s_text, context)
        raw_skeleton, n_patched = patch_unresolved_types(raw_skeleton)
        dossier.unresolved_types_patched = n_patched
        # brief 620: run_m2c's OWN output is never standalone-compilable
        # -- confirmed against a real mwcc run (not just eyeballing the
        # text, which is all brief 609 did): it freely emits m2c's `s32`/
        # `u32`-family type names with NO #include for them anywhere in
        # its own output. `--context` only feeds those names to m2c's
        # decompilation/type-inference step; it does not also add the
        # matching #include to what m2c PRINTS. `s32` itself isn't even
        # defined by any module's own *_core.h (checked: ov002_core.h
        # and ov008_core.h each define u8/u16/u32 only) -- the project's
        # own convention for it is `#include <nitro/types.h>` (36 real
        # matched files do exactly this). Prepending both makes the
        # skeleton what run_m2c's docstring already implies it should
        # be: a drop-in draft, not just decompiler-accurate prose.
        #
        # ROUND 0907: unconditionally prepending BOTH is a real, 100%
        # blocker for any module whose own *_core.h redeclares u8/u16/u32
        # -- confirmed against a real mwcc run on func_ov002_022b0198 --
        # `identifier 'u32' redeclared ... was declared as: 'unsigned
        # long' [nitro/types.h] ... now declared as: 'unsigned int'
        # [ov002_core.h]`. No shipped .c file in this tree includes both
        # headers together (checked: 0 of the ~470 files that include
        # ov002_core.h also include nitro/types.h) -- the two established
        # patterns are "core header only" or "nitro/types.h only", never
        # combined. Only add nitro/types.h when the module's own header
        # does NOT already redeclare these primitives; otherwise fall
        # back to the project's own third precedent (self-contained local
        # typedefs, e.g. func_ov002_0220a184.c's `typedef int s32;`) for
        # just the signed widths the core header omits.
        includes = skeleton_includes(
            dossier.struct_header_path, dossier.struct_header_text)
        dossier.m2c_skeleton = "\n".join(includes) + "\n\n" + raw_skeleton
    except Exception as exc:  # noqa: BLE001 — m2c has many failure modes; the
        # dossier records the failure and proceeds context-less rather than
        # aborting the whole candidate (r7-6: the dossier is a comprehension
        # aid, losing one component shouldn't sink the candidate).
        dossier.m2c_error = f"{type(exc).__name__}: {exc}"

    return dossier


def _disasm_to_s(region: str, func: str, obj_path: str, objdump: str) -> str:
    """objdump -d -r the gap object and render it m2c-ready, via m2c_feed's
    own render() — the same path m2c_feed's CLI uses without --m2c."""
    result = subprocess.run(
        [objdump, "-d", "-r", "--architecture=armv5te", obj_path],
        capture_output=True, text=True, cwd=ROOT, check=True,
    )
    lines = result.stdout.splitlines()
    # Thumb detection is derived from the disassembly, not the symbol name.
    return m2c_feed.render(lines, func, thumb=_looks_thumb(result.stdout))


def _looks_thumb(objdump_text: str) -> bool:
    return bool(re.search(r"^\s+[0-9a-f]+:\s+[0-9a-f]{4}\s+\S", objdump_text, re.M)
                and not re.search(r"^\s+[0-9a-f]+:\s+[0-9a-f]{8}\s", objdump_text, re.M))


def enrich_with_coercion(dossier: Dossier, c_path: Path, region: str, func: str) -> Dossier:
    """Populate coercion_hits AFTER a compile attempt exists.

    suggest_coercion.py structurally cannot run before a compile: its
    entry point (`parse_objdiff_json` -> `suggest`) needs objdiff JSON
    diffing the CANDIDATE'S OWN compiled .o against the gap object
    (confirmed by reading suggest_coercion.py: `_find_object_files`
    globs `build/<region>/src/**/{symbol}.o`, i.e. an ALREADY-COMPILED
    object). The brief's step-1/step-2 framing lists it under "dossier"
    (step 1) — this implementation instead calls it once step 2's
    compile has produced the .o it needs, then folds the hits back into
    the same Dossier object before it's written out. The FINAL dossier a
    human/agent reads still has all four components; only the internal
    ordering differs from a literal step-1-before-step-2 reading, for a
    reason grounded in the tool's real constraints, not convenience.
    """
    objdiff_cli = suggest_coercion._find_objdiff_cli()
    if objdiff_cli is None:
        dossier.coercion_error = "objdiff-cli not found"
        return dossier
    try:
        found = suggest_coercion._find_object_files(func, region)
        if found is None:
            dossier.coercion_error = "no compiled .o found under build/<region>/"
            return dossier
        target_o, base_o = found
        data = suggest_coercion.run_objdiff(func, target_o, base_o, objdiff_cli)
        left, right, _match_pct = suggest_coercion.parse_objdiff_json(data)
        hits = suggest_coercion.suggest(left, right)
        dossier.coercion_hits = [
            {"wall_id": h.wall_id, "title": h.title, "confidence": h.confidence,
             "signature": h.signature, "recipe": h.recipe, "anchor": h.anchor,
             "notes": h.notes}
            for h in hits
        ]
    except Exception as exc:  # noqa: BLE001 — coercion hints are advisory;
        dossier.coercion_error = f"{type(exc).__name__}: {exc}"
    return dossier


# --------------------------------------------------------------------------- #
# Staging: place a candidate's source where ninja/fastmatch expect it
# --------------------------------------------------------------------------- #

def _reconfigure(region: str) -> None:
    subprocess.run(
        [sys.executable, "tools/configure.py", region],
        cwd=ROOT, capture_output=True, text=True, check=True,
    )


def _configured_region() -> str | None:
    """The region that build.ninja was last written for."""
    build = ROOT / "build.ninja"
    match = re.search(r"gx-spirit-caller_(\w+)\.sha1", _read(build)) if build.is_file() else None
    return match[1] if match else None


def _read(path: Path) -> str:
    return path.read_text(encoding="utf-8", errors="surrogateescape")


def _write(path: Path, text: str) -> None:
    """Write with LF on every platform; Windows line ends would leave a
    tracked file looking changed after it was put back."""
    with path.open("w", encoding="utf-8", errors="surrogateescape", newline="\n") as f:
        f.write(text)


def displace_sibling_s(s_path: Path) -> str | None:
    """Move an already-shipped .s file's content out of the way and
    return it (None if no .s file existed).

    brief 620: configure.py adds an unconditional ninja build rule for
    EVERY .c and EVERY .s file it finds under src/ — not just whichever
    one delinks.txt currently routes to. Writing a draft .c next to a
    still-present, still-matched .s for the same function produces a
    real `ninja: error: ... multiple rules generate build/.../X.o`, not
    a hypothetical edge case (hit on the very first real ov008 c-match
    attempt, all 3 smoke-test candidates). Every already-.c-converted
    function in this tree has zero sibling .s file (verified directly:
    `ls src/overlay008/*.c` vs. checking for a matching .s finds none)
    — so removing it is not a workaround, it's the established
    convention this tool needs to reproduce to compile-test a draft at
    all, not just to ship one.
    """
    if not s_path.is_file():
        return None
    content = _read(s_path)
    s_path.unlink()
    return content


def restore_sibling_s(s_path: Path, content: str | None) -> None:
    """Undo displace_sibling_s: put the .s file back verbatim if it was
    ever displaced (content is None otherwise — nothing to do)."""
    if content is not None:
        _write(s_path, content)


def stage_source(region: str, module: str, func: str, source_text: str, *,
                  reuse_existing: bool = False) -> tuple[Path, bool, str | None]:
    """Write `source_text` to the candidate's canonical src/ path.

    If `reuse_existing` and the path already holds real (presumably
    matched) source, it is left untouched and
    `previous_content=None, created=False` — the canary
    uses this so it never overwrites an already-shipped, git-tracked
    file. Otherwise the file is (over)written and configure.py is
    re-run if ninja didn't already know about this target (new file),
    per fastmatch.py's own documented requirement ("configure.py must
    be re-run whenever a new .c file is added to src/").

    Returns (path, created, previous_content). SAFETY: if the target
    path already held content (e.g. this run is re-attempting an
    ITERATE candidate whose prior draft is still on disk from an
    earlier `--keep-drafts` run, or a candidate was queued that
    shouldn't have been), that content is captured and returned so
    `unstage_source` can RESTORE it rather than just deleting the file
    — deleting would silently destroy whatever was there before this
    call, which is only ever safe when nothing was (an earlier,
    unconditional-delete version of this function had exactly this bug;
    caught by a test feeding a deliberately-wrong draft for an
    already-matched canary function and finding the real source
    unrestorable after cleanup).
    """
    path = src_path(region, module, func)
    if reuse_existing and path.is_file():
        return path, False, None
    previous_content = _read(path) if path.is_file() else None
    was_new = previous_content is None
    path.parent.mkdir(parents=True, exist_ok=True)
    _write(path, source_text)
    if was_new:
        _reconfigure(region)
    return path, True, previous_content


def unstage_source(path: Path, created: bool, previous_content: str | None, region: str) -> None:
    """Undo stage_source's write: restore `previous_content` if this call
    overwrote something, delete if it created a brand-new file, do
    nothing if stage_source never touched the path (reuse_existing)."""
    if not created:
        return
    if path.name.endswith(SECOND_TIER_SUFFIX):
        path.unlink(missing_ok=True)
        if previous_content is not None:
            _write(path.with_name(path.name.removesuffix(SECOND_TIER_SUFFIX) + ".c"), previous_content)
        _reconfigure(region)
    elif previous_content is not None:
        _write(path, previous_content)
    elif path.is_file():
        path.unlink()
        _reconfigure(region)


def draft_aside_path(c_path: Path) -> Path:
    """Rename target for a --keep-drafts draft that must coexist with a
    restored .s sibling of the same base name.

    Must NOT end in .c (or any suffix configure.py's src/ glob treats as
    a build source) -- displace_sibling_s's own docstring documents why:
    configure.py adds an unconditional ninja rule for EVERY .c and EVERY
    .s file it finds under src/, so a draft left at its canonical name
    alongside the restored .s reproduces the exact `ninja: error: ...
    multiple rules generate build/.../X.o` fatal that displace_sibling_s
    exists to prevent during the compile-test window -- just in the
    aftermath instead. Appending (not replacing) the suffix keeps the
    draft trivially findable next to where it would normally live."""
    return c_path.with_name(c_path.name + ".draft")


# --------------------------------------------------------------------------- #
# Compile + fastmatch (step 2) and classification (step 3)
# --------------------------------------------------------------------------- #

def compile_and_fastmatch(c_path: Path, region: str, func: str) -> dict:
    """One serialized compile+fastmatch call. Thin wrapper over
    fastmatch.match_one so cmatch_loop's own logic stays independent of
    fastmatch's exact return shape.

    The whole file is checked, not only `func`: status "incomplete" (never
    an accept) is a function that matches in a file that does not. Exit code
    3 is good enough here, because TemporaryGap takes the file out of
    delinks.txt while it is tested; the detail then says that the draft is
    not proven and what is open, and only the gate's SHA-1 build proves it."""
    result = fastmatch.match_one(c_path, region)
    if result["status"] != "ok":
        return {"status": result["status"], "match_percent": None,
                "detail": result.get("error", result["status"])}
    fn = next((f for f in result["functions"] if f["name"] == func), None)
    if fn is None:
        return {"status": "no_functions", "match_percent": None,
                "detail": f"{func} not found in compiled output"}
    if fn.get("match_percent") == 100.0 and fastmatch.verdict(result) not in (0, 3):
        others = [f"{part['name']}: {part.get('note') or part['match_percent']}"
                  for part in [*result["functions"], *result.get("data", ())]
                  if part.get("match_percent") != 100.0]
        return {"status": "incomplete", "match_percent": 100.0,
                "detail": "; ".join([*others, *result.get("layout", ())])}
    detail = fn.get("note", "")
    if fn.get("match_percent") == 100.0 and result.get("partial"):
        detail = "NOT PROVEN YET, only the gate's SHA-1 build proves it: " + "; ".join(result["partial"])
    return {"status": fn["status"], "match_percent": fn.get("match_percent"), "detail": detail}


def try_second_tier(c_path: Path, region: str, func: str, outcome: dict) -> tuple[Path, dict]:
    """Compile a staged source that is not exact on the default tier once more as `.sp1p2.c`.

    Returns the path and result to go on with: the second tier's if it is exact, else the first
    one's, with the file back under its default name. The file is renamed, not copied, because two
    sources of one stem produce the same object, which ninja refuses."""
    if outcome["match_percent"] is None or classify(
            outcome["match_percent"], outcome["status"], 0) == "accept":
        return c_path, outcome
    second = c_path.with_name(c_path.name.removesuffix(".c") + SECOND_TIER_SUFFIX)
    c_path.replace(second)
    exact = False
    try:
        _reconfigure(region)
        retry = compile_and_fastmatch(second, region, func)
        exact = classify(retry["match_percent"], retry["status"], 0) == "accept"
    finally:
        if not exact:
            second.replace(c_path)
            _reconfigure(region)
    return (second, retry) if exact else (c_path, outcome)


def classify(match_percent: float | None, fastmatch_status: str, attempts: int) -> str:
    """accept / iterate / park.

    100.0% (real word-for-word RESOLVED equality, fastmatch's default
    mode — Modes A/B included, not the wildcarded --unresolved path) is
    the ONLY accept condition; there is no partial-credit threshold.
    Anything else iterates until ATTEMPT_CAP (r7-10), then parks —
    covers a genuine low/partial match, a compile error, and the
    infra-error statuses ("no_functions", "not_in_gap") alike, since
    none of them are an accept and all are worth at most a bounded
    number of retries before giving up automatically.
    """
    if fastmatch_status == "ok" and match_percent is not None and match_percent >= 100.0:
        return "accept"
    return "iterate" if attempts < ATTEMPT_CAP else "park"


# --------------------------------------------------------------------------- #
# Persistence — the queue-state file
# --------------------------------------------------------------------------- #

def load_state(path: Path) -> dict:
    if not path.is_file():
        return {"version": 1, "candidates": {}}
    try:
        data = json.loads(path.read_text())
    except (OSError, json.JSONDecodeError):
        return {"version": 1, "candidates": {}}
    data.setdefault("version", 1)
    data.setdefault("candidates", {})
    return data


def save_state(path: Path, state: dict) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(state, indent=2) + "\n")


def s_routed_complete_tu(region: str, module: str, func: str) -> str | None:
    """If `func` is an already-matched-but-still-.s candidate (the c-match
    scenario brief 620 exists to drain: byte-identical, complete, just not
    yet readable C), return its TU's relative header path (e.g.
    'src/overlay008/func_ov008_X.s'). Returns None for a genuinely
    unmatched function — dsd's own gap object already covers those,
    brief 619's original design.

    This distinction matters because dsd only ever emits a `_dsd_gap@...`
    object for byte ranges NO TU header claims (confirmed in brief 619) —
    an already-.s-matched TU claims its range, so `m2c_feed.find_object`/
    `retrieve_fewshot` fail outright for every such candidate (confirmed
    in brief 620: EVERY one of ov008's 70 .s-matched candidates hit
    "dossier produced no compilable source" on a naive first pass, not a
    partial-match iterate — a much more fundamental gap than the brief
    619 canary's read-only TemporaryGap use suggested). `process_candidate`
    uses this to decide whether it needs a per-candidate TemporaryGap
    window around dossier-build + compile + fastmatch.
    """
    delinks_path = delinks_path_for_module(region, module)
    if not delinks_path.is_file():
        return None
    s_path = src_path(region, module, func, suffix=".s")
    # delinks.txt uses repository-relative POSIX paths on every host;
    # normalize the Path before comparing so the routed-TU check is
    # cross-platform.
    rel = s_path.relative_to(ROOT).as_posix()
    _sections, tus = progress.parse_delinks_file(delinks_path)
    for tu in tus:
        if tu.get("source") == rel and tu.get("status") == "complete":
            return rel
    return None


# --------------------------------------------------------------------------- #
# The loop itself
# --------------------------------------------------------------------------- #

def process_candidate(func: str, region: str, state: dict, *,
                       source_override: str | None = None,
                       keep_drafts: bool = False,
                       reuse_existing: bool = False,
                       fewshot_k: int = 3,
                       objdump: str = "arm-none-eabi-objdump") -> dict:
    """One full iteration for a single candidate: build the dossier,
    stage a source (source_override if given, else the dossier's m2c
    skeleton), compile+fastmatch it, classify, enrich the dossier with
    coercion hints if not accepted, update `state` in place. Returns the
    per-candidate result dict that also gets appended to the run report.
    """
    rec = state["candidates"].setdefault(func, {
        "region": region, "status": "pending", "attempts": 0, "history": [],
    })
    if rec["status"] in ("accepted", "parked"):
        return {"func": func, "region": region, "classification": rec["status"],
                "match_percent": rec.get("last_match_percent"),
                "skipped": True, "dossier": None}

    try:
        resolved = m2c_feed.resolve_symbol(region, func)
        module = resolved["module"]
    except Exception as exc:  # noqa: BLE001
        rec["attempts"] += 1
        rec["status"] = "iterate" if rec["attempts"] < ATTEMPT_CAP else "parked"
        rec["last_match_percent"] = None
        rec["history"].append({"attempt": rec["attempts"], "error": f"resolve_symbol: {exc}"})
        return {"func": func, "region": region, "classification": rec["status"],
                "match_percent": None, "detail": f"resolve_symbol failed: {exc}",
                "skipped": False, "dossier": None}

    # brief 620: an already-.s-matched candidate (the c-match/readable-C
    # scenario this brief exists to drain) has NO gap object -- its TU
    # already claims the range, so dossier-building needs the same
    # TemporaryGap trick brief 619's canary used, just for real
    # dossier+compile+fastmatch work, not a read-only reproduction check.
    # A genuinely still-unmatched candidate (brief 619's original design)
    # already has a real gap object and needs none of this.
    s_rel = s_routed_complete_tu(region, module, func)

    def _acquire_and_test() -> tuple[Dossier, dict, Path | None, bool, str | None]:
        dossier = build_dossier(region, func, module, k=fewshot_k, objdump=objdump)
        source_text = source_override if source_override is not None else dossier.m2c_skeleton
        if source_text is None:
            return dossier, {"status": "no_source", "match_percent": None,
                              "detail": f"no source to compile: {dossier.m2c_error}"}, None, False, None
        # Keep the dossier's raw m2c text available for the human, but compile
        # a mechanically scaffolded copy so placeholder types do not abort the
        # first fastmatch probe before it can produce useful feedback.
        if source_override is None:
            source_text = prepare_compile_source(source_text, dossier.struct_header_text)
        c_path, created, previous_content = stage_source(
            region, module, func, source_text, reuse_existing=reuse_existing)
        outcome = compile_and_fastmatch(c_path, region, func)
        if created:     # never rename a shipped file
            c_path, outcome = try_second_tier(c_path, region, func, outcome)
        return dossier, outcome, c_path, created, previous_content

    def _finish(dossier: Dossier, outcome: dict) -> dict | None:
        """Shared classify + state-update logic. Returns the early-return
        dict for a no-source outcome, or None if the caller should keep
        going (compute the normal accept/iterate/park result itself,
        since only the caller knows whether it's still inside a
        TemporaryGap window and can safely call enrich_with_coercion)."""
        if outcome["status"] == "no_source":
            rec["attempts"] += 1
            rec["status"] = "iterate" if rec["attempts"] < ATTEMPT_CAP else "parked"
            rec["last_match_percent"] = None
            rec["history"].append({"attempt": rec["attempts"], "error": outcome["detail"]})
            return {"func": func, "region": region, "classification": rec["status"],
                    "match_percent": None, "detail": "dossier produced no compilable source",
                    "skipped": False, "dossier": dossier}
        return None

    if s_rel is not None:
        delinks_path = delinks_path_for_module(region, module)
        s_path = ROOT / s_rel
        with TemporaryGap({delinks_path: [s_rel]}):
            s_backup = displace_sibling_s(s_path)
            try:
                dossier, outcome, c_path, created, previous_content = _acquire_and_test()
            except Exception:
                restore_sibling_s(s_path, s_backup)
                _reconfigure(region)
                raise
            early = _finish(dossier, outcome)
            if early is not None:
                restore_sibling_s(s_path, s_backup)
                _reconfigure(region)
                return early

            rec["attempts"] += 1
            classification = classify(outcome["match_percent"], outcome["status"], rec["attempts"])
            rec["status"] = "accepted" if classification == "accept" else (
                "parked" if classification == "park" else "iterate")
            rec["last_match_percent"] = outcome["match_percent"]
            rec["history"].append({
                "attempt": rec["attempts"], "fastmatch_status": outcome["status"],
                "match_percent": outcome["match_percent"], "classification": classification,
                "detail": outcome["detail"],
            })

            # Coercion hints need the gap object, which is only real
            # INSIDE this `with` block -- must run before it exits, unlike
            # the non-c-match branch below where the gap object (a real,
            # already-shipped one) persists regardless.
            if classification != "accept" and keep_drafts:
                dossier = enrich_with_coercion(dossier, c_path, region, func)

            keep_this_one = classification == "accept"
            if not keep_this_one:
                if not keep_drafts and c_path is not None:
                    unstage_source(c_path, created, previous_content, region)
                elif keep_drafts and c_path is not None and c_path.is_file():
                    # A draft kept at its CANONICAL name would collide
                    # with the .s sibling restored just below (both
                    # produce build/.../X.o -- see draft_aside_path's
                    # docstring). Move it aside first so it stays
                    # inspectable without recreating that fatal state.
                    c_path.replace(draft_aside_path(c_path))
                # Always restore the .s sibling for anything short of a
                # real accept -- an "iterate" draft kept on disk (--keep-
                # drafts) must NOT leave the function sourceless: the .s
                # goes back so the tree stays buildable/matching exactly
                # as it was found, with the (non-matching) draft .c
                # sitting alongside it (namespaced, see above) purely for
                # inspection. Only an ACCEPTED candidate gets to leave
                # the .s permanently removed, matching the project's own
                # established convention (verified: zero already-.c-
                # converted functions anywhere in this tree keep a
                # sibling .s).
                restore_sibling_s(s_path, s_backup)
                _reconfigure(region)
            # else (accepted): leave the .s removed and the winning draft
            # ON DISK -- delinks.txt is about to go back to .s-ROUTED TEXT
            # inside this `with` block's __exit__ (the file is gone, the
            # TU header string is not), which is exactly the state
            # batch_sha1.py needs: it finds the still-.s-routed header,
            # flips the TEXT to .c, and only THEN runs a real `ninja
            # sha1` -- by which point the routing and the on-disk files
            # agree again. process_candidate's caller (run_loop) reaches
            # invoke_batch_sha1() immediately after the whole sweep, so
            # this "routing says .s, file doesn't exist" window is
            # process-local and short-lived, not a persisted state; any
            # unrelated `ninja` invocation during that narrow window
            # would fail loudly (missing input), never silently.
    else:
        dossier, outcome, c_path, created, previous_content = _acquire_and_test()
        early = _finish(dossier, outcome)
        if early is not None:
            return early

        rec["attempts"] += 1
        classification = classify(outcome["match_percent"], outcome["status"], rec["attempts"])
        rec["status"] = "accepted" if classification == "accept" else (
            "parked" if classification == "park" else "iterate")
        rec["last_match_percent"] = outcome["match_percent"]
        rec["history"].append({
            "attempt": rec["attempts"], "fastmatch_status": outcome["status"],
            "match_percent": outcome["match_percent"], "classification": classification,
            "detail": outcome["detail"],
        })

        if classification != "accept" and keep_drafts:
            dossier = enrich_with_coercion(dossier, c_path, region, func)
        if not keep_drafts and c_path is not None:
            unstage_source(c_path, created, previous_content, region)

    return {"func": func, "region": region, "classification": classification,
            "match_percent": outcome["match_percent"], "detail": outcome["detail"],
            "skipped": False, "dossier": dossier}


def run_loop(func_names: list[str], region: str, *, state_path: Path,
             keep_drafts: bool = False, gate: bool = False, gate_dry_run: bool = True,
             source_overrides: dict[str, str] | None = None,
             reuse_existing: bool = False, fewshot_k: int = 3,
             objdump: str = "arm-none-eabi-objdump") -> dict:
    """Run the full pipeline over `func_names`, ONE compile+fastmatch at a
    time (serialized — no parallel wine calls). Step 4 (batch_sha1) only
    runs if `gate=True`; it is never automatic."""
    state = load_state(state_path)
    source_overrides = source_overrides or {}
    results = []
    for func in func_names:
        result = process_candidate(
            func, region, state,
            source_override=source_overrides.get(func),
            keep_drafts=keep_drafts, reuse_existing=reuse_existing,
            fewshot_k=fewshot_k, objdump=objdump,
        )
        results.append(result)
    save_state(state_path, state)

    accepts = [r["func"] for r in results if r["classification"] == "accept"
               or (r["skipped"] and r["classification"] == "accepted")]
    gate_report = None
    if gate and accepts:
        gate_report = invoke_batch_sha1(accepts, region, dry_run=gate_dry_run)

    return {"region": region, "results": results, "accepts": accepts,
            "gate_report": gate_report}


# --------------------------------------------------------------------------- #
# Step 4 — hand accepts to batch_sha1 (opt-in, never automatic)
# --------------------------------------------------------------------------- #

def invoke_batch_sha1(accepted_funcs: list[str], region: str, *, dry_run: bool = True) -> dict:
    """Hand accepted candidates to batch_sha1.py for the real gate.

    Only ever called when the caller explicitly asked for it (`--gate`);
    `run_loop`'s default is to never call this. batch_sha1.py itself
    never commits to git (confirmed by reading it) — dry_run additionally
    skips even the working-tree delinks.txt mutation + real `ninja sha1`,
    so a canary/demo run can prove the hand-off FORMAT is correct without
    any side effect at all.
    """
    c_paths = []
    for f in accepted_funcs:
        path = src_path(region, m2c_feed.resolve_symbol(region, f)["module"], f)
        second = path.with_name(f + SECOND_TIER_SUFFIX)
        c_paths.append(str((second if second.is_file() else path).relative_to(ROOT)))
    cmd = [sys.executable, "tools/batch_sha1.py", region, *c_paths, "--json"]
    if dry_run:
        cmd.append("--dry-run")
    proc = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
    try:
        payload = json.loads(proc.stdout)
    except json.JSONDecodeError:
        payload = {"raw_stdout": proc.stdout, "raw_stderr": proc.stderr}
    payload["returncode"] = proc.returncode
    payload["dry_run"] = dry_run
    return payload


# --------------------------------------------------------------------------- #
# CANARY — temporarily reproduce a gap object for an already-matched
# function, so fastmatch has something to compare against, then restore.
# --------------------------------------------------------------------------- #

def delinks_path_for_module(region: str, module: str) -> Path:
    """The config/<region>/arm9/[overlays/<module>/]delinks.txt a module's
    TU headers live in — mirrors progress.py's `_discover_module_delinks`
    (main -> arm9/delinks.txt; ovNNN -> arm9/overlays/ovNNN/delinks.txt)."""
    arm9 = ROOT / "config" / region / "arm9"
    if module == "main":
        return arm9 / "delinks.txt"
    if module in ("itcm", "dtcm"):
        return arm9 / module / "delinks.txt"
    return arm9 / "overlays" / module / "delinks.txt"


class TemporaryGap:
    """Context manager: removes each given TU block from its OWN module's
    delinks.txt (main and every overlay have a SEPARATE delinks.txt — a
    mixed-module candidate set touches more than one file) so `ninja
    delink` regenerates real _dsd_gap@ objects for them, then restores
    every file's ORIGINAL content on exit (success or exception) and
    re-runs `ninja delink` again to put the tree back exactly as found.

    Empirically required, not guessed: fastmatch/m2c_feed's gap-object
    discovery both need a _dsd_gap@ object to exist, and dsd only
    synthesizes one for byte ranges NOT claimed by any TU header at all
    -- removing just the `complete` marker (leaving the TU header + its
    .text range) does NOT produce a gap object (verified: still not
    found after a `complete`-only removal + ninja delink). Removing the
    whole TU block does (verified: `_dsd_gap@main_201.o` appeared,
    fastmatch reported 100.0% against the function's own unmodified,
    already-shipped source). This is the ONLY way to canary-test
    fastmatch against a KNOWN match without inventing a fake one.
    """

    def __init__(self, headers_by_path: dict[Path, list[str]]):
        """headers_by_path: {delinks_path: [tu_header_relpath, ...]} —
        the exact `<relpath>:` header line (no trailing colon) each
        candidate's TU block starts with, grouped by which delinks.txt
        file it lives in."""
        self.headers_by_path = headers_by_path
        self._backups: dict[Path, str] = {}

    def __enter__(self) -> TemporaryGap:
        # SAFETY (brief 620): Python never calls __exit__ if __enter__
        # itself raises -- an early version let a failing `ninja delink`
        # here (e.g. a stale build.ninja conflict from an unrelated
        # leftover file) leave every already-written delinks.txt
        # permanently stripped, uncommitted, with no automatic recovery.
        # Caught directly: a crashed run left two real delinks.txt files
        # (main's and ov002's) missing their canary functions' TU blocks
        # until manually `git checkout`-restored. Wrapped in try/except
        # so __enter__ restores everything it already wrote before
        # re-raising, exactly like __exit__ does on a later failure.
        # `ninja delink` splits the region that build.ninja was written for;
        # for another one the gap objects would silently never appear.
        regions = {path.relative_to(ROOT).parts[1] for path in self.headers_by_path
                   if path.is_relative_to(ROOT / "config")}
        if len(regions) == 1 and _configured_region() not in regions:
            _reconfigure(regions.pop())
        try:
            for path, headers in self.headers_by_path.items():
                backup = _read(path)
                self._backups[path] = backup
                text = backup
                for header in headers:
                    text = _strip_tu_block(text, header)
                _write(path, text)
            _run_ninja_delink()
        except Exception:
            for path, backup in self._backups.items():
                _write(path, backup)
            raise
        return self

    def __exit__(self, exc_type, exc, tb) -> None:
        for path, backup in self._backups.items():
            _write(path, backup)
        _run_ninja_delink()


def _strip_tu_block(text: str, header_relpath: str) -> str:
    """Remove the entire `<header_relpath>:\\n    ...\\n` TU block (header
    line through its last indented section line) from delinks.txt text.
    Raises ValueError if the header isn't found exactly once."""
    pattern = re.compile(
        rf"^{re.escape(header_relpath)}:\n(?:[ \t]+\S.*\n)*",
        re.MULTILINE,
    )
    matches = pattern.findall(text)
    if len(matches) != 1:
        raise ValueError(f"expected exactly 1 TU block for {header_relpath!r}, found {len(matches)}")
    return pattern.sub("", text, count=1)


def _run_ninja_delink() -> None:
    result = subprocess.run(["ninja", "delink"], cwd=ROOT, capture_output=True, text=True)
    if result.returncode != 0:
        raise RuntimeError(f"ninja delink failed:\n{result.stdout}\n{result.stderr}")


def run_canary(func_names: list[str], region: str, *, state_path: Path) -> dict:
    """Temporarily un-match `func_names`, run the full loop against their
    OWN real (unmodified) source as a source_override, confirm every one
    classifies 'accept' at 100.0%, then restore. Uses a throwaway state
    file path unless the caller overrides it, so a canary run never
    pollutes a real production queue's state. Candidates may span
    multiple modules (each with its own delinks.txt) in one call."""
    headers_by_path: dict[Path, list[str]] = {}
    source_overrides: dict[str, str] = {}

    for func in func_names:
        module = m2c_feed.resolve_symbol(region, func)["module"]
        c_path = src_path(region, module, func)
        # delinks.txt uses repository-relative POSIX paths on every host
        # (see s_routed_complete_tu's identical normalization above); a bare
        # str(Path.relative_to(ROOT)) emits backslashes on Windows and the
        # header lookup below silently never matches.
        rel = c_path.relative_to(ROOT).as_posix()
        delinks_path = delinks_path_for_module(region, module)
        if not delinks_path.is_file():
            raise ValueError(f"{func}: no delinks.txt at {delinks_path}")
        text = delinks_path.read_text()
        if f"{rel}:\n" not in text:
            raise ValueError(f"{func}: no TU header {rel!r} found in {delinks_path} "
                              "-- is this really an already-matched .c-sourced function?")
        if not c_path.is_file():
            raise ValueError(f"{func}: {c_path} does not exist on disk")
        headers_by_path.setdefault(delinks_path, []).append(rel)
        source_overrides[func] = c_path.read_text()

    with TemporaryGap(headers_by_path):
        report = run_loop(
            func_names, region, state_path=state_path,
            keep_drafts=False, gate=False,
            source_overrides=source_overrides, reuse_existing=True,
        )
    return report


# --------------------------------------------------------------------------- #
# CLI
# --------------------------------------------------------------------------- #

def _print_report(report: dict) -> None:
    print(f"cmatch_loop — region {report['region']}")
    for r in report["results"]:
        tag = "SKIP" if r["skipped"] else r["classification"].upper()
        pct = f"{r['match_percent']:.2f}%" if r["match_percent"] is not None else "n/a"
        print(f"  [{tag:>9}] {r['func']:<24} match={pct:>8}  {r.get('detail', '')}")
    print(f"  accepts: {len(report['accepts'])} -> {report['accepts']}")
    if report.get("gate_report") is not None:
        gr = report["gate_report"]
        print(f"  batch_sha1 (dry_run={gr.get('dry_run')}): "
              f"{json.dumps(gr, indent=2)}")


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--canary", action="store_true",
                     help="Canary mode: temporarily un-match the given "
                          "already-matched functions, prove fastmatch "
                          "reproduces their 100%% match, restore.")
    ap.add_argument("region", choices=["eur", "usa", "jpn"])
    ap.add_argument("funcs", nargs="*", help="Function names to process")
    ap.add_argument("--candidates-file", type=Path,
                     help="File with one function name per line, appended to funcs")
    ap.add_argument("--state", type=Path, default=DEFAULT_STATE_PATH,
                     help=f"Queue-state JSON path (default: {DEFAULT_STATE_PATH.relative_to(ROOT)})")
    ap.add_argument("--gate", action="store_true",
                     help="After the sweep, hand accepts to batch_sha1.py (opt-in; never automatic)")
    ap.add_argument("--gate-real", action="store_true",
                     help="With --gate, run batch_sha1.py for REAL (mutates delinks.txt, "
                          "runs a full ninja sha1). Without this, --gate uses --dry-run.")
    ap.add_argument("--keep-drafts", action="store_true",
                     help="Leave staged candidate .c files on disk instead of removing them")
    ap.add_argument("--source-overrides-dir", type=Path,
                     help="Directory of hand-authored <func>.c files (brief 620: "
                          "'iterate the iterate-class ones with judgment' needs a way "
                          "to feed an improved draft back through the same compile+"
                          "fastmatch+classify path, not just the raw, deterministic "
                          "m2c skeleton every plain re-run would regenerate "
                          "identically). A file present here for a queued candidate "
                          "wins over its dossier's m2c skeleton; candidates with no "
                          "matching file fall back to the m2c skeleton as usual.")
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args(argv)

    funcs = list(args.funcs)
    if args.candidates_file:
        funcs += [ln.strip() for ln in args.candidates_file.read_text().splitlines()
                  if ln.strip() and not ln.strip().startswith("#")]
    if not funcs:
        print("error: no candidate function names given", file=sys.stderr)
        return 2

    source_overrides = None
    if args.source_overrides_dir:
        source_overrides = {}
        for func in funcs:
            p = args.source_overrides_dir / f"{func}.c"
            if p.is_file():
                source_overrides[func] = p.read_text()

    if args.canary:
        report = run_canary(funcs, args.region, state_path=args.state)
    else:
        report = run_loop(funcs, args.region, state_path=args.state,
                           keep_drafts=args.keep_drafts, gate=args.gate,
                           gate_dry_run=not args.gate_real,
                           source_overrides=source_overrides)

    if args.json:
        print(json.dumps(report, default=lambda o: dataclasses.asdict(o) if dataclasses.is_dataclass(o) else str(o), indent=2))
    else:
        _print_report(report)

    if args.canary:
        ok = all(r["classification"] == "accept" for r in report["results"])
        return 0 if ok else 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
