# Calls that do not fit the function they call (EUR)

Branches `brain/1223-callers` and `brain/1223-callers-2`, 23 and 24 December 2026. A script compared each call in our C
files with our own definition of the function. No function was newly matched; every touched object has the same bytes,
relocations and symbols as before. USA and JPN were left alone.

| | Before | First round | Now |
|---|---:|---:|---:|
| Calls with another number of arguments (functions) | 1,672 (582) | 793 (172) | 324 (41) |
| Uses of the result of a `void` function (functions) | 396 (155) | 66 (47) | 11 (5) |

"Before" is commit 6c7927dae.

## First round

For the last three groups the same bytes show that the correction is possible, not that the original was written so.

- 66 functions give back the result of their last call, because their callers use it.
- 76 functions returned the result of a `void` function: now `void`.
- 40 functions lose parameters that no caller passes and that they do not use.
- 122 calls left out the caller's own parameter, still in its register. About 15 of the functions do not read it, so
  nothing proves that it was passed.
- 36 functions passed a value on without declaring it as a parameter, though their callers pass it.
- 91 functions got an argument that was only left over: out of the calls.
- 125 functions get an argument that they do not use: now declared, as `unused`.

## Second round (main and overlay 2)

- Values set by no caller are gone from 14 functions. Two of them have 250 calls.
- About 90 calls get the value that stands in the register. In about 45 of them the function does not read it, so
  nothing proves that it was passed.
- About 45 functions of the tables of overlay 2 declare the second value and hand it on.
- 12 functions declare a value that their callers set.
- 39 callbacks and functions with several exits give nothing back.

## Declarations (main and overlay 2)

| | Before | Now |
|---|---:|---:|
| Another number of parameters | 327 | 128 |
| Empty brackets, though the function takes something | 111 | 1 |
| `void`, though the function gives a result | 426 | 1 |

114 of the 128 are `func_ov002_0229ade0`; the rest belong to calls in the ledger. The one `void` is
`func_ov002_0229ec04`, which returns a structure through a hidden parameter: no fault.

The definition decided, also where the bytes prove nothing. A review found 32 results that only the definition
claims: 6 are `void` now, 17 stand in the ledger as `unproved`, the rest are proved.

## Open

[`docs/ledger/call-mismatches.tsv`](../ledger/call-mismatches.tsv) has one line for each function and caller, with the
reason. Of the 324 calls, 223 are `func_ov002_0229ade0`, which reads three words as one structure: no fault. Most others
stand in other overlays.

`tools/check_call_mismatches.py --list` prints all. About 630 wrong declarations are left in other overlays, and 2,095
that say pointer where the definition says number, or the reverse. `get48bits_2` gives 64 bits, but no C matches yet.

`func_02004fb8` is `void`: its code sets no result and no caller uses one. `ov020_quiz.c` only matches if it, `func_02001d0c`
or `func_02001d68` is declared with a result there; the reason is not known.

A structure that comes back through a hidden first parameter looks like this kind of fault, but is none:
`func_ov002_022a6e04`, `func_ov002_0229ea40`, `func_ov002_022a2a40`.
