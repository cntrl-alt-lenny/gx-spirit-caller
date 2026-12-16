# Batch factory-1215-night

Factory night 11, 15 to 16 December 2026, EUR only. Lanes ran GPT 6.3 Astra
(low, medium, high) and Gemini Neon (low). Brain integrated them.

## Done

| | Before (`a76c0f0bd`) | After |
|---|---:|---:|
| Natural-C, EUR `.text` | 1,666,350 / 2,385,948 B (69.84%) | 1,961,682 / 2,410,024 B (81.40%) |
| Reference baseline lines | 5,874 | 5,729 |

- **460 functions newly in C.** 321 replace a `.s` file; the rest come from
  the code recovered below.
- **Overlay 0 hidden code (`5008def8b`).** 24,076 B at `0x021af7d0` to
  `0x021b55dc` were filed as `.rodata` but are 145 functions. They are now
  in `.text`. The false data symbols in that range are gone from
  `symbols.txt`, and references to those addresses elsewhere now name the
  overlay that really holds the target. This enlarged the `.text` total.
- **23 overlay 0 functions named (`d429a0ccb`)** behind 102 calls that had
  no resolved module.
- **`func_02020ff8` split (`c2b27650c`)** into `func_02020ff8`,
  `func_02021008` and `func_02021018`, all C. The old `.s` held all three.
- **Nine data files define each symbol separately,** using
  `#pragma explicit_zero_data on` so zero words stay in `.data`.
- `tools/park_class_map.tsv` gains `reference-fidelity`: the bytes match but
  a pool word or call names the wrong symbol.

## Ledger

1,973 rows added (485 shipped, 1,488 parked). Every row from `main` keeps its
place. 13 old rows for `func_02020ff8` change `text_size` from 108 to
`unknown`, because 108 was the three functions together.

464 distinct functions have a shipped row. Four were then put back to `.s`
and have a later parked row:

- `func_02024024`, `func_020244e8`, `func_02024574`: the original loads one
  symbol from two pool words, and no honest C found does that.
- `func_02090330`: the table's fields are separate symbols in the original.

`func_020828b4` was put back and later matched again with correct symbols.

## Checked

The first full gate passed at `c4c3ba0d6`. After the review fixes, at
`d361ff0c1`:

```text
$ python tools/gate3.py --scope all --log <log>      (exit 0)
11162 [eur] SHA1 PASS
36760 [usa] SHA1 PASS
62359 [jpn] SHA1 PASS
62399 1328 passed, 17 skipped, 132 subtests passed in 20.89s
62402 ==================== GATE PASS ====================
62403 gate3: GATE EXIT 0
```

Later commits change only `docs/`. `check_delink_dupes.py`,
`check_fake_matches.py`, `check_references.py` and `check_baseline_growth.py`
(0 added) print `OK`. `validate_attempts.py`: 0 errors.
`check_match_invariants.py --version eur`: `0 error(s)`, warnings only.

## Review fixes

Both reviews first said FIX FIRST; both now say PASS at `d361ff0c1`.

- 15 calls into the recovered overlay 0 code named overlay 2, 6, 7 or 10.
- `data_020ff920` and `data_020ff924` were swapped in the object. The
  post-link literal patcher hid it.
- Ten files had casts varied only to steer the compiler; now typed pointers.
- Four overlay 0 files moved from `legacy_sp3` to the default compiler.
- Contradictory declarations between new files, and one transcribed struct
  copy.

Follow-ups: empty-parens externs (40 files) and older `void` definitions whose
result is used (about 50 declarations); `ninja check` fails on 681 symbol names,
none in a file this batch changed.

## Not checked

The optional `dsd dis` command crashes while processing `main`, so the
recovered overlay 0 code was checked through objdump, the delinked objects
and the ROM rebuild.

## Failed or blocked

1,488 parked rows, each a try that did not match. The largest class with a
known cause is 37 unsolved functions that load one symbol from two pool
words: about 40 source shapes, on every compiler version in the toolchain,
do not reproduce it.

Batch `factory-1215-night`, seat Worker.
