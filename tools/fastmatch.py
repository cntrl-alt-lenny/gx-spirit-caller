#!/usr/bin/env python3
"""
fastmatch.py — per-TU match check without a full ROM rebuild.

Compiles one source file by running `ninja <that_unit.o>` — exactly one
compilation target, no ROM build, no link, no sha1 — then links that object in
memory at the original addresses and compares the result with the original.

What is compared
----------------

The original is what dsd took out of the ROM: the bytes in `extract/<region>`,
and the names, sizes and references in `config/<region>` (symbols.txt,
relocs.txt, delinks.txt). No delinked object is needed, so a file may have any
name and any number of functions, and a rename needs no new delink.

  - Each function goes to the address symbols.txt has for its name. Its
    references are filled in with the addresses of the symbols they name, as the
    linker does it (ARM and Thumb, `bl` and `blx`), and every byte is compared:
    a wrong constant, pool value, callee or offset is a DIFF.
  - Overlays share addresses, so a reference must also reach the module that
    relocs.txt names, its offset (`add:`) included. The right address in the
    wrong overlay is a DIFF.
  - Data the file owns (.data, .rodata, .ctor, .init) is compared the same way;
    .bss has no bytes, but its names must be where symbols.txt has them.
  - The sections must fill the file's delinks.txt ranges in the right order, and
    what other files use must be global and have its own name (LAYOUT). A draft
    goes by the entry of the file it replaces (X.c by X.s).

A reference that cannot be resolved (a name symbols.txt does not have, data
without a known place) is reported as UNRESOLVED and never counts as equal. A
reference with the right address but another spelling than the original's (a raw
number, `base + offset`) is OK here, as in the ROM, with a NOTE, because
`check_references.py` compares spellings. Where relocs.txt itself leaves the overlay
open (`overlays(0,2)`, `module:none`), it is a guess and never a plain OK.

The file is always compiled anew. What was compared but not completely is PARTLY
CHECKED, never OK: such a guess, a section a few bytes shorter than its range where
padding can fill the rest, a file without a delinks.txt entry, `--func` (one function
only), `--unresolved` (every relocated word ignored) and `--gap` (the older
comparison with an object you name). NEXT STEP says what is left to do.

Only the build of the ROM with its SHA-1 proves a file. What this tool cannot see: a
name that no longer exists but is used by a file that is not built yet, and a missing
alignment when the file before is not built yet or no C or .s file.

Prerequisites:
  - build.ninja configured for the target region:
        python tools/configure.py eur   # (or usa / jpn)
  - extract/<region>/ (any earlier build of the region makes it)
  - for --gap and --unresolved only: build/<region>/delinks/ and objdump

Usage:
    python tools/fastmatch.py eur src/main/func_02000e34.c
    python tools/fastmatch.py eur src/overlay002/func_ov002_022627ac.c
    python tools/fastmatch.py usa src/usa/main/func_0204bf44.c
    python tools/fastmatch.py eur src/main/f1.c src/main/f2.c
    python tools/fastmatch.py eur src/main/func_02000e34.c --func func_02000e34
    python tools/fastmatch.py eur src/main/func_02000e34.c --json
    python tools/fastmatch.py eur src/main/func_abc.c --gap build/eur/delinks/…
    python tools/fastmatch.py eur src/main/func_abc.c --unresolved

Exit codes:
    0  Everything queried matched 100%
    1  At least one DIFF, UNRESOLVED or LAYOUT fault
    2  Compile / build-graph error, or something that could not be checked
    3  Equal as far as it was compared, but not everything was (see above)
"""
from __future__ import annotations

import argparse
import glob
import json
import re
import struct
import subprocess
import sys
import tempfile
from dataclasses import dataclass, field
from functools import lru_cache
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

_KNOWN_REGIONS = ("eur", "usa", "jpn")


def _display_path(path: Path) -> str:
    """A ROOT-relative path string for display, or the absolute path if
    `path` isn't under ROOT at all -- e.g. a user-supplied `--gap` object
    outside the repo. `.relative_to(ROOT)` alone raises ValueError for
    that case; every other caller in this file only ever passes a path
    it derived itself (always under ROOT), so this is reserved for the
    one genuinely user-controlled path."""
    try:
        return str(path.relative_to(ROOT))
    except ValueError:
        return str(path)

# ---------------------------------------------------------------------------
# Import resolver from sibling tool (soft dependency — falls back gracefully)
# ---------------------------------------------------------------------------

# When run as `python tools/fastmatch.py`, Python adds tools/ to sys.path.
# Guard the import so fastmatch still works (in unresolved mode) if the
# sibling module is missing.
try:
    from objdiff_resolve_relocs import (  # type: ignore[import-not-found]
        resolve_elf_relocs as _rr_resolve_elf,
    )
    _HAS_RESOLVER = True
except ImportError:
    _HAS_RESOLVER = False

sys.path.insert(0, str(Path(__file__).resolve().parent))
from analyze_symbols import ModuleData, Symbol, load_all  # noqa: E402
from progress import parse_delinks_file  # noqa: E402
from routing_suffixes import ROUTING_SUFFIXES, split_routing_suffix  # noqa: E402

try:
    from get_platform import get_platform  # type: ignore[import-not-found]
except ImportError:
    get_platform = None  # type: ignore[assignment]


# ---------------------------------------------------------------------------
# objdump wrapper — clean error if binary is missing
# ---------------------------------------------------------------------------


def _resolve_objdump() -> str:
    """Prefer the project's own downloaded copy under
    tools/arm-none-eabi/bin (brief 369: download_tool.py arm-binutils),
    matching verify.py's/asm_escape.py's _binutil() convention -- native
    Windows CreateProcess needs an absolute path (no PATH lookup for a
    bare name unless the launching shell already exported one), and
    every other tool in this project's toolkit already resolves this
    way. Falls back to the bare name for a system-installed toolchain
    (Linux/macOS) if the download isn't present."""
    p = get_platform() if get_platform else None
    exe = p.exe if p is not None else ""
    cand = ROOT / "tools" / "arm-none-eabi" / "bin" / f"arm-none-eabi-objdump{exe}"
    return str(cand) if cand.exists() else "arm-none-eabi-objdump"


_OBJDUMP = _resolve_objdump()


class ObjdumpError(RuntimeError):
    """The objdump process could not produce a usable report."""


def _run_objdump(extra_args: list[str], obj: Path) -> str:
    """Run objdump and return non-empty stdout, or raise on launch failure."""
    cmd = [_OBJDUMP] + extra_args + [str(obj)]
    try:
        completed = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT)
    except OSError as exc:
        raise ObjdumpError(
            f"ERROR: '{_OBJDUMP}' failed to launch: {exc}\n"
            "  Run `ninja` once to download toolchain binaries, or:\n"
            "  python tools/download_tool.py"
        ) from exc
    stdout = completed.stdout or ""
    stderr = (completed.stderr or "").strip()
    if completed.returncode != 0:
        detail = stderr or stdout.strip() or f"exit code {completed.returncode}"
        raise ObjdumpError(
            f"ERROR: '{_OBJDUMP}' failed (exit code {completed.returncode}):\n{detail}"
        )
    if not stdout.strip():
        raise ObjdumpError(f"ERROR: '{_OBJDUMP}' ran but produced no output")
    return stdout


def _resolve_obj_bytes(path: Path) -> bytes:
    """An object with its relocations applied (`--gap`). It raises when that is not possible:
    going on without them would hide every wrong callee and pool value."""
    if not _HAS_RESOLVER:
        raise ObjdumpError("ERROR: objdiff_resolve_relocs not importable; only --unresolved can run")
    try:
        return _rr_resolve_elf(path.read_bytes())
    except Exception as exc:
        raise ObjdumpError(
            f"ERROR: relocations of {path.name} cannot be resolved ({exc}); "
            "run without --gap for the full comparison"
        ) from exc


# ---------------------------------------------------------------------------
# Tier detection (display only — actual compilation is handled by ninja)
# ---------------------------------------------------------------------------

def _tier_for(c_path: Path) -> str:
    """Infer which compiler tier ninja will use, based on the filename suffix."""
    name = str(c_path)
    if name.endswith(".legacy_sp3.c"):
        return "sp3"
    if name.endswith(".sp1p2.c"):
        return "2.0/sp1p2"
    if name.endswith(".legacy.c"):
        return "legacy"
    if name.endswith(".thumb.c"):
        return "thumb"
    return "2.0"


# ---------------------------------------------------------------------------
# Module detection (for gap-object discovery)
# ---------------------------------------------------------------------------

def _module_for(c_path: Path) -> str:
    """Derive the dsd module name from the source path.

    src/main/...            → 'main'
    src/overlay002/...      → 'overlay002'
    src/usa/main/...        → 'main'   (region prefix stripped)
    src/jpn/overlay002/...  → 'overlay002'
    """
    parts = c_path.parts
    for i, p in enumerate(parts):
        if p == "src" and i + 1 < len(parts):
            sub = parts[i + 1]
            if sub in _KNOWN_REGIONS and i + 2 < len(parts):
                return parts[i + 2]
            return sub
    return c_path.parent.name


# ---------------------------------------------------------------------------
# Ninja-based compilation
# ---------------------------------------------------------------------------

def ninja_target_path(c_path: Path, region: str) -> Path:
    """Return the ninja output .o path for this source file + region.

    Mirrors configure.py's add_mwcc_builds():
        src_obj_path = project.game_build / source_file
        outputs = str(src_obj_path.with_suffix(".o"))

    Examples:
        src/main/func_02000e34.c      → build/eur/src/main/func_02000e34.o
        src/main/func_X.legacy.c      → build/eur/src/main/func_X.legacy.o
        src/usa/main/func_X.c         → build/usa/src/usa/main/func_X.o
    """
    src_rel = c_path.relative_to(ROOT) if c_path.is_absolute() else c_path
    return ROOT / "build" / region / src_rel.with_suffix(".o")


_NOISE_LINE_RE = re.compile(
    r"^\s*(?:"
    r"\[mvk-info\]|"                                    # MoltenVK banners
    r"VK_[A-Za-z0-9_]+\s+v\d|"                            # Vulkan extension names
    r"The following \d+ Vulkan extensions|"
    r"(?:model|type|vendorID|deviceID|pipelineCacheUUID|"
    r"GPU memory (?:available|used))\s*:|"
    r"Metal Shading Language\b|"                          # no trailing ':' -- "... 3.2"
    r"supports the following GPU Features:|"
    r"GPU Family |Read-Write Texture Tier|"
    r"[0-9a-f]{4}:fixme:"                                 # wine fixme warnings
    r")"
)


def summarize_compile_error(combined: str, n: int | None = None) -> str:
    """A human-meaningful tail of a failed compile's combined stdout+
    stderr -- pulled out of ninja_compile_one so this is independently
    testable without a real subprocess.

    brief 620: the original behavior (`lines[:n]`, first n lines)
    reliably returned nothing but wine/MoltenVK GPU-capability startup
    noise on macOS -- confirmed directly, every one of 70 real ov008
    compile failures in one scale-validation sweep. Switching to
    `lines[-n:]` (last n) was a first fix but still insufficient on its
    own: wine/MoltenVK prints not one but TWO banners per invocation --
    a ~150-line "supported extensions" capability dump at startup, AND
    a second, shorter "Created VkInstance ... N extensions enabled"
    banner right before the app's own output -- so a fixed-size tail
    can still land entirely inside noise for some candidates while
    working for others, observed directly across the same 70-candidate
    sweep. This filters out every KNOWN noise line by pattern
    (`_NOISE_LINE_RE`: mvk-info banners, VK_* extension names, GPU
    capability fields, wine `fixme:` warnings) first, then takes the
    tail of whatever real content remains -- robust to however many
    banners wine happens to print, rather than to a specific count of
    lines. Falls back to the raw tail if filtering removes everything
    (should not happen for a genuine compile error, but must never
    surface a blank message when unfiltered output existed).
    """
    lines = combined.splitlines()
    if not lines:
        return "ninja returned non-zero"
    signal = [ln for ln in lines if not _NOISE_LINE_RE.match(ln)]
    if not signal:
        return "\n".join(lines[-n:]) if n is not None else "\n".join(lines)
    return "\n".join(signal[-n:]) if n is not None else "\n".join(signal)


# A .s has no routing-tier concept (a tier only selects which mwcc
# invocation compiles a .c); longest-suffix-first because each tier
# suffix also ends in plain ".c", so a bare ".c" strip tried first would
# leave "func_X.legacy" as the stem for a "func_X.legacy.c" input.
# Mirrors batch_sha1.py's _c_to_s_rel / _TIER_SUFFIXES exactly.
_TIER_SUFFIXES = (".legacy_sp3.c", ".legacy.c", ".sp1p2.c", ".thumb.c")

# Same regexes as batch_sha1.py's own stale-sibling self-heal, reused
# rather than re-derived: ninja's own fatal-configuration-error line
# (distinct by construction from a real compile error's output -- this
# prefix only appears when ninja refused to even start the build), and
# the specific "two source files target the same object" shape.
_NINJA_ERROR_RE = re.compile(r"^ninja: error:.*$", re.M)
_MULTIPLE_RULES_RE = re.compile(r"multiple rules generate (?P<path>\S+)")


def _sibling_s_path(c_path: Path) -> Path:
    """The plain `.s` path this `.c` candidate's own translation unit
    collides with if that `.s` is still on disk (still the active
    delinks.txt entry -- fastmatch never edits delinks.txt, so this is
    the common case for any candidate being test-compiled)."""
    name = c_path.name
    for suffix in _TIER_SUFFIXES:
        if name.endswith(suffix):
            return c_path.with_name(name[: -len(suffix)] + ".s")
    return c_path.with_suffix(".s")


def _ninja_config_error(output: str) -> str | None:
    """None if `output` shows no ninja-level fatal; otherwise the matched
    error line(s), joined."""
    hits = _NINJA_ERROR_RE.findall(output)
    return "\n".join(hits) if hits else None


def _displace_stale_sibling(s_path: Path) -> bytes | None:
    """Move s_path out of the way (delete, return its exact bytes so the
    caller can restore it byte-for-byte). None if there was nothing to
    displace. Uses read_bytes/write_bytes, not text, so line endings and
    encoding round-trip exactly (same reasoning as batch_sha1.py)."""
    if not s_path.is_file():
        return None
    data = s_path.read_bytes()
    s_path.unlink()
    return data


def _restore_stale_sibling(s_path: Path, data: bytes | None) -> None:
    """Undo _displace_stale_sibling. No-op if nothing was displaced --
    fastmatch must never leave delinks.txt's active .s entry missing,
    since (unlike batch_sha1) it never flips delinks.txt to compensate."""
    if data is not None:
        s_path.write_bytes(data)


def _find_stale_c_s_collisions(c_path: Path) -> list[Path]:
    """Scan c_path's own directory for every `.c` file with a still-
    present plain `.s` sibling -- the general shape of the "multiple
    rules generate" collision, not just c_path's own.

    q-fastmatch-selfheal-inflight: the original self-heal only matched
    a collision against the CURRENT candidate's own sibling, so it
    failed (naming the wrong file, no self-heal) whenever a DIFFERENT
    in-flight candidate's `.c`+`.s` pair was what ninja's parser hit
    first -- independently rediscovered by 4 of 5 worktree batches in
    cm-ov002-unknown-sweep-2 (#1372), all mid-draft on several
    candidates in the same module directory at once (exactly what a
    parallel sweep batch does). Scoped to c_path's own directory
    (not the whole src/ tree) so an unrelated stray pair elsewhere in
    the repo -- a different module, a different lane's in-progress
    work -- is never touched.
    """
    stale: list[Path] = []
    for sibling_c in sorted([*c_path.parent.glob("*.c"), *c_path.parent.glob("*.cpp")]):
        sibling_s = _sibling_s_path(sibling_c)
        if sibling_s.is_file():
            stale.append(sibling_s)
    return stale


def _reconfigure(region: str) -> tuple[int, str]:
    """Re-run configure.py for `region`. Returns (returncode, combined
    stdout+stderr)."""
    result = subprocess.run(
        [sys.executable, "tools/configure.py", region],
        cwd=ROOT, capture_output=True, text=True,
    )
    return result.returncode, (result.stdout or "") + (result.stderr or "")


def _build_sources(target: str) -> set[str]:
    """The files build.ninja makes `target` from; more than one when a .c lies beside its .s."""
    text = (ROOT / "build.ninja").read_text(encoding="utf-8").replace("$\n", "").replace("\\", "/")
    target = re.escape(target.replace("\\", "/"))
    return set(re.findall(rf"^build\s+{target}\s*:\s*\S+\s+(\S+)", text, re.M))


def _run_ninja_once(target: str) -> subprocess.CompletedProcess:
    return subprocess.run(
        ["ninja", target],
        capture_output=True, text=True, cwd=ROOT,
    )


def ninja_compile_one(out_o: Path, c_path: Path, region: str) -> tuple[bool, str]:
    """Run `ninja <out_o>` to compile exactly one translation unit.

    Returns (ok, error_message). On success ok=True and error_message is empty.
    Ninja reads the existing build.ninja; the caller must ensure
    `python tools/configure.py <region>` has been run at least once.

    Self-heals ninja-level (not compile-level) fatals of one specific
    shape: configure.py's auto-discovery adds a build rule for every .c
    AND every .s file it finds under src/, regardless of delinks.txt --
    so a candidate .c draft sitting beside its own still-`.s`-routed
    sibling makes ninja refuse to build ANYTHING with "multiple rules
    generate <output>.o". This is the SAME root cause batch_sha1.py's
    _displace_stale_sibling/_reconfigure already fixed for its own
    (multi-candidate, permanent-flip) use case (brief q-toolbugs-round2,
    #1351) -- ported here rather than reinvented. Adapted for fastmatch's
    read-only, single-file use: every displaced sibling is ALWAYS
    restored byte-for-byte afterward (success or failure), since
    fastmatch never touches delinks.txt and must leave the tree exactly
    as it found it.

    Heals EVERY stale .c/.s collision in c_path's own directory in one
    pass, not just one matching c_path's own sibling (q-fastmatch-
    selfheal-inflight): the original narrower check failed outright
    whenever a DIFFERENT in-flight candidate's pair was what ninja's
    parser hit first, which 4 of 5 worktree batches in cm-ov002-
    unknown-sweep-2 (#1372) independently hit while multiple candidates
    were mid-draft in the same module at once -- exactly what a
    parallel sweep batch does. Fixing every collision in the directory
    together (rather than reactively one at a time) also avoids one
    report's sharper finding: restoring a single sibling and
    reconfiguring can reintroduce the SAME fatal for whichever other
    candidate is still mid-draft at that moment.
    """
    target = str(out_o.relative_to(ROOT))
    source = c_path.relative_to(ROOT).as_posix() if c_path.is_absolute() else c_path.as_posix()

    def wrong_source() -> str:
        made_from = _build_sources(target)
        if not made_from or source in made_from:
            return ""       # ninja itself reports an unknown target or two rules for one
        return (f"build.ninja still makes '{target}' from {', '.join(sorted(made_from))}, not from this file.\n"
                f"  Run `python tools/configure.py {region}` first.")

    # The object must come from the file as it is on disk now. ninja goes by time stamps, and a file
    # that was moved or copied in with an old one would leave the previous object in place.
    try:
        if stale_rule := wrong_source():
            return False, stale_rule
        out_o.unlink(missing_ok=True)
    except OSError as exc:
        return False, f"cannot prepare a fresh compile of '{target}': {exc}"
    result = _run_ninja_once(target)

    if result.returncode != 0:
        combined = "\n".join(filter(None, [result.stderr.strip(), result.stdout.strip()]))
        config_error = _ninja_config_error(combined)
        m = _MULTIPLE_RULES_RE.search(config_error) if config_error else None

        stale: list[Path] = []
        if m is not None:
            hit_dir = m.group("path").replace("\\", "/").rsplit("/", 1)[0]
            target_dir = str(out_o.parent.relative_to(ROOT)).replace("\\", "/")
            # Only scan+heal when the reported collision is in the SAME
            # build-output directory as the candidate being compiled --
            # a hit reported for some other module can't be fixed by
            # touching files here, and treating it as in-scope would
            # displace unrelated siblings for no benefit (see the
            # directory-scoped docstring note above).
            if hit_dir == target_dir:
                stale = _find_stale_c_s_collisions(c_path)

        if stale:
            backups = [(s, _displace_stale_sibling(s)) for s in stale]
            try:
                reconf_rc, reconf_output = _reconfigure(region)
                if reconf_rc != 0:
                    return False, (
                        "ninja config error self-heal failed: "
                        f"`configure.py {region}` errored while retrying "
                        "after removing stale sibling(s) "
                        f"{', '.join(str(s.relative_to(ROOT)) for s in stale)}:\n"
                        f"{reconf_output}"
                    )
                if stale_rule := wrong_source():
                    return False, stale_rule
                result = _run_ninja_once(target)
            finally:
                for s_path, backup in backups:
                    _restore_stale_sibling(s_path, backup)
                if any(backup is not None for _, backup in backups):
                    # Best-effort: resync build.ninja with the restored
                    # .s file(s). A stale build.ninja here only affects
                    # whoever runs ninja next (they'd get a correct file
                    # anyway via their own configure.py/ninja
                    # invocation), so a failure here doesn't change
                    # fastmatch's own result.
                    _reconfigure(region)

    if result.returncode == 0:
        return (True, "") if out_o.is_file() else (False, f"ninja made no '{target}'")

    stderr = result.stderr.strip()
    stdout = result.stdout.strip()
    combined = "\n".join(filter(None, [stderr, stdout]))

    lowered = combined.lower()
    if (
        "no rule to make target" in lowered
        or "unknown target" in lowered
        or "unknown build file" in lowered
        or not (ROOT / "build.ninja").is_file()
    ):
        return False, (
            f"Target '{target}' not in build.ninja.\n"
            f"  Run `python tools/configure.py {region}` first.\n"
            f"  (it must be re-run for a new source file and after another region;\n"
            f"  src/ is EUR, and USA and JPN sources are in src/usa/ and src/jpn/)"
        )

    return False, summarize_compile_error(combined)


# ---------------------------------------------------------------------------
# Gap object discovery
# ---------------------------------------------------------------------------

def find_gap_from_objdiff(out_o: Path) -> Path | None:
    """Look up the delinked target .o for this compiled .o via objdiff.json.

    Handles .resolved.o sidecars written by objdiff_resolve_relocs.py by
    stripping them back to the underlying .o path before comparing.
    """
    objdiff_json = ROOT / "objdiff.json"
    if not objdiff_json.is_file():
        return None
    try:
        data = json.loads(objdiff_json.read_text(encoding="utf-8"))
    except Exception:
        return None

    out_rel = str(out_o.relative_to(ROOT)).replace("\\", "/")

    for unit in data.get("units", []):
        base_rel = unit.get("base_path", "").replace("\\", "/")
        if base_rel.endswith(".resolved.o"):
            base_rel = base_rel[: -len(".resolved.o")] + ".o"
        if base_rel != out_rel:
            continue
        target_rel = unit.get("target_path", "")
        if not target_rel:
            continue
        if target_rel.endswith(".resolved.o"):
            target_rel = target_rel[: -len(".resolved.o")] + ".o"
        target_path = (
            ROOT / target_rel.replace("/", "\\")
            if "\\" in target_rel
            else ROOT / target_rel
        )
        if target_path.is_file():
            return target_path
    return None


def find_gap_by_glob(func: str, module: str, region: str) -> Path | None:
    """Fallback: glob build/<region>/delinks/**/_dsd_gap@<module>_*.o and
    confirm the candidate contains `func` in its symbol table.

    dsd only emits a `_dsd_gap@` object for a genuinely-unassigned region
    (bytes with no delinks.txt entry of their own yet) -- it NEVER emits
    one for a function that already has its own individual delinks.txt
    entry, which is the common case for a whole-function-ship `.s`
    candidate. This glob reliably finds nothing for that case; callers
    needing it should fall back to find_gap_by_delinked_object.
    """
    pattern = str(ROOT / f"build/{region}/delinks" / "**" / f"_dsd_gap@{module}_*.o")
    candidates = sorted(glob.glob(pattern, recursive=True))
    if not candidates:
        pattern_any = str(ROOT / f"build/{region}/delinks" / "**" / "_dsd_gap@*.o")
        candidates = sorted(glob.glob(pattern_any, recursive=True))

    for obj in candidates:
        out = _run_objdump(["-t"], Path(obj))
        if re.search(
            rf"\bF\b.+\.text\s+[0-9a-f]+\s+{re.escape(func)}$", out, re.M
        ):
            return Path(obj)
    return None


def find_gap_by_delinked_object(c_path: Path, func: str, region: str) -> Path | None:
    """Fallback: look up the per-function delinked reference object directly.

    Every delinks.txt entry (whether still `.s` or already converted to
    `.c`) gets its own reference object at
    build/<region>/delinks/<same-dir-as-source>/<name-with-suffix-swapped>.o
    -- confirmed on disk (brief q-fastmatch-sweep-friction): an unconverted
    candidate `src/overlay002/func_ov002_021aa4a0.s` has its reference at
    `build/eur/delinks/src/overlay002/func_ov002_021aa4a0.o`, no tier
    suffix, because dsd names it after the CURRENT (still-`.s`) source
    path, not the function name in isolation. This is the path
    find_gap_by_glob's `_dsd_gap@` search can never reach: individually
    carved candidates always have this entry, never a `_dsd_gap@` blob.
    """
    src_rel = c_path.relative_to(ROOT) if c_path.is_absolute() else c_path
    delinks_dir = ROOT / "build" / region / "delinks" / src_rel.parent
    candidate = delinks_dir / f"{func}.o"
    if candidate.is_file():
        return candidate
    # Tier-suffixed fallback (e.g. "<func>.legacy.o"), in case the
    # delinks.txt entry was already converted to a suffixed .c tier.
    if delinks_dir.is_dir():
        matches = sorted(delinks_dir.glob(f"{func}.*.o"))
        if matches:
            return matches[0]
    return None


# ---------------------------------------------------------------------------
# Word comparison
# ---------------------------------------------------------------------------

_HDR   = re.compile(r"^([0-9a-f]+) <(\S+)>:")
# A sized function in the `objdump -t` table: address, seven flag columns with
# F (function) in the last, section, size, name.
_SIZED = re.compile(r"^([0-9a-f]{8}) .{6}F \.text\s+([0-9a-f]{8})\s+(?:\.hidden\s+)?(\S+)$")
# Thumb instructions disassemble as 4 hex digits (2 bytes), ARM ones and
# literal-pool `.word` entries as 8 (4 bytes) -- try 8 FIRST so a pool word
# inside an otherwise-Thumb function isn't mis-split into two 4-digit halves.
#
# This is the same fix verify.py:69 already carries (brief 683). It was never
# ported here, so fastmatch kept the 8-digit-only pattern: for a Thumb-mode
# function it matched NOTHING, both word lists came back empty, and
# match_percent's `total == 0` branch reported a false 100.0%. 119 `.thumb.c`
# TUs are in-tree, so this silently "verified" every Thumb candidate it was
# ever pointed at.
_INSN  = re.compile(r"^\s+([0-9a-f]+):\s+([0-9a-f]{8}|[0-9a-f]{4})\s")
_RELOC = re.compile(r"^\s+([0-9a-f]+):\s+R_ARM")


def _objdump_text(obj: Path) -> str:
    return _run_objdump(["-t", "-d", "-r", "--architecture=armv5te"], obj)


def _parse_words(text: str, func: str) -> list[tuple[str, bool]]:
    """Extract (word_hex, is_reloc) pairs for `func`, spanning .L_ sublabels.

    dsd delink splits each function at internal labels (.L_xxxxxxxx for
    default-blocks, switch tails, const pools). Spanning these continuations
    ensures whole-function matches read as 100% instead of a false near-miss.
    A named label (`kind:label` in symbols.txt) is spanned too, when the symbol
    table in `text` gives the function a size that reaches past it.

    After resolve_elf_relocs(), is_reloc is False for every word (reloc
    sections are stripped), so match_percent() never wildcards — the
    resolved values are compared exactly.
    """
    words: list[list] = []
    relocs: set[int] = set()
    capturing = False
    start = end = 0
    sizes: dict[str, int] = {}
    for line in text.splitlines():
        ms = _SIZED.match(line)
        if ms:
            sizes[ms.group(3)] = int(ms.group(2), 16)
            continue
        m = _HDR.match(line)
        if m:
            addr, name = int(m.group(1), 16), m.group(2)
            if name == func:
                capturing = True
                start, end = addr, addr + sizes.get(func, 0)
                words, relocs = [], set()
                continue
            if capturing and name.startswith(".L"):
                continue    # internal sublabel — keep spanning
            if capturing and start < addr < end:
                continue    # named label inside the function's own size
            if capturing:
                break       # next real function
            continue
        if not capturing:
            continue
        mi = _INSN.match(line)
        if mi:
            words.append([int(mi.group(1), 16), mi.group(2)])
            continue
        mr = _RELOC.match(line)
        if mr:
            relocs.add(int(mr.group(1), 16))
    return [(w, off in relocs) for off, w in words]


def _strip_pool(words: list[tuple[str, bool]]) -> list[tuple[str, bool]]:
    """Drop trailing const-pool words (reloc'd or zero) before comparing.

    In unresolved mode: pool words on the gap side are zero + reloc'd →
    stripped; this prevents spurious length-mismatch diffs.

    In resolved mode: pool words have been patched to actual addresses
    (non-zero, non-reloc'd) → NOT stripped, so they participate in the
    comparison and catch Mode-A mismatches.
    """
    out = list(words)
    while out and (out[-1][1] or out[-1][0] == "00000000"):
        out.pop()
    return out


def match_percent(
    mine: list[tuple[str, bool]],
    orig: list[tuple[str, bool]],
) -> tuple[float, list[tuple[int, str, str]]]:
    """Return (match_pct, diffs). Reloc'd words on either side are wildcards.

    In resolved mode, is_reloc is always False, so the wildcard branch
    never triggers — every word (including pool entries and BL targets)
    is compared exactly. This is the key to catching Modes A and B.
    """
    m2, o2 = _strip_pool(mine), _strip_pool(orig)
    total = max(len(m2), len(o2))
    if total == 0:
        # FAIL CLOSED. Zero words on BOTH sides never means "a perfect match of
        # nothing" -- every real function has at least one instruction, so this
        # can only mean the disassembly was not parsed (wrong instruction-width
        # regex, an empty/!.text object, or the wrong symbol name). Returning
        # 100.0 here is what turned the Thumb regex bug above into a silent
        # false PASS on every Thumb candidate. Report 0.0 with an explanatory
        # synthetic diff so the caller's existing `pct < 100.0` mismatch path
        # fires and the reason is visible, rather than inventing a match.
        return 0.0, [(0, "NO-INSTRUCTIONS-PARSED", "NO-INSTRUCTIONS-PARSED")]
    diffs: list[tuple[int, str, str]] = []
    for i in range(total):
        mw = m2[i] if i < len(m2) else None
        ow = o2[i] if i < len(o2) else None
        if mw and ow and (mw[1] or ow[1]):
            continue    # reloc'd — wildcard (only active in --unresolved mode)
        a = mw[0] if mw else "MISSING"
        b = ow[0] if ow else "MISSING"
        if a != b:
            diffs.append((i, a, b))
    matched = total - len(diffs)
    return matched / total * 100.0, diffs


# ---------------------------------------------------------------------------
# Symbol inspection
# ---------------------------------------------------------------------------

def list_funcs_in_obj(obj: Path) -> list[str]:
    """Return the list of function names in obj's .text section."""
    out = _run_objdump(["-t"], obj)
    result: list[str] = []
    for line in out.splitlines():
        m = re.search(r"\bF\b.+\.text\s+[0-9a-f]+\s+(\S+)$", line)
        if m:
            result.append(m.group(1))
    return result


# ---------------------------------------------------------------------------
# The original: config/<region> and extract/<region>
# ---------------------------------------------------------------------------

class CannotCheck(RuntimeError):
    """The comparison has no verdict: an input is missing or not understood."""


Names = dict[str, Symbol]
NamesAt = dict[tuple[str, int], list[str]]              # module, address


@lru_cache(maxsize=3)
def _load_config(root: Path, region: str) -> tuple[dict[str, ModuleData], Names, NamesAt]:
    modules = load_all(root / "config" / region)
    names: Names = {}
    names_at: NamesAt = {}
    for module in modules.values():
        for symbol in module.symbols:
            names.setdefault(symbol.name, symbol)
            names_at.setdefault((symbol.module, symbol.addr), []).append(symbol.name)
    return modules, names, names_at


@lru_cache(maxsize=32)
def _load_image(root: Path, region: str, module: str) -> tuple[int, bytes]:
    """The load address and the bytes of one module of the original."""
    extract = root / "extract" / region
    try:
        if module.startswith("ov"):
            text = (extract / "arm9_overlays/overlays.yaml").read_text(encoding="utf-8")
            text = text[re.search(rf"- id: {int(module[2:])}\n", text).end():]
            image = extract / "arm9_overlays" / f"{module}.bin"
        else:
            image = extract / "arm9" / f"{'arm9' if module == 'main' else module}.bin"
            text = image.with_suffix(".yaml").read_text(encoding="utf-8")
        return int(re.search(r"base_address: (\d+)", text)[1]), image.read_bytes()
    except (OSError, AttributeError, TypeError) as exc:
        raise CannotCheck(f"no original of {module} in {_display_path(extract)} ({exc}); "
                          "configure and build the region once") from exc


@lru_cache(maxsize=3)
def _linker_values(root: Path, region: str) -> dict[tuple[str, int], str]:
    """(module, address) -> name, where relocs.txt says that the linker itself supplies the value."""
    found = {}
    for path in (root / "config" / region).rglob("relocs.txt"):
        module = _module_of(path)
        rows = re.findall(r"^from:0x([0-9a-f]+) kind:link_time_const\((\w+)\)", path.read_text(encoding="utf-8"), re.M)
        found.update({(module, int(at, 16)): name for at, name in rows})
    return found


Ranges = dict[str, tuple[int, int]]                     # section -> start, end


def _delinks_entry(root: Path, region: str, source: str) -> tuple[str, str, dict[str, Ranges]] | None:
    """The module, the listed name and all units of the delinks.txt that lists this source file.
    A draft goes by the entry of the file it is to replace: X.c by X.s or X.legacy.c."""
    stem = split_routing_suffix(source.rpartition(".")[0])[0]
    tiers = "|".join(map(re.escape, ROUTING_SUFFIXES))
    entry = re.compile(rf"^({re.escape(stem)}(?:{tiers})?\.(?:c|cpp|s)):", re.M)
    for path in sorted((root / "config" / region).rglob("delinks.txt")):
        listed = entry.findall(path.read_text(encoding="utf-8"))
        if listed:
            units = {unit["source"]: {name: (start, end) for name, start, end in unit["sections"]}
                     for unit in parse_delinks_file(path)[1]}
            return _module_of(path), source if source in listed else listed[0], units
    return None


def _module_of(path: Path) -> str:
    return "main" if path.parent.name == "arm9" else path.parent.name


def _units_of(root: Path, region: str, module: str) -> dict[str, Ranges]:
    for path in (root / "config" / region).rglob("delinks.txt"):
        if _module_of(path) == module:
            return {unit["source"]: {name: (start, end) for name, start, end in unit["sections"]}
                    for unit in parse_delinks_file(path)[1]}
    return {}


def _overlays(module: str) -> list[str]:
    """The modules a relocs.txt line may mean; dsd writes `overlays(0,2)` where it could not tell."""
    if module.startswith("overlays("):
        return [f"ov{int(n):03d}" for n in re.findall(r"\d+", module)]
    return [module]


@lru_cache(maxsize=3)
def _references(root: Path, region: str) -> dict[tuple[str, int], list[tuple[str, int]]]:
    """(module, address) -> every place of the original that refers to it."""
    found: dict[tuple[str, int], list[tuple[str, int]]] = {}
    for module in _load_config(root, region)[0].values():
        for ref in module.relocs:
            for target in _overlays(ref.dest_module):
                found.setdefault((target, ref.dest_addr & ~1), []).append((module.name, ref.src_addr))
    return found


# ---------------------------------------------------------------------------
# The compiled object
# ---------------------------------------------------------------------------

_ABS32, _PC24, _THM_CALL = 2, 1, 10


@dataclass
class _Section:
    name: str
    align: int
    size: int
    data: bytes                         # b"" for .bss
    relocs: list[tuple[int, int, int, int]] = field(default_factory=list)  # offset, type, symbol, addend
    address: int | None = None          # where the original has it


@dataclass
class _ElfSymbol:
    name: str
    value: int
    kind: int                           # STT_*
    is_global: bool
    section: int                        # section index, 0 when undefined


def _read_object(path: Path) -> tuple[dict[int, _Section], list[_ElfSymbol]]:
    """The loaded sections, by index, and the symbols of a 32-bit little-endian ELF object."""
    buf = path.read_bytes()
    if buf[:6] != b"\x7fELF\x01\x01":
        raise CannotCheck(f"{path.name} is not a 32-bit little-endian ELF object")
    table, = struct.unpack_from("<I", buf, 0x20)
    entry, count, names_at = struct.unpack_from("<HHH", buf, 0x2E)
    headers = [struct.unpack_from("<10I", buf, table + i * entry) for i in range(count)]

    def text(strings: int, at: int) -> str:
        start = headers[strings][4] + at
        return buf[start:buf.index(b"\0", start)].decode("latin1")

    sections: dict[int, _Section] = {}
    symbols: list[_ElfSymbol] = []
    for i, (name, kind, flags, _addr, at, size, link, _info, align, _entry) in enumerate(headers):
        if flags & 2 and size:          # SHF_ALLOC
            sections[i] = _Section(text(names_at, name), max(align, 1), size, b"" if kind == 8 else buf[at:at + size])
        elif kind == 2:                 # SHT_SYMTAB
            for off in range(at, at + size, 16):
                st_name, value, _size, info, _other, index = struct.unpack_from("<IIIBBH", buf, off)
                symbols.append(_ElfSymbol(text(link, st_name), value, info & 15, info >> 4 != 0, index))
    for _name, kind, _flags, _addr, at, size, _link, target, _align, _entry in headers:
        if target not in sections or not size or kind not in (4, 9):
            continue
        if kind == 9:
            raise CannotCheck(f"{path.name} has relocations without addends, which mwcc never writes")
        for off in range(at, at + size, 12):
            where, info, addend = struct.unpack_from("<IIi", buf, off)
            if info & 0xFF:             # R_ARM_NONE
                sections[target].relocs.append((where, info & 0xFF, info >> 8, addend))
    return sections, symbols


def _link_word(word: bytes, kind: int, at: int, to: int, addend: int, thumb: bool) -> bytes | None:
    """The four bytes the linker writes at `at` for a reference to `to`; None if it cannot be written
    without a veneer. `thumb`: the target is Thumb code."""
    if kind == _ABS32:
        return struct.pack("<I", (to + addend | thumb) & 0xFFFFFFFF)
    if kind == _PC24:
        value, = struct.unpack("<I", word)
        way = to + addend - at
        if way % (2 if thumb else 4) or not -(1 << 25) <= way < 1 << 25 or (thumb and value >> 24 != 0xEB):
            return None
        top = 0xFA | (way >> 1 & 1) if thumb else value >> 24
        return struct.pack("<I", top << 24 | way >> 2 & 0xFFFFFF)
    if kind == _THM_CALL:
        way = to + addend - (at if thumb else at & ~3)
        if way % (2 if thumb else 4) or not -(1 << 22) <= way < 1 << 22:
            return None
        return struct.pack("<HH", 0xF000 | way >> 12 & 0x7FF, (0xF800 if thumb else 0xE800) | way >> 1 & 0x7FF)
    return None


def _signed(offset: int) -> str:
    return f"{'-' if offset < 0 else '+'}0x{abs(offset):x}" if offset else ""


_SETTLE_OVERLAY = ("show from the code which overlay is meant (who loads it, who calls), correct that line of relocs.txt, "
                   "then build the ROM and check its SHA-1")


class _Comparison:
    """One compiled object, linked at the original addresses, beside the original."""

    def __init__(self, root: Path, region: str, source: str, obj: Path) -> None:
        self.root, self.region = root, region
        self.modules, self.names, self.names_at = _load_config(root, region)
        self.linker_values = _linker_values(root, region)
        self.sections, self.symbols = _read_object(obj)
        self.layout: list[str] = []     # faults in where the sections lie
        self.open: list[str] = []       # what the original's files cannot settle
        self.next: dict[str, None] = {}         # what to do about it, each step once
        self.ranges: Ranges = {}
        entry = _delinks_entry(root, region, source)
        self.registered = entry is not None
        if entry:
            self.module, self.listed, self.units = entry
            self.ranges = self.units[self.listed]
        else:
            named = (self.names[s.name].module for s in self.symbols
                     if s.section in self.sections and s.name in self.names)
            self.module, self.listed = next(named, ""), ""
            self.units = _units_of(root, region, self.module)
        if self.module not in self.modules:
            raise CannotCheck("no delinks.txt entry, and symbols.txt has none of the names the file defines")
        self.base, self.image = _load_image(root, region, self.module)
        self.original_refs = {r.src_addr: r for r in self.modules[self.module].relocs}
        self._place(self.ranges)
        self._check_symbols()
        self._check_names()

    def _place(self, ranges: Ranges) -> None:
        """Give each section its original address: from the names it defines and, for a file in
        delinks.txt, from its place in the ranges there. Both must agree."""
        used = {self.symbols[r[2]].section for s in self.sections.values() for r in s.relocs}
        ends: dict[str, int] = {}
        moved: set[str] = set()
        for index, section in self.sections.items():
            offset = -(-ends.get(section.name, 0) // section.align) * section.align
            ends[section.name] = offset + section.size
            found = {}
            for s in self.symbols:
                known = self.names.get(s.name) if s.section == index and s.name else None
                if known and known.module == self.module:
                    found[known.addr - (s.value & ~1 if s.kind == 2 else s.value)] = s.name
            if len(found) > 1:
                self.layout.append(f"{section.name}: {' and '.join(found.values())} do not lie as in the original")
                continue
            section.address = next(iter(found), None)
            if section.name in ranges:
                place = ranges[section.name][0] + offset
                if section.address is None:
                    section.address = place
                elif section.address != place and section.name not in moved:
                    moved.add(section.name)
                    self.layout.append(f"{section.name}: {found[section.address]} would land at 0x{place:08x}, "
                                       f"the original has it at 0x{section.address:08x}")
            if section.address is not None and section.address % section.align:
                self.layout.append(f"{section.name} at 0x{section.address:08x} is not aligned to {section.align}")
            # The linker leaves an unused constant out, but its name would still clash with the real one.
            unused = section.name == ".rodata" and index not in used and not any(
                s.section == index and s.is_global and s.name in self.names for s in self.symbols)
            if section.name in ranges or unused or (section.name == ".text" and not self.registered):
                continue
            owner = next((unit for unit, own in self.units.items() if section.address is not None
                          and any(a <= section.address < b for a, b in own.values())), "")
            self.layout.append(f"{section.name} (0x{section.size:x} bytes) is not in the file's delinks.txt entry"
                               + (f", which gives it to {owner}" if owner else "") + "; is an `extern` missing?")
        for name, (start, end) in ranges.items():
            size = ends.get(name, 0)
            if size != end - start and not self._padding_fills(name, start + size, end):
                self.layout.append(f"{name} has 0x{size:x} bytes, delinks.txt gives it 0x{end - start:x}")
            elif any(self._original(start + size, end - start - size)) and name != ".bss":
                self.layout.append(f"{name}: the last {end - start - size} bytes of the original are missing")
            elif size != end - start:
                self.open.append(f"{name} is {end - start - size} bytes shorter than its delinks.txt range; the "
                                 "linker's padding fills that, or an object is too small")
                self.next["check the size of the last object of that section, then build the ROM and check its SHA-1"] = None
            before = self._neighbour(name, start, 1) if name != ".text" and size else None
            if before:
                first, last = before[0][name], sum(s.size for s in before[1] if s.name == name)
                align = max([2 if self.module == "main" else 4,
                             *(s.align for s in self.sections.values() if s.name == name)])
                if last < first[1] - first[0] and -(-(first[0] + last) // align) * align != start:
                    self.layout.append(f"{name}: the file before ends at 0x{first[0] + last:08x}, and an alignment of "
                                       f"{align} does not bring this one to 0x{start:08x}")

    def _padding_fills(self, name: str, address: int, end: int) -> bool:
        """Does what follows start at `end` although this section stops at `address`? That is so when
        the linker aligns it: by the script (2 in main, else 4) or by what the next object needs."""
        if name == ".text" or not address < end:
            return False
        modules = parse_delinks_file(self._delinks_path())[0]
        if end in (b for n, _a, b in modules if n == name):
            align = 32 if name == ".bss" else 4         # the end of the module's section
        else:
            after = self._neighbour(name, end, 0)       # none: dsd's object for bytes that no file has yet
            needs = next((s.align for s in after[1] if s.name == name), 1) if after else 1
            align = max(needs, 2 if self.module == "main" else 4)
        return -(-address // align) * align == end

    def _neighbour(self, name: str, at: int, side: int) -> tuple[Ranges, list[_Section]] | None:
        """The file whose part of the section starts (side 0) or ends (side 1) at `at`, if it can be built."""
        for unit, own in self.units.items():
            if unit == self.listed or name not in own or own[name][side] != at or own[name][0] == own[name][1]:
                continue
            built, source = ninja_target_path(Path(unit), self.region), self.root / unit
            if not built.is_file() or source.is_file() and source.stat().st_mtime > built.stat().st_mtime:
                _run_ninja_once(str(built.relative_to(ROOT)))
            if built.is_file():
                return own, list(_read_object(built)[0].values())
        return None

    def _check_names(self) -> None:
        """A name of the original in the file's ranges that the file does not define, but another file uses:
        two objects were written as one, say. The bytes are right and the link stops."""
        mine = {s.name for s in self.symbols if s.section in self.sections}
        there = {self.names[name].addr for name in mine if name in self.names}
        for symbol in self.modules[self.module].symbols:
            # A second name of a place that has one (data_X_alias) may stand at the end of the file before.
            if symbol.name in mine or symbol.addr in there or not any(a <= symbol.addr < b for a, b in self.ranges.values()):
                continue
            for module, at in _references(self.root, self.region).get((self.module, symbol.addr), []):
                units = self.units if module == self.module else _units_of(self.root, self.region, module)
                user = next((u for u, own in units.items() if any(a <= at < b for a, b in own.values())), None)
                if user in (None, self.listed):
                    continue
                built = ninja_target_path(Path(user), self.region)
                if built.is_file() and any(s.name == symbol.name and not s.section for s in _read_object(built)[1]):
                    self.layout.append(f"{symbol.name} (0x{symbol.addr:08x}) is not defined any more, but {user} uses it")
                    break

    def _delinks_path(self) -> Path:
        paths = (self.root / "config" / self.region).rglob("delinks.txt")
        return next(path for path in paths if _module_of(path) == self.module)

    def _check_symbols(self) -> None:
        """Can the rest of the game link to what the file defines? The bytes do not show it."""
        for symbol in self.symbols:
            section = self.sections.get(symbol.section)
            if section is None or section.address is None or symbol.kind not in (0, 1, 2) or not symbol.name \
                    or symbol.name.startswith("$"):
                continue
            address = section.address + (symbol.value & ~1 if symbol.kind == 2 else symbol.value)
            here = self.names_at.get((self.module, address), [])
            if symbol.is_global:
                known = self.names.get(symbol.name)
                if known and (known.module, known.addr) != (self.module, address):
                    self.layout.append(f"{section.name}: defines {symbol.name} at 0x{address:08x}, "
                                       f"symbols.txt has it in {known.module} at 0x{known.addr:08x}")
                elif not known and here and symbol.kind != 2:   # a function says so with its verdict
                    self.layout.append(f"{section.name}: symbols.txt calls {symbol.name} {here[0]}")
            elif here:
                users = _references(self.root, self.region).get((self.module, address), [])
                user = next((u for u in users if not self._is_own(*u)), None)
                if user:
                    self.layout.append(f"{section.name}: {symbol.name} is static, but {user[0]} "
                                       f"refers to it at 0x{user[1]:08x}")

    def _is_own(self, module: str, address: int) -> bool:
        spans = list(self.ranges.values()) or [(s.address, s.address + s.size) for s in self.sections.values()
                                               if s.address is not None]
        return module == self.module and any(a <= address < b for a, b in spans)

    def _original(self, address: int, size: int) -> bytes:
        return self.image[address - self.base:address - self.base + size] if address >= self.base else b""

    def _target(self, symbol: _ElfSymbol) -> tuple[str, int, bool] | None:
        """Module, address and Thumb mode of what a relocation names, or None."""
        known = self.names.get(symbol.name)
        if symbol.section == 0:
            return (known.module, known.addr, known.is_function and known.mode == "thumb") if known else None
        section = self.sections.get(symbol.section)
        if section is None or section.address is None:
            return None
        thumb = symbol.kind == 2 and bool(symbol.value & 1 or (known and known.mode == "thumb"))
        return self.module, section.address + (symbol.value & ~1 if symbol.kind == 2 else symbol.value), thumb

    def compare(self, section: _Section, start: int, end: int, size: int, unit: int) -> dict:
        """Compare section[start:end] with the `size` bytes the original has there, `unit` bytes at a time."""
        assert section.address is not None
        address = section.address + start
        if size < end - start < size + 4 and not any(section.data[start + size:end]):
            size = end - start          # the padding to the next function: compared like the rest
        mine = bytearray(section.data)
        wrong: dict[int, str] = {}      # offset -> why this reference is wrong although bytes may agree
        unresolved: list[str] = []
        notes: list[str] = []
        referenced = set()
        for at, kind, index, addend in section.relocs:
            if not start <= at < end:
                continue
            symbol, where = self.symbols[index], f"+0x{at - start:x}"
            name = symbol.name or self.sections[symbol.section].name
            referenced.add(section.address + at)
            if (kind, addend, symbol.section) == (_ABS32, 0, 0) and \
                    self.linker_values.get((self.module, section.address + at)) == name:
                mine[at:at + 4] = self._original(section.address + at, 4)       # the same name in both
                continue
            target = self._target(symbol)
            word = target and _link_word(bytes(mine[at:at + 4]), kind, section.address + at,
                                         target[1], addend, target[2])
            if not word:
                if target:
                    why = f"relocation type {kind} cannot reach 0x{target[1]:08x}"
                elif symbol.section == 0:
                    why = "symbols.txt has no such name"
                else:
                    why = "its place in the original is not known"
                unresolved.append(f"{where} {name}: {why}")
                wrong[at] = f"?{name}"
                continue
            mine[at:at + 4] = word
            original = self.original_refs.get(section.address + at)
            if original is None:
                notes.append(f"{where} names {name}, the original has a plain number")
                continue
            modules = _overlays(original.dest_module)
            module = modules[0]                 # what dsd takes for the name, and so the project
            if module == "none":
                self.open.append(f"{where} {name}: relocs.txt does not say in which overlay it is")
                self.next[_SETTLE_OVERLAY] = None
            elif target[0] != module and target[0] in modules:
                wrong[at] = f"{target[0]}:{name}"
                unresolved.append(f"{where} {name}: relocs.txt does not say which of {', '.join(modules)} is meant, "
                                  f"and the project takes {module}; if {target[0]} is right, correct relocs.txt")
                continue
            elif target[0] != module:
                wrong[at] = f"{target[0]}:{name}"
                notes.insert(0, f"{where} {name} is in {target[0]}, the original refers to {module}")
                continue
            elif len(modules) > 1:
                self.open.append(f"{where} {name}: a guess, relocs.txt leaves open which of {', '.join(modules)} is meant")
                self.next[_SETTLE_OVERLAY] = None
            offset = addend if kind == _ABS32 else 0
            meant = original.dest_addr + original.offset
            if (target[1] + offset) & ~1 != meant & ~1 and word == self._original(section.address + at, 4):
                wrong[at] = f"!{name}"          # the bytes agree, so the line is wrong
                notes.insert(0, f"{where} {name}{_signed(offset)} is what the original's bytes say, "
                                f"but relocs.txt says 0x{meant:08x}")
                continue
            spelled = {n for a in {original.dest_addr, original.dest_addr & ~1}
                       for n in self.names_at.get((module, a), ())}
            if symbol.section == 0 and spelled and (name not in spelled or offset != original.offset):
                notes.append(f"{where} {name}{_signed(offset)} "
                             f"is {min(spelled, key=len)}{_signed(original.offset)} in the original")
        for at in range(address, address + min(size, end - start)):
            if at in self.original_refs and at not in referenced:
                notes.append(f"+0x{at - address:x} is a plain number, the original has a reference")
        ours, theirs = bytes(mine[start:end]), self._original(address, size)
        if len(theirs) != size:
            raise CannotCheck(f"0x{address:08x} is outside the original {self.module}")
        bad = {i // unit: text for at, text in wrong.items() for i in range(at - start, at - start + 4)}
        total = -(-max(len(ours), len(theirs)) // unit)

        def word_at(data: bytes, i: int) -> str:
            return data[i * unit:(i + 1) * unit][::-1].hex() or "MISSING"

        diffs = [(i, bad.get(i) or word_at(ours, i), word_at(theirs, i)) for i in range(total)
                 if i in bad or word_at(ours, i) != word_at(theirs, i)]
        percent = (total - len(diffs)) / total * 100.0 if total else 0.0
        return {
            "status": "ok",
            "match_percent": 100.0 if total and not diffs else min(round(percent, 2), 99.99),
            "mine_words": -(-len(ours) // unit),
            "orig_words": -(-len(theirs) // unit),
            "diff_count": len(diffs) or int(not total),
            "gap_obj": f"{self.module}:0x{address:08x}",
            "diffs_sample": diffs[:8],
            "unresolved": unresolved,
            "notes": notes,
        }

    def functions(self) -> list[tuple[_ElfSymbol, _Section, int, int]]:
        """Every function of .text with its section and its extent there, up to the next function."""
        out = []
        for index, section in self.sections.items():
            if section.name != ".text":
                continue
            if not any(s.section == index and s.kind == 2 and s.name[:1] != "$" for s in self.symbols):
                raise CannotCheck("its .text names no function; a .s file with code is proved by the build of the ROM")
            inside = sorted((s for s in self.symbols if s.section == index and s.kind == 2
                             and not re.fullmatch(r"\$[atd]", s.name)), key=lambda s: s.value & ~1)
            starts = [s.value & ~1 for s in inside]
            if any(section.data[:starts[0] if starts else None]):
                self.layout.append(f".text: 0x{(starts or [section.size])[0]:x} bytes before the first function")
            out += [(s, section, a, b) for s, a, b in zip(inside, starts, [*starts[1:], section.size], strict=True)]
        return out

    def check_function(self, symbol: _ElfSymbol, section: _Section, start: int, end: int) -> dict:
        address = None if section.address is None else section.address + start
        there = next((s for s in self.modules[self.module].symbols if s.is_function and s.addr == address
                      and (s.name == symbol.name or symbol.name not in self.names)), None)
        if there is None or not there.size:
            return {"name": symbol.name, "status": "not_in_gap", "match_percent": None,
                    "note": f"no function of this name in {self.module}'s symbols.txt"}
        unit = 2 if there.mode == "thumb" else 4
        result = {"name": symbol.name, **self.compare(section, start, end, there.size, unit)}
        if there.name != symbol.name and symbol.is_global:      # others could not link to it
            result["unresolved"].insert(0, f"symbols.txt calls this function {there.name}")
            result["match_percent"] = min(result["match_percent"], 99.99)
        return result

    def check_data(self) -> list[dict]:
        """The other sections with bytes that the file owns."""
        out = []
        for section in self.sections.values():
            if section.name != ".text" and section.data and section.address is not None:
                out.append({"name": section.name, **self.compare(section, 0, section.size, section.size, 4)})
        if ".bss" in self.ranges and not any(fault.startswith(".bss") for fault in self.layout):
            start, end = self.ranges[".bss"]            # no bytes: its size and names were compared
            words = (end - start + 3) // 4
            out.append({"name": ".bss", "status": "ok", "match_percent": 100.0, "mine_words": words,
                        "orig_words": words, "diff_count": 0, "gap_obj": f"{self.module}:0x{start:08x}",
                        "diffs_sample": [], "unresolved": [], "notes": []})
        return out


def compare_with_original(c_path: Path, region: str, out_o: Path, func: str | None) -> dict:
    """The result fields of the full comparison: functions, data, layout, notes."""
    source = (c_path.relative_to(ROOT) if c_path.is_absolute() else c_path).as_posix()
    work = _Comparison(ROOT, region, source, out_o)
    functions = [work.check_function(*f) for f in work.functions() if func in (None, f[0].name)]
    if func and not functions:
        functions = [{"name": func, "status": "not_in_gap", "match_percent": None,
                      "note": "the compiled object has no such function"}]
    data = [] if func else work.check_data()
    notes, partial = [], list(work.open)
    if func:
        partial.append(f"only {func}: not the other functions, the data, the sizes and what others link to")
        work.next["run it again without --func"] = None
    elif not work.registered:
        partial.append("delinks.txt has no entry for the file: not the size and order of its sections")
        work.next[f"add the file to {work._delinks_path().relative_to(ROOT).as_posix()}, run `python tools/configure.py {region}` "
                  "and check it again"] = None
    elif work.listed != source:
        notes = [f"delinks.txt still lists {work.listed}; checked against that entry"]
    return {"functions": functions, "data": data, "layout": [] if func else work.layout, "notes": notes,
            "partial": partial, "next": list(work.next) if partial else []}


# ---------------------------------------------------------------------------
# High-level per-file entry point
# ---------------------------------------------------------------------------

def match_one(
    c_path: Path,
    region: str,
    *,
    func: str | None = None,
    gap_override: Path | None = None,
    unresolved: bool = False,
) -> dict:
    """Compile c_path via ninja and compare against its gap object.

    By default the object is linked at the original addresses and compared
    with the original's bytes and references (`compare_with_original`).
    `gap_override` compares with that object instead, and unresolved=True
    ignores every relocated word.
    """
    result: dict = {
        "file": str(c_path),
        "region": region,
        "tier": _tier_for(c_path),
        "functions": [],
        "status": "ok",
        "resolved": False,  # updated below once resolution is attempted
    }

    # --- Step 1: compile via ninja ---
    out_o = ninja_target_path(c_path, region)
    ok, err = ninja_compile_one(out_o, c_path, region)
    if not ok:
        result["status"] = "compile_error"
        result["error"] = err
        return result

    if not unresolved and not gap_override:
        try:
            result.update(compare_with_original(c_path, region, out_o, func), resolved=True)
        except (CannotCheck, OSError, struct.error, IndexError, ValueError) as exc:
            result["status"] = "cannot_check"
            result["error"] = f"{type(exc).__name__}: {exc}"
            return result
        if not result["functions"] and not result["data"] and not result["layout"]:
            result["status"] = "no_functions"
        return result

    result["partial"] = ["the callees, pool values and overlays were ignored" if unresolved else
                         f"compared with {_display_path(gap_override)}: not the overlays, the data and the sizes"]
    result["next"] = ["run it again without --gap and --unresolved"]

    # --- Step 2: list functions ---
    try:
        funcs_in_obj = list_funcs_in_obj(out_o)
    except ObjdumpError as exc:
        result["status"] = "objdump_error"
        result["error"] = str(exc)
        return result
    if not funcs_in_obj:
        result["status"] = "no_functions"
        return result

    targets = [func] if func else funcs_in_obj
    module = _module_for(c_path)

    # --- Step 3: resolve, then compare ---
    # Use a temp dir so resolved sidecars don't pollute build/.
    with tempfile.TemporaryDirectory(prefix="fastmatch_") as _tmpdir:
        tmp = Path(_tmpdir)

        # Resolve compiled .o (once; shared across all functions in the TU).
        resolved_out_o = out_o
        use_resolved = not unresolved
        result["resolved"] = use_resolved
        try:
            if use_resolved:
                resolved_out_o = tmp / "mine.resolved.o"
                resolved_out_o.write_bytes(_resolve_obj_bytes(out_o))
            my_dump = _objdump_text(resolved_out_o)
        except ObjdumpError as exc:
            result["status"] = "objdump_error"
            result["error"] = str(exc)
            return result

        for fn_idx, fn in enumerate(targets):
            mine = _parse_words(my_dump, fn)

            # Find gap .o for this function.
            if gap_override:
                current_gap: Path | None = gap_override
            else:
                current_gap = find_gap_from_objdiff(out_o)
                if current_gap is None:
                    current_gap = find_gap_by_delinked_object(c_path, fn, region)
                if current_gap is None:
                    current_gap = find_gap_by_glob(fn, module, region)

            if current_gap is None:
                result["functions"].append({
                    "name": fn,
                    "status": "not_in_gap",
                    "match_percent": None,
                    "note": "gap object not found",
                })
                continue

            # Resolve gap .o (per-function, different gap files).
            resolved_gap = current_gap
            try:
                if use_resolved:
                    resolved_gap = tmp / f"gap_{fn_idx}.resolved.o"
                    resolved_gap.write_bytes(_resolve_obj_bytes(current_gap))
                orig_dump = _objdump_text(resolved_gap)
            except ObjdumpError as exc:
                result["status"] = "objdump_error"
                result["error"] = str(exc)
                result["functions"] = []
                return result
            orig = _parse_words(orig_dump, fn)
            pct, diffs = match_percent(mine, orig)
            m2, o2 = _strip_pool(mine), _strip_pool(orig)

            result["functions"].append({
                "name": fn,
                "status": "ok",
                "match_percent": min(round(pct, 2), 99.99) if diffs else pct,
                "mine_words": len(m2),
                "orig_words": len(o2),
                "diff_count": len(diffs),
                "gap_obj": _display_path(current_gap),
                "compiled_obj": str(out_o.relative_to(ROOT)),
                "diffs_sample": [(i, a, b) for i, a, b in diffs[:8]],
            })

    return result


def verdict(result: dict) -> int:
    """The exit code for one result of match_one. Only 0 means that the whole file is right."""
    if result["status"] != "ok":
        return 2
    parts = [*result["functions"], *result.get("data", ())]
    if not parts and not result.get("layout") or any(part["status"] != "ok" for part in parts):
        return 2                        # nothing was compared
    if result.get("layout") or any(part["match_percent"] < 100.0 for part in parts):
        return 1
    return 3 if result.get("partial") else 0


# ---------------------------------------------------------------------------
# CLI
# ---------------------------------------------------------------------------

def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(
        description=(
            "Per-TU fast match check — `ninja <unit.o>`, linked in memory at the "
            "original addresses and compared with the original's bytes and "
            "references: code, pool values, callees and owned data."
        ),
        formatter_class=argparse.RawDescriptionHelpFormatter,
        epilog="Exit codes: 0=all 100%, 1=DIFF/UNRESOLVED/LAYOUT, 2=could not be checked, "
               "3=equal, but not everything was checked",
    )
    ap.add_argument(
        "region",
        choices=["eur", "usa", "jpn"],
        help="Region (must match the region configure.py was last run with)",
    )
    ap.add_argument(
        "cfiles",
        nargs="+",
        metavar="cfile",
        help="Source .c/.cpp path(s) to compile and check",
    )
    ap.add_argument(
        "--func",
        help="Check only this function name (default: all functions in the .o)",
    )
    ap.add_argument(
        "--gap",
        type=Path,
        default=None,
        help="Compare with this object instead of the original (weaker: no layout, no data)",
    )
    ap.add_argument(
        "--unresolved",
        action="store_true",
        help=(
            "Use raw/wildcarded comparison (old behaviour, faster but blind "
            "to wrong pool values and wrong callees)"
        ),
    )
    ap.add_argument(
        "--json",
        action="store_true",
        help="Print machine-readable JSON instead of plain text",
    )
    ap.add_argument(
        "--verbose",
        action="store_true",
        help="Show first 8 differing words for non-100%% matches",
    )
    args = ap.parse_args(argv)

    if not (ROOT / "build.ninja").is_file():
        print(
            f"ERROR: build.ninja not found in {ROOT}\n"
            f"  Run `python tools/configure.py {args.region}` first.",
            file=sys.stderr,
        )
        return 2

    all_results: list[dict] = []
    exit_code = 0

    for cfile_str in args.cfiles:
        c_path = Path(cfile_str)
        if not c_path.is_absolute():
            c_path = ROOT / c_path
        if not c_path.is_file():
            print(f"ERROR: not found: {cfile_str}", file=sys.stderr)
            exit_code = 2
            all_results.append({
                "file": cfile_str,
                "region": args.region,
                "status": "file_not_found",
                "functions": [],
                "resolved": False,
            })
            continue

        r = match_one(
            c_path,
            args.region,
            func=args.func,
            gap_override=args.gap,
            unresolved=args.unresolved,
        )
        all_results.append(r)

        r["exit_code"] = verdict(r)
        exit_code = max(exit_code, r["exit_code"], key=(0, 3, 1, 2).index)

    if args.json:
        print(json.dumps(all_results, indent=2))
        return exit_code

    # Human-readable output
    for r in all_results:
        label = Path(r["file"]).name
        tag = f"[{r['region']}]"
        mode = "resolved" if r.get("resolved") else "unresolved"

        if r["status"] == "file_not_found":
            print(f"{tag} {label}: FILE NOT FOUND")
            continue
        if r["status"] == "compile_error":
            err = r.get("error", "")
            print(f"{tag} {label}: COMPILE ERROR")
            if err:
                for line in err.splitlines():
                    print(f"  {line}")
            continue
        if r["status"] in ("objdump_error", "cannot_check"):
            err = r.get("error", "")
            print(f"{tag} {label}: {'OBJDUMP ERROR' if r['status'] == 'objdump_error' else 'NOT CHECKED'}")
            if err:
                for line in err.splitlines():
                    print(f"  {line}")
            continue
        if r["status"] == "no_functions":
            print(f"{tag} {label}: WARNING — nothing to compare: no functions or data bytes in the compiled .o")
            continue

        tier_used = r.get("tier", "?")
        for fn_r in [*r["functions"], *r.get("data", ())]:
            fn = fn_r["name"]
            if fn_r["status"] == "not_in_gap":
                note = fn_r.get("note", "")
                print(f"{tag} {fn} ({label}, cc={tier_used}): NOT CHECKED (NOT-IN-GAP) — {note}")
                continue
            pct = fn_r["match_percent"]
            mine_w = fn_r["mine_words"]
            orig_w = fn_r["orig_words"]
            ndiff = fn_r["diff_count"]
            gap_rel = fn_r.get("gap_obj", "?")
            if pct == 100.0:
                equal = "EQUAL, BUT SEE LAYOUT" if r.get("layout") else "PARTLY CHECKED" if r.get("partial") else "OK"
                print(
                    f"{tag} {fn} ({label}, cc={tier_used}): "
                    f"100.0%  {equal}  ({mode}, {mine_w} words, gap={gap_rel})"
                )
            else:
                size_note = (
                    f"{mine_w}w mine vs {orig_w}w orig"
                    if mine_w != orig_w
                    else f"{mine_w} words"
                )
                print(
                    f"{tag} {fn} ({label}, cc={tier_used}): "
                    f"{min(pct, 99.9):.1f}%  {'UNRESOLVED' if fn_r.get('unresolved') else 'DIFF'}  "
                    f"({mode}, {ndiff} diff{'s' if ndiff != 1 else ''}, {size_note}, "
                    f"gap={gap_rel})"
                )
                if args.verbose:
                    for i, a, b in fn_r.get("diffs_sample", []):
                        print(f"    word[{i:3d}]  mine={a}  orig={b}")
            for text in fn_r.get("unresolved", ()):
                print(f"    UNRESOLVED {text}")
            notes = fn_r.get("notes", [])
            shown = notes if args.verbose else notes[:3]
            for text in shown:
                print(f"    NOTE {text}")
            if len(notes) > len(shown):
                print(f"    NOTE and {len(notes) - len(shown)} more (--verbose)")
        for text in r.get("layout", ()):
            print(f"{tag} {label}: LAYOUT {text}")
        for text in r.get("notes", ()):
            print(f"{tag} {label}: NOTE {text}")
        for text in r.get("partial", ()):
            print(f"{tag} {label}: NOT FULLY CHECKED: {text}")
        for text in r.get("next", ()):
            print(f"{tag} {label}: NEXT STEP: {text}")

    return exit_code


if __name__ == "__main__":
    sys.exit(main())
