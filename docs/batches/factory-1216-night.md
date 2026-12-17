# Batch factory-1216-night

Factory night 12, 16 to 17 December 2026, EUR only. Twelve lanes ran
Claude Opus 5.5 through the `claude` CLI and two ran Gemini 4 Neon through
`agy`. Brain integrated them.

## Done

| | Before (`2eb3d5525`) | After (`dcce4388c`) |
|---|---:|---:|
| Natural-C, EUR `.text` | 1,961,682 / 2,410,024 B (81.40%) | 2,121,994 / 2,410,024 B (88.05%) |
| Reference baseline lines | 5,729 | 5,726 |

**131 functions newly in C,** each replacing a `.s` file (160,312 B; 112
default, 7 `legacy`, 12 `legacy_sp3`). 121 were integrated at `7118473f1` and
10 later ships at `fa8125b41`. `func_02060520` and `func_ov004_021d1b08` now
name the real data targets where the `.s` used a base symbol plus an offset,
so their 3 `wrong-target` baseline lines went (`71c17d064`).

| Effort | Engine | Matched / tried | Note |
|---|---|---:|---|
| High | Claude Opus 5.5, high | 77 / 249 | Only High lanes got retries after 02:47 |
| Medium | Claude Opus 5.5, medium | 47 / 173 | Includes Low's 4 / 15: lanes O1-O2 moved from Low to Medium at 23:49. Retries stopped at 02:47 after 0 / 23 |
| Neon | Gemini 4 Neon, high | 7 / 32 | |
| All | | 131 / 454 | Pool used up by about 03:54 |

## Ledger

1,017 rows added (131 shipped, 886 parked). The base ledger is a byte-exact
prefix of the new one. Each function has one `shipped` row with its file's
tier, `match_pct` 100 and the `symbols.txt` size. None was put back to `.s`.

## Checked

Full gate at `dcce4388c`; later commits change only `docs/`:

```text
$ python tools/gate3.py --scope all --log <log>      (exit 0)
11995 [eur] SHA1 PASS
12037 [usa] SHA1 PASS
12079 [jpn] SHA1 PASS
12119 1328 passed, 17 skipped, 132 subtests passed in 22.24s
12122 ==================== GATE PASS ====================
12123 gate3: GATE EXIT 0
```

| Check | Result |
|---|---|
| Gate `STALE` lines | None |
| `check_delink_dupes.py` | `OK (81 delinks.txt, no duplicate .text addresses)` |
| `check_fake_matches.py` | `OK` |
| `check_baseline_growth.py --base 2eb3d5525` | 0 added, `OK` |
| `validate_attempts.py` | 20,774 rows, 0 errors; `shipped-with-C-lever` 31 and `shape_conflicts` 66, as on `main` |
| `check_match_invariants.py --version eur` | `0 error(s)`, warnings only |
| `python -m pytest -q tests` | 1328 passed, 17 skipped |

## Review fixes

Both reviews are in [`factory-1216-night-review.md`](factory-1216-night-review.md).
The early one said FIX FIRST (four should-fix items, no blockers).

| Commit | Fixed | Kept, with a comment |
|---|---|---|
| `1a458d9ac` | One prototype for `func_ov016_021b7504` in three ov016 files and its definition; `func_ov016_021b7230` declared `void (void *)`; int-for-pointer casts dropped | `021b7230` int row cursor |
| `1a458d9ac` | `Task_PostLocked` declared `void *(int, int, int)` in `ov010_021b72c0` and `ov020_021aaeac`; size casts dropped | One int local in `021aaeac` (`func_02004fb8`/`fe8` take int) |
| `1a458d9ac` | `func_ov009_021ad214`: real five-parameter prototype, unused fifth parameter on the definition | |
| `1a458d9ac` | `ov006_021b6898`: plain `self + 0x62a0` | Raw-offset views in `ov004_021d1b08`, `ov022_021aadf0`, `ov003_021cd7dc` (member forms do not match) |
| `dcce4388c` | `ov002_02276bb8`: `func_ov002_021b947c` declared as defined; punned `(Selection *)self` dropped | Raw-offset views in `func_0200a7a4` and `ov002_022470c4` (65.7%, 15.6%, 77.1% otherwise) |

## Follow-ups

| Item | Detail |
|---|---|
| `Task_PostLocked` | Defined `int (void *, int, int)`; about 32 callers use `void *(int, int, int)` |
| `include/game/prototypes.h` | Generated and stale |
| Retypes | `func_ov016_021b60cc`, `func_02004fb8`, `func_02004fe8` |
| Old `void` definitions whose results are used | `func_020139c4`, `func_020454cc`, `func_02068d98`, `func_ov002_021b30ac`, `func_ov002_021c229c`, `func_ov020_021ab8f8` to `_021abb94`; `func_ov002_021afbc4` returns `void *` but is used as a count |
| Old callers contradicting new definitions | Review finding 6, for example 7 callers declare `func_ov002_021b947c(void)` |
| Missing unused parameters | Review finding 7, plus `func_02020b78` and `func_ov002_021c84e0` |
| Variadic declarations | 82 EUR `extern` lines declare 18 non-`printf` functions with `...` (39 for `func_020a978c`); undefined behaviour, as in finding 3 |
| Review notes 9, 11-14 | Local retypes, empty-parens externs, `u16`/`u32` key, `Rect` extern, `(void *)3` |

## Not checked

USA and JPN source (unchanged; both ROMs pass SHA-1), `ninja check` and
`dsd dis`. The early review built nothing; its fixes were tested by the fixer
and pass the full gate.

## Failed or blocked

| Class | Detail |
|---|---|
| Parked | 886 rows, 183 functions not matched; largest classes `reg-alloc-instr-scheduling` (351 rows) and `reg-alloc` (165) |
| Data splits needed | 43 parked rows at 99.5% or more. 13 drafts matched every byte but failed the reference check: 4 named a symbol no object defines (`data_02101dfc`, `data_02102b04`) and 9 named a larger array plus an offset (for example `data_ov002_022cd300+0x10` for `data_ov002_022cd310`). Splitting those data arrays, as night 11 did with `#pragma explicit_zero_data on`, would land them |
| `volatile` | 28 drafts matched only with `volatile` outside hardware registers |
| Lane restart | From 01:47 to 02:00 about 6 in-flight tries were lost; no shipped work |

Batch `factory-1216-night`, seat Worker.
