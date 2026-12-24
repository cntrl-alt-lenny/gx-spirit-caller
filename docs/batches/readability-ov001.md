# Readability: overlay 1 (EUR)

The same work as in [`readability-ov000.md`](readability-ov000.md), on the smallest overlay. Names,
types, constants, comments and files only: the ROM has the same bytes as before.

## What it is

Row 12 of the scene table (`data_020c4204`), ロゴ (logo): the logos when the game starts. Two pairs
of pictures come one after the other, one picture for each screen. Each pair fades in for 60
frames, stays for 120 and fades out for 60; no key ends it early.

| `SharedState.version` | First pair, upper / lower screen | Second pair |
|---|---|---|
| 0, Japan | `konamilogo256` / none | `yuugilogo1_256` / `yuugilogo2_256` |
| 1 and 2, America and Europe | `nintendo` / none | `konamilogo256` / none |

`func_02006394` sets the version from the last letter of the game code: J, E or P.
`nintendo` says "Licensed by Nintendo"; `yuugilogo1_256` names the author of the manga, and
`yuugilogo2_256` the manga and its magazine. `/logo` also has `jpnlogo256`, which this overlay does
not load. The overlay runs on top of
overlay 0, which has the functions for the brightness.

## Names

All 6 functions and 9 objects have a name.

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov001_021c9d60` | `Ov001_InitLogos` | First step: clears the state and the video memory, makes both screens black | sure |
| `func_ov001_021c9f24` | `Ov001_LoadPictures` | Loads one pair of the table to BG0 of both engines | sure |
| `func_ov001_021ca074` | `Ov001_ShowFirstPictures` | Second step: loads the first pair, turns both screens on | sure |
| `func_ov001_021ca144` | `Ov001_UpdateLogos` | Third step: the fades, then the next pair | sure |
| `func_ov001_021ca2d8` | `Ov001_FinishLogos` | Last step: frees the two lists of sprites, and with `func_02006918` what is left on the heap | sure |
| `func_ov001_021ca2f8` | `Ov001_RunLogoScene` | In the scene table; calls the steps | sure |
| `data_ov001_021ca348` | `gOv001_Pictures` | The table above, with an empty third pair in each row | sure |
| `data_ov001_021ca380` | `gOv001_NoPicture` | An empty path in that table | sure |
| `data_ov001_021ca384` | `gOv001_LogoSteps` | The four steps and 0 | sure |
| `data_ov001_021ca398`, `021ca3b0` | `gOv001_NintendoLogo`, `gOv001_KonamiLogo` | The paths | sure |
| `data_ov001_021ca3cc`, `021ca3e8` | `gOv001_YuugiLogo1`, `gOv001_YuugiLogo2` | The paths | sure |
| `data_ov001_021ca404` | `gOv001_EmptyPath` | What the lower path is compared with; a string without a name in the C file | sure |
| `data_ov001_021ca420` | `gOv001_Logos` | State, timer and pair | sure |

## One file

`src/overlay001/ov001_logos.c` has the whole overlay in place of nine files. The original was one
file as well, as far as the code shows:

- `Ov001_UpdateLogos` loads the address of `gOv001_Logos` twice, which mwccarm does only in the file
  that defines it, and only with a value (`= {0}`). The second name for that address,
  `data_ov001_021ca420_alias`, is gone.
- The compiler sorts the objects by size and puts the strings of the code behind them. That gives
  the order of the original: 1, 20, 21, 26, 27 and 27 bytes, then the empty string of
  `Ov001_LoadPictures`.
- The table of pictures now has real references to the paths, not numbers.

## Open

- `LOGOS_FADE` (10) in `Logos.state` waits for a fade of overlay 0; nothing sets it.
- `#pragma explicit_zero_data` is there for the empty path, which would be in `.bss` without it. How
  the original did that is not known.
