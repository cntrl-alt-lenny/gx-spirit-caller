#!/usr/bin/env python3
"""check_link_layout.py - did the linker put everything where symbols.txt has it?

The SHA-1 of the ROM cannot tell. The linker makes small mistakes of its own around
overlay 4, so after the link `patch_ov004_veneers.py` and `patch_module_literals.py`
write the addresses of `relocs.txt` into the finished files. That also hides a wrong
layout: a variable of the wrong length, or a file's variables that start two bytes too
early, move everything behind them, and the ROM is still right. This check reads the
linker's own map from before those steps.

For each symbol of `build/<region>/arm9.o.xMAP` that a `symbols.txt` of the region names,
the linker's address must be one that `symbols.txt` gives that name. Symbols that only one
of the two knows are not judged: the map has no labels of the assembler files, and
`symbols.txt` has no names of the compiler. Where two overlays use one name, either
address counts. A map from an older link is not noticed; the gate builds first.

Usage:
    python tools/check_link_layout.py --version eur [--version usa ...]

Exit codes: 0 everything is in its place, 1 something is not, 2 missing inputs (no map,
no symbols, or a map without one known symbol).
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
REGIONS = ("eur", "usa", "jpn")
SHOWN = 20  # one wrong length moves hundreds of symbols: only where the distance changes is told

_SYMBOL_RE = re.compile(r"^(\S+) kind:\S+ addr:0x([0-9a-f]+)", re.MULTILINE)
_PLACED_RE = re.compile(r"^\s+([0-9A-F]{8}) [0-9A-F]{8} (\.\w+)\s+(\S+)\s+\((.*)\)", re.MULTILINE)


def wanted_addresses(root: Path, region: str) -> dict[str, set[int]]:
    """Every name in the region's symbols.txt files, with its addresses."""
    wanted: dict[str, set[int]] = {}
    for path in sorted((root / "config" / region).rglob("symbols.txt")):
        for name, address in _SYMBOL_RE.findall(path.read_text(encoding="utf-8")):
            wanted.setdefault(name, set()).add(int(address, 16))
    return wanted


def misplaced(wanted: dict[str, set[int]], link_map: str) -> tuple[int, list[tuple[int, int, str]]]:
    """Return how many symbols were compared, and (address, distance, text) of each wrong one."""
    compared, wrong = 0, []
    for address, section, name, unit in _PLACED_RE.findall(link_map):
        if name not in wanted:
            continue
        compared += 1
        placed = int(address, 16)
        if placed not in wanted[name]:
            right = min(wanted[name], key=lambda there: abs(there - placed))
            wrong.append((right, placed - right, f"{section} {name} ({unit}): 0x{right:08x}, linked at 0x{placed:08x}"))
    return compared, sorted(wrong)


def check_region(root: Path, region: str) -> int:
    path = root / "build" / region / "arm9.o.xMAP"
    if not path.is_file():
        print(f"  INPUT: [{region}] no {path.relative_to(root).as_posix()}: build the region first")
        return 2
    compared, wrong = misplaced(wanted_addresses(root, region), path.read_text(encoding="utf-8", errors="replace"))
    if not compared:
        print(f"  INPUT: [{region}] the map has no symbol that symbols.txt names")
        return 2
    starts = [line for i, (_, distance, line) in enumerate(wrong) if not i or distance != wrong[i - 1][1]]
    for line in starts[:SHOWN]:
        print(f"  MISPLACED: [{region}] {line}")
    if len(wrong) > len(starts[:SHOWN]):
        print(f"  [{region}] and {len(wrong) - len(starts[:SHOWN])} more")
    print(f"check_link_layout: {region}: {compared} symbols compared, {len(wrong)} misplaced")
    return 1 if wrong else 0


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description="Compare the linker's map with symbols.txt.")
    ap.add_argument("--version", action="append", choices=REGIONS, required=True)
    ap.add_argument("--root", type=Path, default=ROOT)
    args = ap.parse_args(argv)
    code = max(check_region(args.root.resolve(), region) for region in dict.fromkeys(args.version))
    print("check_link_layout: " + ("OK", "FAIL", "INPUT ERROR - no verdict")[code])
    return code


if __name__ == "__main__":
    sys.exit(main())
