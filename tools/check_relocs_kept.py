#!/usr/bin/env python3
"""
check_relocs_kept.py — a relocation of the original may not disappear.

`relocs.txt` says what the original game refers to, and `tools/check_references.py`
believes it. Whoever deletes a line there makes a known flaw invisible without
repairing it. This check compares every relocs.txt with the one at the merge
base. A line of the base must still be there, except:

  * the same place still points at the same address, and only the overlay is now
    known: `module:none` or `module:overlays(0,6,9)` became one overlay, in the
    second case one of the list, that has a symbol at the address. Each is
    printed as NAMED, old and new: no check sees a wrong overlay here, so a
    reviewer has to compare each with its proof;
  * the change stands in `tools/relocs_exceptions.txt`, with its reason:

        file<TAB>old line<TAB>new line, or `-` for none<TAB>reason

    A new line with an offset (`add:`) has to mean the same address as the old
    one, because the original's word did not change: `to` plus `add` is compared.
    Each one that a change uses is printed. A line may go from the list once the
    base no longer has the old relocation.

New lines are not judged. A line, or a config.yaml, that is not exactly in the
known form is an error: dsd might read something else there than this check.
Plain Python 3.9+, git only: no ROM, no build.

Usage:
    python tools/check_relocs_kept.py --base origin/main

`--base` is any commit-ish; the comparison point is `git merge-base <base> HEAD`,
against the files in the working tree.
Exit codes: 0 all kept or explained, 1 a line is missing or changed, 2 git or
file problem, or an unknown form.
"""
from __future__ import annotations

import argparse
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
EXCEPTIONS = "tools/relocs_exceptions.txt"
_PATH_RE = re.compile(r"config/(?:eur|usa|jpn)/arm9/(?:(?:[id]tcm|overlays/ov\d{3})/)?relocs\.txt", re.ASCII)
_YAML_RE = re.compile(r"config/(?:eur|usa|jpn)/arm9/config\.yaml")
_LINE_RE = re.compile(
    r"from:(0x[0-9a-f]{8}) (?:kind:link_time_const\(\w+\)"
    r"|(kind:(?:arm_call|arm_call_thumb|thumb_call|thumb_call_arm|load) to:(0x[0-9a-f]{8})(?: add:-?0x[1-9a-f][0-9a-f]*)?)"
    r" module:(main|none|itcm|dtcm|overlay\(\d+\)|overlays\(\d+(?:,\d+)+\)))", re.ASCII)


class FormError(ValueError):
    pass


def _git(root: Path, *args: str) -> str:
    return subprocess.run(["git", *args], cwd=root, capture_output=True, check=True).stdout.decode("utf-8")


def parse(text: str, name: str) -> dict[str, str]:
    """from-address -> line. One place has one line."""
    lines: dict[str, str] = {}
    for number, line in enumerate(text.split("\n"), start=1):  # splitlines() splits at more
        if not line:
            continue
        m = _LINE_RE.fullmatch(line)
        if not m or m[1] in lines:
            what = "a second line for this place" if m else "not in the exact form this check knows"
            raise FormError(f"{name}:{number}: {what}: {line[:120]!r}. Write it like the lines around it; "
                            "if dsd itself wrote it, stop with BLOCKED: Brain extends this check, with a test")
        lines[m[1]] = line
    return lines


def _overlay_named(root: Path, name: str, old: str, new: str) -> bool:
    """Same place, same target and offset, and the overlay that was open is now one that fits."""
    a, b = _LINE_RE.fullmatch(old), _LINE_RE.fullmatch(new)
    chosen = re.fullmatch(r"overlay\((\d+)\)", b[4] or "")
    if not chosen or a[2] != b[2]:
        return False
    if a[4] != "none" and not (a[4].startswith("overlays(") and chosen[1] in a[4][9:-1].split(",")):
        return False
    symbols = root / "/".join(name.split("/")[:3]) / f"overlays/ov{int(chosen[1]):03}/symbols.txt"
    return symbols.is_file() and re.search(
        rf"^\S+ kind:\S+ addr:{b[3]}(?: |$)", symbols.read_text(encoding="utf-8"), re.MULTILINE) is not None


def _address(line: str) -> int | None:
    """What the line points at, its offset included; none for a value of the linker or no line."""
    m = re.search(r" to:(0x[0-9a-f]+)(?: add:(-?0x[0-9a-f]+))?", line)
    return int(m[1], 16) + int(m[2] or "0", 16) if m else None


def read_exceptions(path: Path) -> dict[tuple[str, str], tuple[str, str]]:
    """(file, old line) -> (new line or "-", reason)."""
    found = {}
    for number, line in enumerate(path.read_text(encoding="utf-8").split("\n") if path.is_file() else [], 1):
        if not line or line.startswith("#"):
            continue
        fields = line.split("\t")
        if len(fields) != 4 or not all(f.strip() for f in fields) or tuple(fields[:2]) in found:
            raise FormError(f"{EXCEPTIONS}:{number}: expected file, old line, new line or -, reason, "
                            "separated by tabs, once per old line")
        found[(fields[0], fields[1])] = (fields[2], fields[3])
    return found


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--base", required=True, help="commit-ish the pull request targets")
    ap.add_argument("--root", type=Path, default=ROOT)
    args = ap.parse_args(argv)
    root = args.root.resolve()

    kept = 0
    named: list[str] = []
    listed: list[str] = []
    lost: list[str] = []
    try:
        base = _git(root, "merge-base", args.base, "HEAD").strip()
        exceptions = read_exceptions(root / EXCEPTIONS)
        for name in _git(root, "ls-tree", "-r", "--name-only", "--full-tree", base, "config/").split("\n"):
            path = root / name
            if _YAML_RE.fullmatch(name):
                texts = [_git(root, "show", f"{base}:{name}"), path.read_bytes().decode("utf-8")]
                if len({re.sub(r"(?m)^( *hash: )[0-9a-f]{16}$", r"\1", text) for text in texts}) != 1:
                    raise FormError(f"{name}: changed, so dsd may read other files than this check. Undo it, "
                                    "or stop with BLOCKED")
            if not _PATH_RE.fullmatch(name):
                continue
            before = parse(_git(root, "show", f"{base}:{name}"), f"{name} at {base[:12]}")
            now = parse(path.read_bytes().decode("utf-8"), name) if path.is_file() else {}
            for place, old in before.items():
                new = now.get(place, "-")
                if new == old:
                    kept += 1
                elif exceptions.get((name, old), ("",))[0] == new:
                    if " add:" in new and _address(new) != _address(old):
                        lost.append(f"{name}: {old} -> {new}: `to` plus `add` is another address")
                        continue
                    listed.append(f"{name}: {old} -> {new}: {exceptions[(name, old)][1]}")
                elif new != "-" and _overlay_named(root, name, old, new):
                    named.append(f"{name}: {old} -> {new}")
                else:
                    lost.append(f"{name}: {old} -> {new if new != '-' else 'gone'}")
    except (OSError, ValueError, subprocess.CalledProcessError) as exc:
        print(f"check_relocs_kept: no verdict: {exc}", file=sys.stderr)
        return 2

    print(f"check_relocs_kept: since {base[:12]}: {kept} kept, {len(named)} overlay named, "
          f"{len(listed)} explained in {EXCEPTIONS}, {len(lost)} lost")
    for line in named:
        print(f"  NAMED: {line}")
    for line in listed:
        print(f"  EXPLAINED: {line}")
    for line in lost[:40]:
        print(f"  LOST: {line}")
    if len(lost) > 40:
        print(f"  ... and {len(lost) - 40} more")
    if lost:
        print("check_relocs_kept: FAIL - relocs.txt records the original game, and check_references.py cannot "
              f"see a flaw whose line is missing. Put the line back, or add it to {EXCEPTIONS} with the "
              "evidence from the original that it is no pointer, or points elsewhere")
        return 1
    print("check_relocs_kept: OK")
    return 0


if __name__ == "__main__":
    sys.exit(main())
