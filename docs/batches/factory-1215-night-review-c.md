# factory-1215-night: Verifier review (C source)

First review: `c4c3ba0d6` (base `a76c0f0bd`), the 460 new C files: FIX FIRST.
Re-review: `d361ff0c1`, the whole delta.

**Verdict for `d361ff0c1`: PASS.** All five findings are resolved and the fixes
introduce nothing wrong. This covers the C only; the ROM gate at this commit is
separate.

## Commands at `d361ff0c1`

After `configure.py eur` and a fresh `ninja delink`:

- `fastmatch.py eur`: 468 at 100% (the 460, plus eight older files the fixes
  touched), exit 0.
- `check_fake_matches.py`, `check_delink_dupes.py`: OK.
- `check_match_invariants.py --version eur`: 0 errors, 14146 warnings, exit 1,
  as before. Not compared with main.

First review also ran: banned-construct scan, symbol names, clang, prototypes,
instructions against the old `.s` (413 same, nine differ in spelling, 38 not
comparable), over 55 files read.

## Findings

### 1. BLOCKER, RESOLVED: overlays 11, 12 and 13 call overlay 2, not overlay 0

Overlays 0 and 2 share addresses; these three load with overlay 0. The matcher
compares addresses, so the wrong name still scores 100%.

`func_ov002_021b1200` should be `func_ov000_021b1200`:

- `src/overlay011/func_ov011_021cb574.c:24,60`
- `src/overlay012/func_ov012_021ca964.c:26,68`
- `src/overlay013/func_ov013_021ca42c.c:22,59`

`func_ov002_021b3774` should be `func_ov000_021b3774`:

- `src/overlay011/func_ov011_021cd754.c:16,54`
- `src/overlay011/func_ov011_021cd940.c:25,69`
- `src/overlay012/func_ov012_021c9e1c.c:11,34`

Fixed in C and in the relocations, with nine more calls of the same kind. A scan
finds none left in overlays 11 to 13.

### 2. SHOULD FIX, RESOLVED: casts varied to steer the compiler

One pointer got a different cast at each call to force a reload. Pointer
parameters now match without casts in all ten:

- `src/main/func_02005374.c`
- `src/overlay005/func_ov005_021adf3c.c`, `func_ov005_021b0b30.c`
- `src/overlay014/func_ov014_021b2fb8.c`, `func_ov014_021b3938.c`
- `src/overlay016/func_ov016_021b3b14.c`, `func_ov016_021b5544.c`,
  `func_ov016_021b83a0.c`
- `src/overlay017/func_ov017_021b7740.c`
- `src/overlay019/func_ov019_021b4660.c`

### 3. SHOULD FIX, RESOLVED: wrong compiler version, overlay 0

Now plain `.c`, like their neighbours; the first three use a 36-byte buffer.

- `func_ov000_021b3004`, `func_ov000_021b318c`, `func_ov000_021b31c0`
- `func_ov000_021b2208`

### 4. SHOULD FIX, RESOLVED: new files contradict each other

- `func_0201bf80`, `func_ov011_021cf358`: now return the value callers use.
- `func_ov000_021b3ac0`, `func_ov000_021b37f8`: callers now use the out pointer.
- Argument counts now agree for `func_ov000_021b31c0`, `func_0201c5b4`,
  `func_ov000_021b0f3c` and `func_02005374`.

The inline helper in `func_ov012_021c9da0` is honest. The original copies a
returned point out of a temporary, and the helper does that copy. A hand-written
temporary does not match.

### 5. SHOULD FIX, RESOLVED: transcribed struct copy

`func_0201c5b4` now uses a struct assignment.

### 6. NOTE, open unless marked

- About 50 declarations use results of older `void` functions, which look wrong.
- 40 files (was 46) have empty-parens externs, mostly for older thunks with invented
  parameters.
- Fitted shapes: `func_02027048`, `func_020988a8` (block-scope externs);
  `func_ov005_021aa4d0`, `func_0203b3b8` (commas); `func_ov002_022a86ec`
  (`switch` on a comparison); `func_ov006_021bc45c`, `func_ov006_021bcb94`,
  `func_ov002_02267fd4`, `func_ov002_021e3dac` (empty `if`).
- Resolved, unused locals: `func_0203bdec`, `func_02044cb8`,
  `func_ov002_02213b28`, `func_ov006_021ca6f4`.
- Resolved: `func_02044cb8` now explains the address it adds to a time.
- `func_020988a8`, `func_0209a534` hard-code shared-work addresses. Acceptable.
- New, harmless: `func_ov000_021b3804` declares `func_ov000_021b3ebc` with `int`
  parameters; the definition has `short`.
- `factory-1215-night.md` still quotes the gate at `c4c3ba0d6`. Update it.

## Not verified

USA and JPN; ROM link and SHA-1. About 400 files were checked by script only.
