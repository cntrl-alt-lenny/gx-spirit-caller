# Calls that do not fit the function they call (EUR)

Branch `brain/1223-callers`, 23 December 2026. No function was newly matched; every touched object has the same bytes,
relocations and symbols as before. Overlays 8, 12, 15 and 16, USA and JPN were left alone.

A script compared each call in our C files with our own definition of the function.

| | Before | Now |
|---|---:|---:|
| Calls with another number of arguments (functions) | 1,672 (582) | 793 (172) |
| Uses of the result of a `void` function (functions) | 396 (155) | 66 (47) |

"Before" is commit 6c7927dae.

## Corrected

The bytes stay the same in each case. For the last three groups that shows that the correction is possible, not always
that the original was written so.

- 66 functions give back the result of their last call, because their callers use it. `func_020139c4` and
  `func_020190ec` are among them.
- 76 functions returned the result of a `void` function, and nobody uses it: now `void`.
- 40 functions lose parameters that no caller passes and that they do not use.
- 122 calls left out an argument: the caller's own parameter, still in its register. In about 15 cases the function does
  not read it, so nothing proves that it was passed.
- 36 functions passed a value on without declaring it as a parameter, though their callers pass it.
- 91 functions got an argument that was only left over: out of the calls.
- 125 functions get an argument that they do not use: now declared, as `unused`. The callers set it, except for
  `Ov017_HideEffectWindow`, `func_02049270` and `func_ov002_0220b7ac`, where it may only be left over. Two others were
  taken back after the review: `func_ov002_02206454` (third) and `func_0205190c` (fourth).

## Open

[`docs/ledger/call-mismatches.tsv`](../ledger/call-mismatches.tsv) has one line for each function and caller, with the
reason. Most need reading: which value is in the register there?

`tools/check_call_mismatches.py` finds these calls, and since the review also declarations that give a result to a `void`
function. 34 of those came from this work: 32 are corrected. Those of `func_02004fb8` in overlays 15 and 20 stay:
`ov020_quiz.c` only matches if that function has a result there, so it may have had one.

A structure that comes back through a hidden first parameter looks like this kind of fault, but is none:
`func_ov002_022a6e04`, `func_ov002_0229ea40`, `func_ov002_022a2a40`.
