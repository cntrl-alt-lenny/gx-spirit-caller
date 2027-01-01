# Machine setup (one-time, per machine)

The genuine one-time setup steps for a fresh machine — clone, baserom, Python
deps, toolchain, first build, baseline. This is **not** a role's operating
loop; for who does what and how work gets accepted, see
[`AGENTS.md`](../AGENTS.md).

## 1. Clone and sync

```bash
git clone https://github.com/cntrl-alt-lenny/gx-spirit-caller
cd gx-spirit-caller
git fetch origin && git pull --ff-only
```

Clone once per machine, into a folder whose full path has no spaces. Brain works
in this primary checkout. Each Worker and each Verifier gets a linked worktree,
made from it with `git worktree add` ([`AGENTS.md`](../AGENTS.md)), with its own
baseroms (step 3) and its own `build/`. Only a cloud session may make a clone of
its own.

## 2. Install Ninja and the Python dependencies

Install Ninja and Python 3.11+ (3.13 on a Mac) and make the virtual environment as
[`BUILD.md`](../BUILD.md#quick-start) shows for your system. In it, `python` works
on every system. Outside it, use `python3` on Linux and `python3.13` on a Mac:
macOS ships no plain `python`, and `/usr/bin/python3` is Apple's 3.9, which lacks
`match` statements.

```bash
python -m pip install -r tools/requirements.txt
python -m pip install pytest ruff                 # for the gate and the checks
```

## 3. Place the baseroms

Put your own clean dumps into `orig/` of the primary checkout under the names
below. One region is enough to build it; the full gate needs all three. They are
never committed or redistributed.

For a new linked worktree, link the primary checkout's ROMs into it:

```bash
python tools/link_baseroms.py <path-to-the-linked-worktree>
```

Run the command from the primary checkout, with the environment active. It finds
the primary through Git's common directory (so it works for linked worktrees, not
for an independent clone), verifies each available source against the SHA-1s pinned in `tools/configure.py`, and
creates hard links. If an existing target is a byte-identical copy, add
`--replace-copies`; a differing target is always refused. A missing source is
reported and skipped. If the filesystems do not support hard links, the tool
prints a loud warning and falls back to a copy.
The pinned hashes live in `tools/configure.py`; for reference:

| Region | Path | SHA-1 |
|---|---|---|
| EUR | `orig/baserom_eur.nds` | `1da50df7c210fae96dc69b3825554b9ce13b4f75` |
| USA | `orig/baserom_usa.nds` | `9e53dcc74d8a9db4de6b655d62a1da6f5e9c2a83` |
| JPN | `orig/baserom_jpn.nds` | `761fbfc62f4fe74f867e973a5eda91b8e86424f6` |

The `.nds` files are gitignored, so a new worktree has only `orig/README.md`; use
the tool above for every linked worktree.

## 4. Toolchain and Win32-runner setup

- **macOS (Apple Silicon), verified:** install the
  [Game Porting Toolkit cask](https://github.com/Gcenx/homebrew-wine) and
  Rosetta 2:

  ```bash
  brew install --cask Gcenx/wine/game-porting-toolkit
  softwareupdate --install-rosetta --agree-to-license
  ```

  On a Mac `configure.py` takes `wine` from `PATH`, else `wine64`; `-w` names
  another runner. The older `wine-stable` / `wine@staging` / `wine@devel`
  casks are deprecated and disabled by Apple Gatekeeper as of 2026-09-01; if a
  machine is still on one of those, `brew uninstall --cask wine-stable` first
  to satisfy GPTK's conflicts-with check. Rationale and verified baseline:
  `docs/research/wine-migration.md` at the tag
  `archive/pre-redesign-2026-09-23`.
  `configure.py` defaults `WINEPREFIX` to `<worktree>/.wine-lane`
  (auto-created, gitignored) so concurrent worktrees don't serialize on each
  other's wineserver; the `mwld` link step still serializes machine-wide
  regardless (`tools/wine_link_lock.py`).
- **Windows, native.** `mwccarm.exe` / `mwldarm.exe` run natively on Windows;
  no Wine or other runner is needed ([`BUILD.md`](../BUILD.md) § Per-OS
  prerequisites). Optional: [faster builds with Defender
  exclusions](setup/windows-build-speed.md).
- **Linux (x86-64):** `wibo` (`0.6.16`) is auto-downloaded and runs the Win32
  compiler; no manual step.

## 5. First build

```bash
python tools/configure.py eur    # writes build.ninja, verifies baserom SHA-1
ninja sha1                       # builds the ROM and compares it with yours
```

The first run downloads `dsd`, `mwccarm`/`mwldarm` and, on Linux, `wibo`, so it
takes longer than later ones. `objdiff-cli` follows with the first `ninja report`. Repeat
`configure.py` for `usa` and `jpn` as needed, and re-run it whenever new
`.c` files land in `src/` from another checkout's work, or the linker errors with
"`.o` not found".

## 6. Confirm the 3-region baseline

```bash
python tools/gate3.py --scope all --clean --log ../gate.log
```

This rebuilds all three regions, verifies that each `ninja sha1` is
byte-identical, and runs the project's own checks and the full `pytest -q tests`
suite. Without `--clean` it can reuse old objects, and if you changed nothing since,
it skips a region that already passed at this commit. A diverging region is a real
break, not an expected artifact. `dsd`'s module and symbol checks are separate: `ninja check` runs them
for the configured region. The gate is the command
`AGENTS.md` § Evidence names as the merge gate for any build-path change;
see there for what evidence a given change actually needs. `--log` writes the
transcript itself, so never pipe the gate; the log's last line,
`gate3: GATE EXIT <n>`, is the exit status it returned.

## After setup

Read [`AGENTS.md`](../AGENTS.md) for how work gets assigned and accepted, then
[`docs/state.md`](state.md) for the owner's standing decisions. What is in
flight comes from `python3 tools/fw.py status` and git.
