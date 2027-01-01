# Building GX Spirit Caller Decomp

You supply your own clean dump — this repo never ships copyrighted binaries.
It goes to `orig/baserom_<region>.nds` (`eur` / `usa` / `jpn`); its SHA-1 is
verified at configure time.

## Quick start

Install the [prerequisites](#per-os-prerequisites) for your system and open a
new terminal. Go to a folder whose full path has no spaces. Get the project and
make a Python environment.

Windows (PowerShell):

```powershell
git clone https://github.com/cntrl-alt-lenny/gx-spirit-caller
cd gx-spirit-caller
python -m venv .venv
.\.venv\Scripts\Activate.ps1
```

If PowerShell refuses to run the last line, open the Command Prompt in the
project folder, run `.venv\Scripts\activate.bat` and go on in that window.

Linux (on a Mac use `python3.13`):

```bash
git clone https://github.com/cntrl-alt-lenny/gx-spirit-caller
cd gx-spirit-caller
python3 -m venv .venv
source .venv/bin/activate
```

Copy your dump to `orig/baserom_eur.nds`. Then, on every system:

```text
python -m pip install -r tools/requirements.txt
python tools/configure.py eur
ninja sha1
```

`ninja sha1` pulls the toolchain, extracts the ROM, delinks every object,
compiles `src/`, links, rebuilds the ROM and compares its SHA-1 with the
original. From an empty folder this took about ten minutes on Windows. For another
region use `usa` or `jpn` in place of `eur`; all three may
coexist, but you configure one per run. The commands on this page expect the
environment to be active: activate it again in each new terminal.

If `configure.py` reports a SHA-1 mismatch, first check that the region of the
dump fits its file name. If it does, the file may be trimmed, patched, damaged or
have a header added: make a fresh dump. **Don't bypass the check** or
change the expected hash: a wrong dump silently wastes hours of analysis.

## Per-OS prerequisites

Everything except Git, `ninja`, Python 3.11+, the Mac's Win32 runner and the
baserom is downloaded automatically the first time `ninja` needs it.

| OS | Install | Win32 toolchain runner |
|----|---------|------------------------|
| **Windows** | Git, Python 3.11+ and `winget install Kitware.Ninja` | `mwccarm` / `mwldarm` run natively — no runner. |
| **Linux** (x86-64) | `apt install git ninja-build python3-venv` (or equivalent); `python3 --version` must say 3.11 or later | `wibo` — auto-downloaded. |
| **macOS** | Git, Python 3.13, Rosetta 2 and `brew install ninja` | [Game Porting Toolkit](https://github.com/Gcenx/homebrew-wine): `brew install --cask Gcenx/wine/game-porting-toolkit`. `configure.py` takes `wine` from `PATH`, else `wine64`; `-w` names another runner. |

## Changing the code

Every function matches, so a change is good only if it keeps the bytes. Names,
comments and spacing never change them; types, declarations, the order of
statements and macros can. [A tour of the code](docs/code-tour.md) shows where
things are.

1. Edit the EUR file in `src/<module>/`, `libs/` or `include/game/`, in the style
   of [`docs/source-style.md`](docs/source-style.md). Do not edit `src/usa/` or
   `src/jpn/`: step 4 does.
2. Check it with `python tools/fastmatch.py eur src/…/file.c` (several files are
   possible; after a change to a header, all that include it). Every function and
   every piece of data must say `100.0%  OK`, and the exit code must be 0. The
   tool compiles the file, resolves its relocations and compares it with the
   original. Exit code 3 means that it could check only a part: do what it says
   under `NEXT STEP`, and read each `NOTE`.
3. Rename a function or variable with `python tools/rename_symbol.py --cascade
   --version eur <old> <new>` (convention [below](#conventions)), never by hand:
   it changes the config, the sources and the file names together.
4. Carry the change over with `python tools/region_sync.py --version usa`, then
   the same with `--write`, then both for `jpn`. Each region must have been built
   once.
5. Run the three-region gate, `python tools/gate3.py --scope all --clean --log
   <log>`, and read its log as [`AGENTS.md`](AGENTS.md) § Evidence describes.
   With `--clean` it builds all three regions anew and skips none. It needs the
   dumps of all three regions and `python -m pip install pytest`.

### When a function no longer matches

Go back to the last form that matched and change one thing at a time. To see the
difference side by side, run `ninja objdiff` once and open the project in the
objdiff GUI. [`docs/compiler-quirks.md`](docs/compiler-quirks.md) explains what a
difference means, and [`docs/matching-recipes.md`](docs/matching-recipes.md) the
forms that are there to match.

If you try to turn a `.s` function into C, the outcome goes in the attempts ledger,
[`docs/ledger/attempts.tsv`](docs/ledger/attempts.tsv) (schema:
[`docs/ledger/attempts-schema.md`](docs/ledger/attempts-schema.md)).
`tools/record_shipped.py` records a success. `tools/park_one.py` records a failure,
and also **deletes the `.c` file** and puts the `.s` back, so never use it on a
file that matched before.

### When you add, split or join files

Each source file has an entry in the `delinks.txt` of its module, with the
addresses it covers: `config/<ver>/arm9/delinks.txt` for main,
`config/<ver>/arm9/overlays/ov<NNN>/delinks.txt` for an overlay. `symbols.txt`
beside it has the names. No two entries may overlap.

```text
src/main/Dwc_ClearConnections.legacy_sp3.c:
    complete
    .text start:0x020467f4 end:0x0204682c
```

The ending of the file chooses the compiler ([Toolchain](#toolchain)). Library
code goes in `src/main/` like the rest. Then run
`python tools/check_delink_dupes.py`, and `python tools/configure.py <ver>` so
that the new file is in the build graph.

### What the build commands do

| Command | What it does |
|---|---|
| `ninja`, `ninja sha1` | Compiles, links, rebuilds the ROM of the configured region and compares it with the original |
| `ninja check` | dsd's checks of modules and symbols |
| `ninja objdiff` | Makes the data for the objdiff GUI |
| `ninja report` | Writes `build/<ver>/report.json`, objdiff's count of what matches |

## Tools

The ones you run yourself:

| Tool | When |
|---|---|
| `configure.py <ver>` | Before building a region, and whenever `.c` files are added |
| `gate3.py --scope all --clean --log <log>` | The three-region check for any build-path change |
| `check_references.py --version <ver>` | Run by the gate; by hand to list differences (`--list`) |
| `check_link_layout.py --version <ver>` | Whether the linker put each name that both its map and `symbols.txt` have at an address `symbols.txt` gives it (two overlays can share a name). The SHA-1 cannot show that, as two build steps write the addresses of `relocs.txt` into the linked files. Run by the gate |
| `check_fake_matches.py [--version <ver>]` | After changing `src/` or `libs/`; the gate and CI run it |
| `check_baseline_growth.py --base <ref>` | Whether a baseline gained a line since the merge base, renames followed; CI runs it |
| `protected_paths.py --check <path>` | Whether agent settings protect a path |
| `fastmatch.py <ver> <files>` | Checking single files fast, without a full build |
| `cmatch_loop.py` | Drafting and scoring C for functions that are not C. Drafting needs a built region, `arm-none-eabi-objdump` on `PATH` and m2c, which `m2c_bootstrap.py` installs |
| `progress.py --version <ver>` | The progress number any report quotes |
| `rename_symbol.py --cascade` | Renaming a symbol in the config, `src/` and file names; a placeholder also needs `--version`. `--list <file> --version <ver>` renames many at once: one `<old><TAB><new>` a line, all or nothing; first with `--dry-run` |
| `region_sync.py --version <usa or jpn> [--write]` | Carrying the EUR C, its clean-ups and names over to USA or JPN; run it for both after EUR changed. It reads `extract/`, so build EUR and the target once before. Without `--write` it only shows what it would change and what it refuses. A rename: `rename_symbol.py --version eur --cascade` first, then this for both regions |
| `port_to_region.py` | Porting one EUR match to USA or JPN by fingerprint |
| `check_delink_dupes.py` | After editing any `delinks.txt` |
| `check_relocs_kept.py --base <ref>` | After editing any `relocs.txt`: a line that is gone hides a flaw, so it needs a reason in `tools/relocs_exceptions.txt`. Prints each line whose overlay was newly named, for the reviewer; CI runs it. A line may have an offset, `to:0x021d3188 add:-0x11`: the original means the sum. **Never run `dsd format` on a config with such a line:** it writes `add:0xffffffef`, which dsd itself cannot read |
| `check_call_mismatches.py --check [--version <ver>] [--base origin/main]` | The gate checks EUR against `docs/ledger/call-mismatches.tsv` and USA/JPN against their source at the merge base with `origin/main`. `--base` also forbids ledger growth. Use `--list` to inspect calls or `--write` alone to refresh EUR. |
| `check_open_relocs.py [--version <ver>]` | After editing `relocs.txt` or naming a symbol of another overlay: a name taken from an open `overlays(...)` line is a guess. Known ones are warnings (`tools/open_relocs_baseline.txt`, which only shrinks); CI runs it |
| `check_match_invariants.py --version <ver>` | After changing `src/` or `config/` |
| `validate_attempts.py`, `park_one.py`, `record_shipped.py` | Checking and writing the attempts ledger |
| `link_baseroms.py <checkout>` | Giving a linked worktree the baseroms |
| `check_ci_contract.py` | After changing a workflow or `.github/required-checks.txt` |
| `download_tool.py` | Run by the build; by hand only to restore a tool |

## The checker

The byte-identical ROM is necessary, not sufficient. Four checks sit on top of
it, and `gate3.py --scope all` runs them all, so `GATE PASS` /
`gate3: GATE EXIT 0` means the ROMs, the references, the linker's layout, the
calls and the lint all passed. `check_link_layout.py` and
`check_call_mismatches.py` are in the table above. The other two each have a
baseline of what `main` already has, one line per finding, which may shrink and
never grow:

- **The gate's own status.** `gate3.py --log <log>` writes the transcript
  itself, so it never needs a pipe (a pipe through `tee` reports `tee`'s
  status, not the gate's), and its last line is always `gate3: GATE EXIT <n>`,
  the status it returns. The same command works in PowerShell and zsh.
- **The reference check,** `tools/check_references.py --version <ver>`, run on
  a built region. It compares each unit's relocations in the object dsd
  delinked (`build/<ver>/delinks/<source>.o`) with the object built from the
  source (`build/<ver>/<source>.o`): a missing relocation (a raw number where
  the original named a symbol, such as `0x027e0000` for `gDtcmStart`), an
  extra one, or one against a different symbol, offset or type all fail,
  though the ROM is byte-identical. Three things are accepted: `base + offset`
  for an inner label of an object in `config/<ver>/proven_objects.txt`, the same
  from a table to the start of a file name in the blocks of
  `file_name_blocks.txt`, and five places that load a stack
  size from the link script, which the owner allowed. Baseline:
  `tools/reference_baseline.txt`; `--list` prints every difference and every
  reference accepted in one of these three ways. It needs a build, so CI cannot
  run it.
- **The fake-match lint,** `tools/check_fake_matches.py`, in CI's `unittest`
  job (source only) and in the gate (with `--version`, source and built
  objects). It fails a data directive in an `asm` body however it is spelled,
  explicit section attributes (`__declspec(section)`, `__attribute__((section))`
  and names from `#pragma define_section` in `__declspec` lists), simple
  macros for these attributes (not every one that stands for `__attribute__` or
  wraps its list), and `#pragma section data_type` or `code_type`.
  It also fails a statement with `=` inside a named `#pragma section` block,
  outside plain function bodies and unless it starts with `extern` or `typedef`
  (an object written without `=` is not seen). It also fails
  a `.text` unit whose source defines no function,
  GCC register pins, `do { ... } while (0)` in a function body (common zero
  spellings; the rule is lexical, so `while ((int)0)` still passes),
  `volatile` locals (also a volatile pointer, or through a typedef or macro;
  also lexical, with known misses), and `asm` inside a C function or a macro.
  The owner allowed four `volatile` locals in three functions and one `clz`
  helper; the tool names each. Macro and typedef aliases are collected tree-wide. The object check
  (`data-in-text`) flags a data word in a code section that no pc-relative load
  or relocation reaches, which catches the directive whatever its spelling,
  token pasting included, unless a real pc-relative load also reads the word:
  that is indistinguishable from an honest literal pool, and passes. A whole `asm` function with real mnemonics is honest
  asm-C and passes; hardcoded addresses are the reference check's job.
  Baseline: `tools/fake_match_baseline.txt`.
- **Baselines only shrink.** A line is one finding (format 2,
  `tools/baseline_file.py`), so fixing one and breaking another in the same
  unit fails. `--prune-baseline` deletes stale lines and records nothing.
  `--write-baseline` records today's findings and is for the first fill only:
  `tools/check_baseline_growth.py --base origin/main`, a step of the `unittest`
  job, fails a pull request whose baseline gains a line against the merge base.
  A line that only a rename changed is the same line: the check reads names and
  files through `symbols.txt` and `delinks.txt` (`tools/baseline_renames.py`).

Agents cannot edit the paths in `tools/protected_paths.py` (checksums,
`orig/`, ROMs, generated files, downloaded tools, the two baselines and the
settings themselves), also inside `.worktrees/<seat>/`: Claude Code through
`permissions.deny` rules in `.claude/settings.json`, Codex through a
`PreToolUse` hook on `apply_patch` in `.codex/hooks.json` (never observed inside
Codex). Neither can stop a program the agent runs from writing (the build must
write `build/`), a session reads its settings only at start, a worktree cut
from a commit without these files has none, and the Codex hook loads only in a
project Codex trusts.

## Project layout

```
.
├── orig/                # user-supplied baseroms (gitignored)
├── extract/             # dsd rom extract output (gitignored)
├── config/<ver>/        # names, addresses and the file that covers each address
├── src/
│   ├── main/            # the part that is always in memory: game code and most library code
│   │   ├── data/, bss/  # tables and texts; variables without a starting value
│   │   └── itcm/        # code in fast memory
│   ├── overlayNNN/      # one folder per overlay, EUR
│   └── usa/, jpn/       # the same folders for USA and JPN, made by tools/region_sync.py
├── include/game/        # the game's headers, one subject each
├── libs/                # library headers (<nitro/…>, <nnsys/…>, <runtime/…>) and small functions
├── docs/                # how the code and the project work
├── tools/               # configure.py, progress.py, generators, helpers
├── build/               # ninja output (gitignored)
├── assets/              # logos, map of the game, a progress chart (CI keeps the live ones on `progress-visuals`)
├── AGENTS.md            # the project's rules for every agent and contributor
├── CLAUDE.md            # pointer to AGENTS.md (adds no rules)
└── README.md
```

[A tour of the code](docs/code-tour.md#how-the-folders-fit-together) says more about
`src/`, `include/`, `libs/` and `config/`.

## Toolchain

| Tool          | Version      | Notes                                                |
|---------------|--------------|------------------------------------------------------|
| `mwccarm`     | `2.0/sp1p5`  | Default; decomp.me id `mwcc_30_131`. Per-TU alternatives by filename suffix: `*.sp1p2.c` uses `2.0/sp1p2` (same epilogue as the default, for drafts that sp1p5 makes a few words too long); `*.legacy.c` uses `1.2/sp2p3` (two-step `pop {regs, lr}; bx lr` epilogue); `*.legacy_sp3.c` uses `1.2/sp4` (`sub sp, #4` prologue with a `pop {regs, pc}` epilogue; the suffix is historical, from when the tier used `1.2/sp3`); `*.thumb.c` uses `1.2/base` (Thumb code, with `#pragma thumb on`); see [`docs/compiler-quirks.md`](docs/compiler-quirks.md) |
| `mwldarm`, `mwasmarm` | `2.0/sp1p5`  | ships alongside `mwccarm`                             |
| `dsd`         | `v0.11.0`    | [ds-decomp](https://github.com/AetiasHax/ds-decomp); macOS arm64 + Linux + Windows |
| `objdiff-cli` | `v2.7.1`     | [objdiff releases](https://github.com/encounter/objdiff/releases), per-function diffing            |
| `wibo`        | `0.6.16`     | [wibo releases](https://github.com/decompals/wibo/releases), Linux only         |
| `ninja`       | any recent   | build driver                                         |
| Python        | 3.11+        | match-statements & PEP 604 unions                    |

### Tool sources and offline installation

[`tools/configure.py`](tools/configure.py) selects the build versions.
[`tools/download_tool.py`](tools/download_tool.py) forms the addresses below.
The last column shows which unpacked files have SHA-256 checksums in
[`tools/tool_hashes.json`](tools/tool_hashes.json).

| Download | Version | Address | Files checked |
|---|---|---|---|
| Metrowerks compiler, assembler and linker | `latest` | `http://decomp.aetias.com/files/mwccarm.zip` | All hosts, the five compiler versions above, each version's `lmgr8c.dll`, plus `mwasmarm` and `mwldarm` from `2.0/sp1p5` |
| dsd | `v0.11.0` | `https://github.com/AetiasHax/ds-decomp/releases/download/v0.11.0/dsd-{system}-{machine}{exe}` | Windows x86-64 only, `dsd.exe` |
| objdiff-cli | `v2.7.1` | `https://github.com/encounter/objdiff/releases/download/v2.7.1/objdiff-cli-{system}-{machine}{exe}` | None |
| wibo (Linux) | `0.6.16` | `https://github.com/decompals/wibo/releases/download/0.6.16/wibo` | None |
| Optional [xPack Arm GCC](https://github.com/xpack-dev-tools/arm-none-eabi-gcc-xpack/releases) tools | User-supplied tag | `https://github.com/xpack-dev-tools/arm-none-eabi-gcc-xpack/releases/download/{tag}/xpack-arm-none-eabi-gcc-{ver}-{triple}.{ext}` | Windows x86-64 only, assembler, objdump and eight DLLs in `bin/` |

For dsd and objdiff, [the host](tools/get_platform.py) supplies the system,
machine and Windows `.exe` suffix. For xPack, `ver` drops the leading `v` from
the tag. The platform and archive type supply the rest, such as `win32-x64.zip`.
Both Windows binaries contain the version string `2.45.1.20251203`.
The exact xPack archive tag is unknown.

**Metrowerks archive.** The downloader always uses the same HTTP address,
whatever tag it receives. HTTP does not authenticate the server. The archive's
original source and the terms for its use and redistribution are unknown.
No separate licence file was found with the installed tools.

The checksums come from local installations. They establish whether the files
match those copies. They cannot establish publisher identity or licensing.

* For tools or platforms without a checksum list the downloader warns and
  continues. A missing list for a tool and platform covered above stops it.
* The downloader checks unpacked bytes before installing listed files or
  running the binutils version checks. Changing the tag does not bypass the
  hashes. A compiler cache marker triggers a fresh check when the downloader
  runs. Ninja can skip the downloader for up-to-date outputs. Extra files
  already on disk are outside this check.

To restore from a local copy, run one of these from the repository root,
replacing the example path. `--local` always reads that copy, even with a
cache marker, and never contacts the server.

```text
python tools/download_tool.py mwccarm latest --path tools --local backup/mwccarm.zip
python tools/download_tool.py mwccarm latest --path tools --local backup/mwccarm
python tools/download_tool.py dsd v0.11.0 --path dsd.exe --local backup/dsd.exe
```

The compiler ZIP or folder can contain `mwccarm/` or start with the version
directories. For Windows x86-64 binutils use the release ZIP or a directory
containing `bin/`. A missing or different file stops installation. Check the
named file against a known build copy before considering a hash update.

## Conventions

- **Language:** C by default (`.c`); a `.cpp` file opts in to C++ and
  `configure.py` passes `-lang=c++` for it.
- **Source layout:** `src/<module>/` (for example `src/overlay004/`, `src/main/`)
  is the EUR baseline. `src/<region>/` (`src/usa/`, `src/jpn/`) holds the
  region-specific ports that `tools/region_sync.py` derives from it (edit the EUR
  file and run it again, not the port), and `libs/` is region-neutral code, most of
  it the SDK's, each library with an `include/` that `configure.py` adds to `-i`
  automatically.
  `configure.py` filters the source trees per region on its own.
- **Symbols:** rename in `config/<ver>/**/symbols.txt` (convention
  `ModuleName_FunctionName`, for example `Duel_DrawCard`); never hand-edit
  `arm9/config.yaml`.
- **Scratches:** `ninja build/<ver>/path/to/file.ctx.c` (or `.ctx.cpp`) writes the
  file's headers, preprocessed, to paste into decomp.me next to the assembly. It
  needs `gcc` on `PATH` and only finds headers in `include/`, so it fails for a
  file that also includes library headers such as `<nitro/mi.h>`.
- **Never committed:** ROMs (`*.nds`), BIOS dumps, `extract/`, `build/` and
  downloaded tool binaries; `.gitignore` covers them.

## Platform notes

- **macOS (Apple Silicon):** install the
  [Game Porting Toolkit cask](https://github.com/Gcenx/homebrew-wine) and
  Rosetta 2 (see [`docs/machine-setup.md`](docs/machine-setup.md)).
  `configure.py` takes `wine` from `PATH`, else `wine64`, and defaults `WINEPREFIX` to
  `<checkout>/.wine-lane` (auto-created, gitignored) so each checkout has its
  own wineserver (set `WINEPREFIX` to override); the `mwld` link step stays
  serialized machine-wide (`tools/wine_link_lock.py`). Make the environment with `python3.13`:
  macOS ships no plain `python` and its `/usr/bin/python3` is 3.9.
- **Linux:** `wibo` runs the Win32 compilers. **Windows:** they run natively.

## Bootstrapping `config/<ver>/` (one-off, already done)

`dsd init` is not part of the ninja graph; it was run by hand once per region
and its output is committed under `config/<ver>/`. On this game a stock run
fails with `Local function call from 0x021aaed4 in overlay 0 to 0x021b3810
leads to no function`, because overlays 0 and 2 share base address
`0x021aa4a0`. The hidden flag `--allow-unknown-function-calls` injects
placeholder symbols at the unresolved addresses (upstream:
[ds-decomp#58](https://github.com/AetiasHax/ds-decomp/issues/58)):

```bash
./dsd init --rom-config extract/eur/config.yaml --output-path config/eur \
    --build-path build/eur --allow-unknown-function-calls
```

## Round-trip status

All three regions rebuild byte-identical (`ninja sha1`), and all 27 modules
check green in each (`dsd check modules`). Bytes outside `dsd`'s per-module
coverage are closed by three build-chain steps: `tools/clean_macos_junk.py`
strips `.DS_Store` files before `dsd rom build` scans `extract/<ver>/files/`,
`tools/patch_ov004_veneers.py` keeps overlay 4's table entry right, and
`tools/patch_rom_header_crc.py` writes the two ROM-header CRCs.

## Reference project

[dqix](https://github.com/StanHash/dqix) is the template this repository
follows (the same `dsd` workflow, `configure.py` shape and ninja rules); the
differences are that the baserom lives at `orig/baserom_<version>.nds`, its
SHA-1 is verified at configure time, and the default language is C.
