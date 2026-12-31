"""
baseline_renames.py — what a baseline line of the base is called at the head.

The baselines name symbols and files, so a rename changes the text of a finding
that is still the same finding. `follow()` reads one line of the base through
the base's symbols.txt and delinks.txt (which place, which target), then spells
that same place and target with the head's names. A line of the base gives AT
MOST ONE line, so the tolerated list never gets longer, and everything that is
not a name (region, kind, relocation types, addends, addresses) is carried over
unchanged. `tools/check_baseline_growth.py` then compares text, as it always did.

Whenever the two trees do not give exactly one answer, the rename is not
followed and the new line counts as growth:

  * a symbol was renamed when exactly one name went from its address and one
    came, in the same module, with the same kind (function, data, bss...);
  * a place has moved to another file when exactly one file of the head claims
    that address in that section, in the same language. A `.s` finding does not
    carry over into the C that replaces it: that C must be clean;
  * a name or file that now stands for something else has no line at the head,
    so an old line cannot be reused for it.

A name or file that neither tree can place is compared as text.

This reader must never see something else than dsd does, so it has its own strict
grammar instead of the parsers of `tools/parsers.py`: a file, a line or a
config.yaml that is not exactly in the form that the project uses is an error
(ConfigError), never skipped. dsd itself accepts more (comments, capital hex).
A new honest form is added here, on purpose, together with a test.
Plain Python 3.9+, stdlib and git only: CI has no build and no extract/.
"""
from __future__ import annotations

import re
import subprocess
from collections import defaultdict
from pathlib import Path, PurePosixPath

REGIONS = ("eur", "usa", "jpn")
_MODULE = r"arm9(?:/[id]tcm|/overlays/ov\d{3})?"
_CONFIG_RE = re.compile(rf"config/(eur|usa|jpn)/(?:({_MODULE})/(symbols|delinks|relocs)\.txt"
                        r"|arm9/config\.yaml|(?:proven_objects|file_name_blocks)\.txt)", re.ASCII)
_HEX = r"(0x[0-9a-f]{7,8})"  # 14 lines leave out the leading zero
_SYMBOL_RE = re.compile(
    r"([\w.]+) kind:(?:(function)\((?:arm|thumb),size=0x[0-9a-f]+(?:,unknown)?\)|(label)\((?:arm|thumb)\)"
    r"|(data)\((?:any|(?:byte|short|word)(?:\[\d+\])?)\)|(bss)(?:\(size=0x[0-9a-f]+\))?)"
    rf" addr:{_HEX}(?: ambiguous| local)?", re.ASCII)
_UNIT_RE = re.compile(r"((?:src|libs)(?:/\w[\w.]*)+\.(?:c|cpp|s)):", re.ASCII)
_SECTION = r"(\.(?:text|init|rodata|ctor|data|bss))"
_SECTION_RE = re.compile(rf"    {_SECTION} start:{_HEX} end:{_HEX}")
_MAP_RE = re.compile(rf"    {_SECTION} +start:{_HEX} end:{_HEX} kind:(?:code|rodata|data|bss) align:(?:4|32)")
_DETAIL_RE = re.compile(r"(\.\w+)\+0x([0-9a-f]+) original (.+) built (.+)")
_RELOC_RE = re.compile(r"(\S+) (\S+)([+-]0x[0-9a-f]+)")

Entry = tuple[str, ...]


class ConfigError(ValueError):
    pass


def _unknown(where: str, line: str) -> ConfigError:
    return ConfigError(f"{where}: not in the exact form this check knows: {line[:120]!r}")


class Region:
    """The names of one region: which symbol and which file is where."""

    def __init__(self) -> None:
        self.symbols: dict[str, list[tuple[str, int]]] = defaultdict(list)
        self.names: dict[tuple[str, int], dict[str, str]] = defaultdict(dict)  # name -> kind
        self.units: dict[str, list[tuple[str, dict[str, tuple[int, int]]]]] = defaultdict(list)

    def add_symbols(self, module: str, text: str, source: str) -> None:
        for number, line in enumerate(text.split("\n"), start=1):  # splitlines() splits at more
            if m := _SYMBOL_RE.fullmatch(line):
                place = (module, int(m[6], 16))
                self.symbols[m[1]].append(place)
                self.names[place][m[1]] = m[2] or m[3] or m[4] or m[5]
            elif line:
                raise _unknown(f"{source}:{number}", line)

    def add_units(self, module: str, text: str, source: str) -> None:
        sections: dict[str, tuple[int, int]] | None = None
        for number, line in enumerate(text.split("\n"), start=1):
            if m := _UNIT_RE.fullmatch(line):
                sections = {}
                self.units[m[1]].append((module, sections))
            elif sections is None and _MAP_RE.fullmatch(line):
                pass  # the module's own map, before the first file
            elif sections is not None and (m := _SECTION_RE.fullmatch(line)) and m[1] not in sections:
                sections[m[1]] = (int(m[2], 16), int(m[3], 16))
            elif line and not (sections is not None and line == "    complete"):
                raise _unknown(f"{source}:{number}", line)

    def unit(self, name: str) -> tuple[str, dict[str, tuple[int, int]]] | None:
        found = self.units.get(name, [])
        return found[0] if len(found) == 1 else None


Tree = dict[str, Region]


def _config_yaml(region: str, overlays: int) -> str:
    """The whole config.yaml, which names the files dsd reads; only the hashes are free."""
    def module(name: str, folder: str, binary: str, first: str = "") -> str:
        lines = [f"name: {name}", f"object: ../../../build/{region}/build/{binary}.bin", "hash: *",
                 f"delinks: {folder}delinks.txt", f"symbols: {folder}symbols.txt",
                 f"relocations: {folder}relocs.txt"]
        return "".join(f"    {line}\n" for line in lines) if not first else (
            f"  - {first}\n" + module(name, folder, binary))

    return (
        f"rom_config: ../../../extract/{region}/config.yaml\nbuild_path: ../../../build/{region}\n"
        f"delinks_path: ../../../build/{region}/delinks\nmain_module:\n"
        + module("main", "", "arm9").replace("    ", "  ")
        + "autoloads:\n" + module("itcm", "itcm/", "itcm", "kind: Itcm")
        + module("dtcm", "dtcm/", "dtcm", "kind: Dtcm") + "overlays:\n"
        + "".join(module(f"ov{n:03}", f"overlays/ov{n:03}/", f"arm9_ov{n:03}", f"id: {n}")
                  for n in range(overlays)))


def _tree(files: dict[str, bytes]) -> Tree:
    """Read every file under config/; `files` is path -> content."""
    tree: Tree = {region: Region() for region in REGIONS}
    texts = {}
    for path, content in files.items():
        m = _CONFIG_RE.fullmatch(path)
        if not m:
            if path == "config/.gitkeep":
                continue
            raise ConfigError(f"{path}: a file this check does not know")
        if path.endswith(("symbols.txt", "delinks.txt", "config.yaml")):
            texts[path] = content.decode("latin-1")  # never fails; no form below takes such a letter
        if m[3] == "symbols":
            tree[m[1]].add_symbols(m[2], texts[path], path)
        elif m[3] == "delinks":
            tree[m[1]].add_units(m[2], texts[path], path)
    for region in REGIONS:
        top = f"config/{region}/arm9"
        have = {path for path in texts if path.startswith(f"{top}/")}
        if not have:
            continue
        overlays = sum("/overlays/" in path and path.endswith("symbols.txt") for path in have)
        folders = ["", "itcm/", "dtcm/", *(f"overlays/ov{n:03}/" for n in range(overlays))]
        need = {f"{top}/config.yaml",
                *(f"{top}/{folder}{name}.txt" for folder in folders for name in ("symbols", "delinks"))}
        if have != need:
            raise ConfigError(f"{top}: missing or unexpected: {', '.join(sorted(have ^ need))}")
        yaml = re.sub(r"(?<= hash: )[0-9a-f]{16}(?=\n)", "*", texts[f"{top}/config.yaml"])
        if yaml.rstrip("\n") != _config_yaml(region, overlays).rstrip("\n"):
            raise ConfigError(f"{top}/config.yaml: names other modules or files than this check reads")
    return tree


def _git(root: Path, *args: str, given: str = "") -> bytes:
    return subprocess.run(["git", *args], cwd=root, input=given.encode(), capture_output=True,
                          check=True).stdout


def _paths(listed: bytes) -> list[str]:
    return sorted({path for path in listed.decode("utf-8", "backslashreplace").split("\0") if path})


def from_disk(root: Path) -> Tree:
    """The working tree: tracked and new files, not ignored ones such as .DS_Store."""
    paths = _paths(_git(root, "ls-files", "-z", "-co", "--exclude-standard", "config/"))
    return _tree({path: (root / path).read_bytes() for path in paths})


def from_commit(root: Path, commit: str) -> Tree:
    paths = _paths(_git(root, "ls-tree", "-r", "-z", "--name-only", "--full-tree", commit, "config/"))
    out = _git(root, "cat-file", "--batch", given="".join(f"{commit}:{p}\n" for p in paths))
    files, at = {}, 0
    for path in paths:  # "<id> blob <size>\n<content>\n"
        start = out.index(b"\n", at) + 1
        at = start + int(out[at:start].split()[-1]) + 1
        files[path] = out[start:at - 1]
    return _tree(files)


def _same_language(a: str, b: str) -> bool:
    return PurePosixPath(a).suffix == PurePosixPath(b).suffix


def _symbol(name: str, base: Region, head: Region) -> str | None:
    places = base.symbols.get(name, [])
    if len(places) != 1:
        return name
    before, now = base.names[places[0]], head.names.get(places[0], {})
    if name in now:
        return name
    gone, came = [n for n in before if n not in now], [n for n in now if n not in before]
    if len(gone) == len(came) == 1 and now[came[0]] == before[name] \
            and len(head.symbols[came[0]]) == 1:
        return came[0]
    return None if name in head.symbols else name


def _reference(entry: Entry, base: Region, head: Region) -> Entry | None:
    """region, unit, kind, `<section>+<offset> original <reloc> built <reloc>`."""
    region, unit, kind, detail = entry
    parsed = _DETAIL_RE.fullmatch(detail)
    if not parsed:
        return entry
    section, offset = parsed[1], int(parsed[2], 16)
    new_unit = unit
    old, new = base.unit(unit), head.unit(unit)
    if old and old != new and section in old[1] and offset < old[1][section][1] - old[1][section][0]:
        address = old[1][section][0] + offset
        hits = [(name, u) for name, found in head.units.items() for u in found
                if u[0] == old[0] and section in u[1] and u[1][section][0] <= address < u[1][section][1]]
        if len(hits) == 1 and _same_language(unit, hits[0][0]):
            new_unit, new = hits[0]
            offset = address - new[1][section][0]
        elif unit in head.units:
            return None
        else:
            return entry  # the file is gone and nothing took its place

    def reloc(text: str) -> str | None:
        m = _RELOC_RE.fullmatch(text)
        if not m:
            return text  # "none"
        target, addend = m[2], int(m[3], 16)
        if target.startswith(".") and target not in base.symbols:  # a place in this same file
            if old and old != new:
                if not new or target not in old[1] or target not in new[1]:
                    return None
                addend += old[1][target][0] - new[1][target][0]
        elif (target := _symbol(target, base, head)) is None:
            return None
        return f"{m[1]} {target}{'+' if addend >= 0 else '-'}0x{abs(addend):x}"

    original, built = reloc(parsed[3]), reloc(parsed[4])
    if original is None or built is None:
        return None
    return region, new_unit, kind, f"{section}+0x{offset:x} original {original} built {built}"


def _fake_match(entry: Entry, base: Tree, head: Tree) -> Entry | None:
    """rule, path, ...: no address, so only a file that kept its exact extent is followed."""
    path = entry[1]
    moved, taken = set(), False
    for region in REGIONS:
        old = base[region].unit(path)
        if not old or not old[1]:
            continue
        new = head[region].unit(path)
        if new and new[0] == old[0] and any(
                s in new[1] and new[1][s][0] < end and start < new[1][s][1]
                for s, (start, end) in old[1].items()):
            return entry  # still the file of that code
        taken = taken or path in head[region].units
        moved |= {name for name, found in head[region].units.items()
                  if old in found and _same_language(name, path)}
    if len(moved) == 1:
        return (entry[0], moved.pop(), *entry[2:])
    return None if taken else entry


def follow(entry: Entry, base: Tree, head: Tree) -> Entry | None:
    """The one line that `entry` of the base may be at the head, or None."""
    if len(entry) == 4 and entry[0] in REGIONS:
        return _reference(entry, base[entry[0]], head[entry[0]])
    return _fake_match(entry, base, head)
