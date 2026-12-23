#!/usr/bin/env python3
"""Record one successfully-shipped C-match attempt in attempts.tsv.

cm-ledger-park-bias (2026-08-17): `park_one.py` is the only recorder in
regular use, and it always writes `result=parked` -- ships only ever reach
the ledger when a lane adds them by hand, which mostly doesn't happen (0
shipped rows across 5 of the last 8 main-tier-sweep/unknown-sweep rounds).
This is the ship-side counterpart, reusing the SAME validated append path
`park_one.py` uses (`_validate_ledger` / `audit_event`) so a shipped row
can never violate the schema `validate_attempts.py` checks.

Unlike `park_one.py`, this tool performs NO file or delinks.txt mutation --
run it AFTER the normal ship flow (write the `.c`, flip delinks.txt via
hand-edit or `batch_sha1.py`, confirm via gate) once `c_path` is already
the delinks.txt TU's active entry. `text_size` is read from that now-active
entry directly (not the old `.s` header, which no longer exists post-flip).

The tier is the one the file name selects (`.legacy.c`, `.legacy_sp3.c`,
`.sp1p2.c`, `.thumb.c`, or `default` for a plain `.c`), because that suffix is what picks
the compiler. `--tier` is only a cross-check: a value that contradicts the
file name is refused. A `.cpp` file always compiles in the default tier.

A file that holds several functions gets one row per function: symbols.txt
says where each one starts inside the entry's `.text`, the same split
`validate_attempts.py` checks the sizes against.

Usage:
    python tools/record_shipped.py src/main/func_02012345.c [--region eur]
        [--brief cm-main-wall-filtered-sweep-1-batch1 --shape ... ]
"""
from __future__ import annotations

import argparse
import bisect
import re
import sys
from pathlib import Path

from batch_sha1 import ROOT, _is_already_applied
from park_one import _ATTEMPTS_REL, _ledger_identity, _record_attempt, _validate_ledger
from parsers import parse_delinks_file
from routing_suffixes import split_routing_suffix
from validate_attempts import _function_starts


def _tier_from_path(c_rel: str) -> str:
    """The compiler tier the file name routes to, as the ledger spells it."""
    if c_rel.endswith(".cpp"):
        return "default"  # configure.py has no routed C++ rule
    _stem, suffix = split_routing_suffix(c_rel.removesuffix(".c"))
    return suffix.removeprefix(".") or "default"


def _text_size_active(delinks_path: Path, c_rel: str) -> str:
    """Read the now-active TU's committed `.text` byte span."""
    try:
        lines = delinks_path.read_text(encoding="utf-8").splitlines()
    except OSError:
        return "unknown"
    for i, line in enumerate(lines):
        if line != f"{c_rel}:":
            continue
        for child in lines[i + 1:]:
            if child and not child[0].isspace():
                break
            match = re.search(
                r"\.text start:0x([0-9a-fA-F]+) end:0x([0-9a-fA-F]+)", child,
            )
            if match:
                return str(int(match.group(2), 16) - int(match.group(1), 16))
        break
    return "unknown"


def _functions_active(delinks_path: Path, c_rel: str) -> list[tuple[str, str]] | None:
    """(address, size) of each function in the now-active TU's `.text`, or
    None when it holds no more than one and the TU's own span is the size."""
    starts = _function_starts(delinks_path.with_name("symbols.txt"))
    _sections, tus = parse_delinks_file(delinks_path)
    functions: list[tuple[str, str]] = []
    for tu in tus:
        if tu["source"] != c_rel:
            continue
        for name, begin, end in tu["sections"]:
            if name != ".text":
                continue
            inside = starts[
                bisect.bisect_left(starts, begin):bisect.bisect_left(starts, end)
            ]
            functions += [
                (f"0x{first:08x}", str(after - first))
                for first, after in zip(inside, inside[1:] + [end], strict=False)
            ]
        break
    return functions if len(functions) > 1 else None


def record_shipped(
    c_rel: str,
    region: str,
    *,
    tier: str | None = None,
    shape: str = "unknown",
    match_pct: str = "100",
    brief: str = "unknown",
    attempts: int | str = "",
) -> int:
    routed_tier = _tier_from_path(c_rel)
    if tier is not None and tier != routed_tier:
        print(
            f"ERROR: --tier {tier} contradicts {c_rel}, whose name selects "
            f"the {routed_tier} tier.",
            file=sys.stderr,
        )
        return 1
    delinks_path = _is_already_applied(c_rel, region)
    if delinks_path is None:
        print(
            f"ERROR: {c_rel} is not the active delinks.txt entry for region "
            f"{region} -- ship the delinks.txt flip first (batch_sha1.py or "
            "a hand-edit), then record.",
            file=sys.stderr,
        )
        return 1
    try:
        _ledger_identity(c_rel)
    except ValueError as exc:
        print(f"ERROR: {exc}", file=sys.stderr)
        return 1
    try:
        _validate_ledger(ROOT / _ATTEMPTS_REL)
    except (OSError, ValueError) as exc:
        print(f"ERROR: attempts ledger preflight failed: {exc}", file=sys.stderr)
        return 1

    _record_attempt(
        c_rel,
        text_size=_text_size_active(delinks_path, c_rel),
        functions=_functions_active(delinks_path, c_rel),
        tier=routed_tier,
        shape=shape,
        match_pct=match_pct,
        park_class="n/a",
        brief=brief,
        result="shipped",
        attempts=attempts,
    )
    return 0


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("c_path", help="Path to the shipped .c or .cpp file (relative to repo root, or absolute)")
    parser.add_argument("--region", default="eur", choices=("eur", "usa", "jpn"))
    parser.add_argument(
        "--tier", default=None,
        help="Optional cross-check; the file suffix decides the tier",
    )
    parser.add_argument("--shape", default="unknown")
    parser.add_argument("--match-pct", default="100")
    parser.add_argument("--brief", default="unknown")
    parser.add_argument("--attempts", default="")
    args = parser.parse_args(argv)

    c_path = Path(args.c_path)
    c_rel = str(c_path.relative_to(ROOT) if c_path.is_absolute() else c_path).replace("\\", "/")

    return record_shipped(
        c_rel, args.region, tier=args.tier, shape=args.shape,
        match_pct=args.match_pct, brief=args.brief, attempts=args.attempts,
    )


if __name__ == "__main__":
    raise SystemExit(main())
