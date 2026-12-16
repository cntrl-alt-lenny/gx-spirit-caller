# Factory 1215 night: structural review (EUR)

Final verdict for `d361ff0c1`: **PASS**. Base `origin/main` (`a76c0f0bd`).
Scope: structure only. The first review (`c4c3ba0d6`, FIX FIRST) is kept below.

## Re-review at `d361ff0c1`

| Finding | State | Evidence |
|---|---|---|
| BLOCKER 1 | Resolved | Object has `data_020ff920` at 0, `data_020ff924` at 4; the post-link patcher rewrites 4 words, not 6 |
| SHOULD FIX 2 | Resolved | All 15 relocations name overlay 0; no EUR file outside the owning overlays uses the old names |
| SHOULD FIX 3 | Resolved | `func_ov000_021b2f64(const char *name)` |
| NOTE 4 | Open | Already so on main |
| NOTE 5 | Open | 681 symbol-name failures, none from finding 1 |
| SHOULD FIX 6 (new) | Open, not blocking | Below |

**SHOULD FIX 6: ledger tier of four functions.** `func_ov000_021b2208`,
`_021b3004`, `_021b318c` and `_021b31c0` now build with the default compiler.
`docs/ledger/attempts.tsv` (lines 18336, 18356, 18360, 18414) ships them only as
`legacy_sp3`, and the next line parks `default`. Append four default `shipped`
rows.

Sweep of relocations from main, ov001, ov003, ov004 and ov011-ov013 into the
recovered range: all calls name overlay 0 at a function start, and the 21 loads
naming other overlays match their stored or passed overlay ids.

| Check | Result |
|---|---|
| `gate3.py --scope eur --no-tests --log` | `[eur] SHA1 PASS`, `check_references: OK`, `GATE PASS`, `GATE EXIT 0` |
| Delink, fake-match, ledger and baseline checks; `dsd check modules` | exit 0 each |
| `check_match_invariants.py --version eur` | exit 1: 0 errors, 14146 warnings |
| Delinks delta | four path-only edits |

## First review: commands at `c4c3ba0d6`

| Check | Result |
|---|---|
| `gate3.py --scope eur --no-tests --log` | `[eur] SHA1 PASS`, `check_references: OK`, `GATE PASS`, `GATE EXIT 0` |
| `dsd check modules --fail` | exit 0 |
| `check_delink_dupes.py`, `check_fake_matches.py`, `validate_attempts.py`, `check_baseline_growth.py --base origin/main` | exit 0 each |
| `check_match_invariants.py --version eur` | exit 1: 0 errors, 14146 warnings (main 13999; same 9 `orphan_extern`, the rest placeholder names) |
| `mwldarm` alone, compared with the patched `arm9.bin` | 6 words differ, 2 caused by this batch (finding 1) |
| Scripted: overlay 0 disassembly, overlay co-residence, delinks and ledger diffs | below |

## First review: findings

**BLOCKER 1: `src/main/data/data_020ff920.c:22-28`, two symbols swapped.**
The compiler emits `data_020ff924` at offset 0 and `data_020ff920` at offset 4;
the original has the reverse. The linker therefore writes 0x020ff924 at
0x02047fac (should be 0x020ff920) and 0x020ff928 at 0x020489f4 (should be
0x020ff924). SHA-1 passes only because `patch_module_literals.py` overwrites
both words after linking. Main linked correctly. Defining
`data_020ff924` before `data_020ff920` gives the right order. The other
eight split files are correct.

**SHOULD FIX 2: 15 calls to four recovered functions still name other overlays.**
`func_ov000_021b1200`, `_021b2f64`, `_021b3774` and `_021b3804` have no recorded
caller. Their callers point elsewhere in `relocs.txt`:

| Caller | Address | Recorded module |
|---|---|---|
| ov011 | 021cb798; 021cd744; 021cd91c, 021cdb60 | 2; 6; 2,10 |
| ov012 | 021cab34; 021c9eec | 2; 2,10 |
| ov013 | 021ca548 | 2 |
| main | 0201bbb4, 0201bc5c, bc7c, bc88, bcb0, bcbc, bce4, bcfc | 7 |

Overlays 2 and 6 overlap 11, 12 and 13 in memory, and 10 overlaps overlay 0,
which those three already call. Main passes `"SYSMSG_GOHOME"` to a function
recorded as an overlay 7 static initialiser; overlay 0's version formats
`"/BSC/%s.bysc"`. Six new files inherit wrong names: `func_ov011_021cb574.c`,
`_021cd754.c`, `_021cd940.c`, `func_ov012_021c9e1c.c`, `_021ca964.c`,
`func_ov013_021ca42c.c`; also the older `func_ov011_021cd700.c`,
`func_0201bba4.c`, `func_0201bc3c.c`. Two pruned baseline lines (021cd754,
021cd940) were "resolved" to the wrong `func_ov002_021b3774`. `check_references.py`
trusts `relocs.txt`.

**SHOULD FIX 3:** `func_ov000_021b2f64.c:7` takes `int index`; it is a file name.

**NOTE 4:** `data_020c4204.s` rows for overlays 15, 18, 20 and 21 still name
overlay 0 or 9 symbols. Already so on main.

**NOTE 5:** `ninja check` fails on 683 symbol names; only finding 1's two
concern this batch.

## Confirmed

- **Overlay 0:** 145 functions tile 0x021af7d0-0x021b55dc exactly (24,076 B).
  Every word is reachable code or a loaded literal; no branch leaves its
  function; every call lands on a function start; data begins at 0x021b55dc.
- **Symbols:** 93 placeholders removed: 70 renamed at a function start, 23 inside
  functions. Two `.L_` labels became functions. No human-given name lost.
- **Re-pointed references:** all 102 calls have overlay 0 as the only function
  start. The 48 loads fit the overlay layout, and 14 match the overlay ids
  stored in `data_020c4204`. Four dropped relocations were not pointers.
- **Split:** all three `func_02020ff8` parts have separate callers; the 13 old rows'
  `unknown` is honest.
- **Ledger:** main's rows first and in order apart from those 13; 1,969 appended;
  four shipped-then-`.s` functions have later parked rows.
- **Delinks and scope:** 320 path-only flips, no gaps or overlaps; no USA, JPN,
  framework, binary or personal content.

## Not checked

USA and JPN builds, pytest, C quality.
