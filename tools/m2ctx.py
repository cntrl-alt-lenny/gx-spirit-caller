#!/usr/bin/env python3

# Adapted from zeldaret/ph (CC0): https://github.com/zeldaret/ph
# See THIRD-PARTY.md.

import sys
import subprocess
import os
from pathlib import Path
import argparse
import re
import tempfile

parser = argparse.ArgumentParser(description="Generates a context for decomp.me")
parser.add_argument('file', help="Input file to preprocess")
parser.add_argument('-f', type=str, dest='out_file', required=False, help='Output context file')
parser.add_argument('-c', action=argparse.BooleanOptionalAction, dest='clipboard', required=False, help='Copy output to clipboard')
parser.add_argument('-e', type=str, dest='encoding', required=False, default="utf-8", help='Input file encoding')
parser.add_argument('-v', action=argparse.BooleanOptionalAction, dest='verbose', required=False, help='Verbose error output')
args = parser.parse_args()

CXX_FLAGS = [
    '-nostdinc',
    '-Iinclude',
    '-Ilibs/c/include',
    '-Ilibs/cpp/include',
    '-Ilibs/nds/include',
]

script_dir = Path(os.path.dirname(os.path.realpath(__file__)))
root_dir = script_dir / ".."


def eprint(*args, **kwargs):
    print(*args, file=sys.stderr, **kwargs)


INCLUDE_REGEX = r'^\s*#\s*include\s*([<"][\S ]+[>"])\s*$'
COMMENT_REGEX = r'\/\/.*$|\/\*(?:.|\r|\n)+?\*\/'

with open(args.file) as f:
    contents = f.read()
contents = re.sub(COMMENT_REGEX, '', contents, count=0, flags=re.MULTILINE)
includes = re.findall(INCLUDE_REGEX, contents, flags=re.MULTILINE)

_, suffix = os.path.splitext(args.file)

# The file is closed before gcc reads it. An open temporary file that Python deletes
# on closing cannot be read by another process on Windows.
with tempfile.TemporaryDirectory() as work_dir:
    include_list = Path(work_dir) / f"includes{suffix}"
    include_list.write_text(''.join(f'#include {name}\n' for name in includes), encoding='utf-8')
    try:
        # No -fworking-directory: it only affects linemarkers, which -P
        # suppresses anyway, and Apple clang (macOS `gcc`) rejects the GCC
        # spelling (brief 406). Relative include paths already resolve via
        # cwd=root_dir.
        ctx: str = subprocess.check_output([
            'gcc',
            '-E', '-P', '-undef', '-dD',
            *CXX_FLAGS,
            str(include_list),
        ], cwd=root_dir, encoding=args.encoding)
    except subprocess.CalledProcessError as e:
        eprint(f"Failed to preprocess '{args.file}'")
        if args.verbose: eprint(e)
        else: eprint("Use -v for more verbose error output")
        sys.exit(1)

lines = ctx.splitlines(True)
for i in reversed(range(len(lines))):
    if lines[i].startswith('#define __cplusplus'): lines.pop(i)
    elif lines[i].startswith('#define __STDC_HOSTED__'): lines.pop(i)
    elif lines[i].startswith('#define __STDC__'): lines.pop(i)
    elif lines[i].startswith('#define __STDC_VERSION__'): lines.pop(i)

ctx = ''.join(lines)

if args.out_file:
    try:
        with open(args.out_file, "w") as file:
            file.write(ctx)
    except OSError as e:
        eprint(f"Failed to write file '{args.out_file}'")
        if args.verbose: eprint(e)
        else: eprint("Use -v for more verbose error output")
        exit(1)
if args.clipboard:
    import pyperclip
    pyperclip.copy(ctx)
    eprint("Copied context to clipboard")
if args.out_file is None and not args.clipboard:
    print(ctx)
