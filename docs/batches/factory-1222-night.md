# Batch factory-1222-night

Factory night 13, 22 to 23 December 2026, EUR only. Claude Opus 5.6, Claude
Sonnet 5.6 and GPT 6.3 Astra ran the lanes. Brain integrated them. The owner
approved each of the four merges below.

## Done

| Step | Natural-C, EUR `.text` |
|---|---:|
| Before (`e476d3371`) | 2,121,994 / 2,410,024 B (88.05%) |
| Main batch | 2,316,736 / 2,410,024 B (96.13%) |
| Proven objects | 2,369,748 / 2,410,024 B (98.33%) |
| Compiler versions | 2,377,030 / 2,410,024 B (98.63%) |
| Overlay 4 Wi-Fi settings, larger total | 2,512,692 / 2,551,212 B (98.49%) |

- **Larger total.** 1,029 functions of overlay 4 (141,188 B in EUR) were filed
  as `.rodata`. They are Nintendo's Wi-Fi Connection settings with the AOSS and
  WARPSTAR clients. They now count, in all three regions, so the last line is
  not comparable with the ones above it.
- **Proven objects.** `check_references.py` accepts base + offset for an inner
  label only inside the objects listed in `config/eur/proven_objects.txt` (19,
  each confirmed by a Verifier in the original code). `AGENTS.md` protects the
  list.
- **Compiler versions.** `.legacy_sp3.c` now compiles with 1.2/sp4 and
  `.thumb.c` with 1.2/base. Every older file of both tiers gives the same
  object in all three regions. `.sp1p2.c` (2.0/sp1p2) is a new tier. The
  evidence is in [`compiler-quirks.md`](../compiler-quirks.md).

## Models

Twelve functions solved on earlier nights, twelve that had resisted, and
twelve small new ones (eleven in two of the runs):

| Model and effort | Solved before | Had resisted | Small new | Mean cost |
|---|---:|---:|---:|---:|
| Opus 5.6 xhigh | 11 | 2 | 12 | $1.53 |
| Opus 5.6 high | 10 | 0 | 12 | $1.45 |
| Opus 5.6 medium | 7 | 0 | 12 | $1.26 |
| Opus 5.6 low | 6 | 0 | 12 | $1.16 |
| Sonnet 5.6 xhigh | 3 | 0 | 11 of 11 | $0.95 |
| Sonnet 5.6 high | 5 | 0 | 11 of 11 | $0.82 |
| Sonnet 5.6 medium | 4 | 0 | 12 | $0.55 |
| Sonnet 5.6 low | 2 | 0 | 12 | $0.44 |

Sonnet low suits small, simple functions; Opus xhigh suits hard ones.

## Checked

Each step passed `python tools/gate3.py --scope all` before its merge. The
gate of the published head is in the pull request. Independent Verifiers
reviewed every step; their findings were fixed before the merges. The last
small corrections were checked by the gate, not reviewed again.

| Check | Result |
|---|---|
| Reference baseline lines | 5,726 before, 5,472 after, 0 added |
| `validate_attempts.py` | 0 errors; the base ledger comes first, unchanged |

`_ull_mod` stays in `func_020b3814.s`: its baseline entry names the file, and
a renamed file counts as a new entry.

## Follow-ups

| Item | Detail |
|---|---|
| Eleven Thumb functions | `func_ov004_021de638`, `021de6f4`, `021dece4`, `021ded68`, `021e0ff4`, `021e1410`, `021e15a4`, `021e1674`, `021e1e14`, `021e2a90`, `021e2b14` (5,504 B): possible since the tier moved to 1.2/base |
| Proven objects, candidates | `02208f78`, `0220971c`, `02209828` would replace member aliases in overlay 4; each needs a Verifier's ruling |
| `fastmatch.py`, Thumb | False `DIFF` for some literal pools; Thumb call relocations are not compared |
| USA and JPN | The new C of the Wi-Fi settings is EUR only |
