"""
proven_objects.py — the list of objects inside which "base + offset" and an
inner label at the same address are the same reference.

dsd gives every address that a pool word names its own symbol, so one large
object is recorded as a base symbol plus labels in its middle. C that uses a
struct reaches those places as `base + offset`. The two spell one address, but
`check_references.py` compares spellings and calls it `wrong-target`.

`config/<region>/proven_objects.txt` lists the objects for which the ORIGINAL
code shows that they are one object. One line per object, tab-separated:

    module  base-symbol  start  end  evidence

`module` is written as in relocs.txt (`main`, `overlay(2)`), `end` is the first
address after the object, and the evidence names the original function that
shows the extent, for example the one that clears exactly that many bytes.

What an entry allows, and nothing else: the original names a label strictly
inside the object, with no addend, and the build names the BASE symbol of the
same object plus exactly the distance to that label (both `ABS32`). A different
address, another symbol as base, or a target at or past the end still fails.

A line is an error, and the check gives no verdict, when:
  * it does not have the five fields, or the evidence is empty;
  * its evidence names a `func_…` that is not a function of the region;
  * the base is not a data symbol of that module at exactly `start`;
  * `end` is not after `start`, or no symbol or section edge lies there (only
    the unnamed padding that rounds a section up to 32 bytes may follow);
  * a function lies inside the range, or the range leaves the section of its base;
  * the range overlaps another entry;
  * the evidence names no function of the region that loads an address inside
    the object (looked up in relocs.txt, which records the original).

A range that is too LONG would swallow the next object, so its length must agree
with something (delinks.txt says which file defines which addresses):
  * every size in the evidence, written "0x1c bytes", equals end - start;
  * if a C file defines the base, the range stays inside that file's section;
  * without a size in the evidence, a C file must define the base, and no other C
    file may define anything inside the range.
What the evidence says the original does is NOT checked; that stays a review.

`check_references.py` also fails on an entry that no reference needs, so the
list cannot collect unused permissions.

Plain Python 3.9+, stdlib only.
"""
from __future__ import annotations

import re
from bisect import bisect_right
from dataclasses import dataclass, field
from pathlib import Path

FILE_NAME = "proven_objects.txt"
_SYMBOL = re.compile(r"(\S+) kind:(\w+)\(?([^)\s]*)\)?.*? addr:0x([0-9a-fA-F]+)")
_RELOC = re.compile(r"from:0x([0-9a-fA-F]+) kind:load to:0x([0-9a-fA-F]+)(?: add:(-?0x[0-9a-f]+))? module:(\S+)")
_SECTION = re.compile(r"\s*\.\w+\s+start:0x([0-9a-fA-F]+)\s+end:0x([0-9a-fA-F]+)")
_FILE = re.compile(r"(\S+\.(?:c|cpp|s)):\s*$")
_SIZE = re.compile(r"\b0x([0-9a-fA-F]+) bytes\b")
_ADDRESS = re.compile(r"0x[0-9a-f]{8}")


class ProvenObjectsError(ValueError):
    pass


@dataclass(frozen=True)
class ProvenObject:
    module: str
    base: str
    start: int
    end: int
    evidence: str
    labels: dict[str, int] = field(default_factory=dict, compare=False)  # inner label -> address

    def accepts(self, original: str, original_addend: int, built: str, built_addend: int) -> bool:
        """True when `built + addend` is this object's base plus the way to `original`."""
        address = self.labels.get(original)
        return (address is not None and original_addend == 0 and built == self.base
                and self.start < address < self.end and self.start + built_addend == address)


@dataclass
class _Module:
    symbols: dict[str, tuple[str, int]] = field(default_factory=dict)  # name -> (kind, address)
    functions: list[tuple[int, int, str]] = field(default_factory=list)
    edges: set[int] = field(default_factory=set)
    section_ends: set[int] = field(default_factory=set)
    loads: list[tuple[int, int, str]] = field(default_factory=list)  # from, to, target module
    sections: list[tuple[int, int, str]] = field(default_factory=list)  # start, end, C file or "" for the module


def module_name(directory: Path, region_config: Path) -> str:
    """The relocs.txt spelling of the module whose config is in `directory`."""
    last = directory.relative_to(region_config).parts[-1]
    overlay = re.fullmatch(r"ov(\d+)", last)
    return f"overlay({int(overlay.group(1))})" if overlay else "main" if last == "arm9" else last


def _read_modules(region_config: Path, planned: dict[Path, str] | None = None) -> dict[str, _Module]:
    modules: dict[str, _Module] = {}
    for path in sorted(region_config.rglob("symbols.txt")):
        mod = modules.setdefault(module_name(path.parent, region_config), _Module())
        for line in path.read_text(encoding="utf-8").splitlines():
            m = _SYMBOL.match(line)
            if not m:
                continue
            address = int(m.group(4), 16)
            mod.symbols[m.group(1)] = (m.group(2), address)
            mod.edges.add(address)
            size = re.search(r"size=0x([0-9a-fA-F]+)", m.group(3))
            if m.group(2) == "function":
                mod.functions.append((address, address + (int(size.group(1), 16) if size else 1), m.group(1)))
        mod.functions.sort()
        relocs, delinks = path.with_name("relocs.txt"), path.with_name("delinks.txt")
        if relocs.is_file():
            for m in map(_RELOC.match, relocs.read_text(encoding="utf-8").splitlines()):
                if m:
                    target = int(m.group(2), 16) + int(m.group(3) or "0", 16)
                    mod.loads.append((int(m.group(1), 16), target, m.group(4)))
        if delinks.is_file():
            source = ""
            text = planned[delinks] if planned and delinks in planned else delinks.read_text(encoding="utf-8")
            for line in text.splitlines():
                source = f.group(1) if (f := _FILE.match(line)) else source
                if m := _SECTION.match(line):
                    first, last = int(m.group(1), 16), int(m.group(2), 16)
                    mod.edges.update((first, last))
                    mod.section_ends.add(last)
                    if not source.endswith(".s"):  # assembly files are cut anywhere, so they show nothing
                        mod.sections.append((first, last, source))
    return modules


def _function_at(mod: _Module, address: int) -> str:
    i = bisect_right(mod.functions, (address, 0xFFFFFFFF, "")) - 1
    if i >= 0 and mod.functions[i][0] <= address < mod.functions[i][1]:
        return mod.functions[i][2]
    return ""


def _ends_cleanly(mod: _Module, end: int) -> bool:
    """A symbol or a section edge lies at `end`, or only section padding follows."""
    rounded = (end + 31) & ~31
    return end in mod.edges or (
        rounded in mod.section_ends and not any(end < a < rounded for _k, a in mod.symbols.values()))


def _length_error(mod: _Module, start: int, end: int, evidence: str, *, pending: bool = False,
                  ignore_files: bool = False) -> str:
    """Why the length of the range cannot be right, or "" when something confirms it."""
    sizes = [int(size, 16) for size in _SIZE.findall(evidence)]
    for size in sizes:
        if size != end - start:
            return f"is 0x{end - start:x} bytes long, but its evidence says 0x{size:x} bytes"
    defined = False
    for first, last, source in mod.sections:
        if first <= start < last:
            if end > last and not (source and ignore_files):
                return f"goes past 0x{last:08x}, the end of {source or 'its section'}"
            defined = defined or bool(source)
        elif source and (pending or not sizes) and start < first < end and not ignore_files:
            return f"swallows data that {source} defines at 0x{first:08x}"
    if not sizes and not defined:
        return "has an unconfirmed length: the evidence gives no size, and no C file defines the object"
    return ""


def load(root: Path, region: str, *, pending: Path | None = None, deferred: list[ProvenObject] | None = None,
         planned: dict[Path, str] | None = None) -> list[ProvenObject]:
    """Verify both lists together. Only the region's own list may be absent.

    During planning, collect pending objects that need a C file replaced in `deferred`.
    The caller must check their replacements and load again strictly with the planned delinks.
    """
    region_config = root / "config" / region
    path = region_config / FILE_NAME
    rows: list[tuple[str, int, list[str], bool]] = []
    for file, where, extra in ((path, f"config/{region}/{FILE_NAME}", False), (pending, str(pending), True)):
        if file is None or (not extra and not file.is_file()):
            continue
        for number, line in enumerate(file.read_text(encoding="utf-8").splitlines(), 1):
            if line.strip() and not line.startswith("#"):
                rows.append((where, number, line.split("\t"), extra))
    if not rows:
        return []
    modules = _read_modules(region_config, planned)
    # Which original function loads which address, over the whole region.
    loaders: dict[str, dict[str, list[int]]] = {}
    for mod in modules.values():
        for source, target, target_module in mod.loads:
            name = _function_at(mod, source)
            if name:
                loaders.setdefault(target_module, {}).setdefault(name, []).append(target)

    objects: list[ProvenObject] = []
    for where, number, fields, extra in rows:
        def fail(why: str, number: int = number, where: str = where) -> ProvenObjectsError:
            return ProvenObjectsError(f"{where}:{number}: {why}")

        if len(fields) != 5:
            raise fail(f"expected 5 tab-separated fields, found {len(fields)}")
        module, base, start_text, end_text, evidence = (f.strip() for f in fields)
        if not (_ADDRESS.fullmatch(start_text) and _ADDRESS.fullmatch(end_text)):
            raise fail("start and end must be written as 0x and 8 lower-case digits")
        start, end = int(start_text, 16), int(end_text, 16)
        if not evidence:
            raise fail(f"{base} has no evidence")
        mod = modules.get(module)
        if mod is None:
            raise fail(f"unknown module {module}")
        kind, address = mod.symbols.get(base, ("", -1))
        if kind not in ("bss", "data") or address != start:
            raise fail(f"{base} is not a data symbol of {module} at 0x{start:08x}")
        if end <= start:
            raise fail(f"{base} ends at or before its start")
        if not _ends_cleanly(mod, end):
            raise fail(f"{base} ends at 0x{end:08x}, where no symbol or section edge lies")
        inside = {n: a for n, (_k, a) in mod.symbols.items() if start < a < end}
        for name in inside:
            if mod.symbols[name][0] == "function":
                raise fail(f"{base} contains the function {name}")
        for other in objects:
            if other.module == module and start < other.end and other.start < end:
                raise fail(f"{base} overlaps {other.base}")
        for name in re.findall(r"\bfunc_\w+", evidence):
            if not any(m.symbols.get(name, ("",))[0] == "function" for m in modules.values()):
                raise fail(f"the evidence for {base} names {name}, which is not a function of this region")
        by_name = loaders.get(module, {})
        if not any(start <= t < end for word in re.findall(r"\w+", evidence) for t in by_name.get(word, ())):
            raise fail(f"the evidence for {base} names no function that loads an address inside it")
        obj = ProvenObject(module, base, start, end, evidence, inside)
        if why := _length_error(mod, start, end, evidence, pending=extra):
            if not extra or deferred is None or planned is not None:
                raise fail(f"{base} {why}")
            if error := _length_error(mod, start, end, evidence, ignore_files=True):
                raise fail(f"{base} {error}")
            deferred.append(obj)
        objects.append(obj)
    return objects
