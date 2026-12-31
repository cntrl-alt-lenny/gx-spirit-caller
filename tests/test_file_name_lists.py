"""The lists of packed file names keep their rule: one name a line, a member called after its file.

The build proves the texts. It says nothing about the member names, which only the C sources use:
a member `m4008AnmModel` with the text of m4009 would still give the right bytes.
"""
from __future__ import annotations

import re
import unittest
from pathlib import Path

LISTS = Path(__file__).resolve().parents[1] / "include" / "game"
BLOCKS = {
    "trunk": ("backgrounds", "sprites", "icons"),
    "effect": ("model", "magic", "scenes", "results"),
    "monster": ("planes", "guards", "float"),
}
LINE = re.compile(r'FILE_NAME\((\w+), "([^"\\]+)"\)')
ENDINGS = {
    ".narc.LZ": "Archive",
    "_mdl.bin": "Model",
    "_mdlanm.bin": "Nodes",
    "_matanm.bin": "Colour",
    "_texanm.bin": "Matrix",
    "_texptn.bin": "Texture",
    "_visanm.bin": "Visibility",
    ".LZ5bg": "",
}
# The one member with a name of its own: "0000" says nothing.
OWN_NAMES = {"/card24/0000.5bg": "cardPicture"}


def member_of(text: str) -> str:
    """The member that belongs to a file name."""
    if text in OWN_NAMES:
        return OWN_NAMES[text]
    name = text.rpartition("/")[2]
    for ending, role in ENDINGS.items():
        if name.endswith(ending):
            first, *others = name.removesuffix(ending).split("_")
            member = first
            for part in others:
                between_digits = member[-1].isdigit() and part[0].isdigit()
                member += f"_{part}" if between_digits else part[0].upper() + part[1:]
            return member + role
    raise ValueError(f"unknown ending: {text}")


def code_lines(source: str) -> list[str]:
    """The lines of a file that are not empty, without its comments."""
    code = re.sub(r"/\*.*?\*/|//[^\n]*", "", source, flags=re.DOTALL)
    return [line for line in code.splitlines() if line.strip()]


def faults(source: str) -> list[str]:
    """What is wrong with one list, given as the text of its file."""
    lines = code_lines(source)
    if not lines:
        return ["no file name"]
    found, seen = [], set()
    for line in lines:
        match = LINE.fullmatch(line)
        if not match:
            found.append(f"not one file name: {line}")
            continue
        member, text = match.groups()
        if member != member_of(text):
            found.append(f"{member} should be {member_of(text)}: {text}")
        if member in seen:
            found.append(f"listed twice: {member}")
        seen.add(member)
    return found


class TestFileNameLists(unittest.TestCase):
    def test_every_list_keeps_the_rule(self):
        checked = set()
        for block, lists in BLOCKS.items():
            header = (LISTS / f"{block}_file_names.h").read_text(encoding="utf-8")
            for name in lists:
                path = LISTS / f"{block}_{name}_names.inc"
                with self.subTest(path=path.name):
                    source = path.read_text(encoding="utf-8")
                    self.assertTrue(source.startswith("/* "), "no comment says what the list is")
                    self.assertEqual(faults(source), [])
                    self.assertIn(f'#include "game/{path.name}"', code_lines(header))
                checked.add(path)
        self.assertEqual(checked, set(LISTS.glob("*_names.inc")))

    def test_an_include_in_a_comment_does_not_count(self):
        line = '#include "game/a_names.inc"'
        self.assertEqual(code_lines(f"/* A. */\n{line}\n"), [line])
        for comment in (f"/* {line} */", f"/*\n{line}\n*/", f"// {line}"):
            with self.subTest(comment=comment):
                self.assertNotIn(line, code_lines(comment))

    def test_a_wrong_line_is_found(self):
        for bad in (
            'FILE_NAME(m4008AnmModel, "m4009_anm_mdl.bin")',
            'FILE_NAME(m4008AnmNodes, "m4008_anm_mdl.bin")',
            'FILE_NAME(e000301Model, "e0003_01_mdl.bin")',
            'FILE_NAME(a, "a.LZ5bg") FILE_NAME(b, "b.LZ5bg")',
            'FILE_NAME(a, "a.LZ5bg")\nFILE_NAME(a, "/other/a.LZ5bg")',
            '',
            '/* A list. */\n/* FILE_NAME(a, "a.LZ5bg") */\n',
        ):
            with self.subTest(bad=bad):
                self.assertEqual(len(faults(bad)), 1)


if __name__ == "__main__":
    unittest.main()
