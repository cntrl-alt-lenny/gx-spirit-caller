# Batch factory-1224-duel

24 and 27 December 2026. GPT 6.3 Astra wrote the changes, Gemini reviewed them,
Brain integrated them. The owner lets Brain merge batches that pass.

## Done

| Functions with a real name | Before (`34a5ddd1a`) | After (`620d8eb93`) |
|---|---:|---:|
| EUR | 6,715 of 11,019 | 9,254 of 11,019 |
| USA | 6,714 of 11,018 | 9,247 of 11,018 |
| JPN | 6,714 of 11,018 | 9,247 of 11,018 |

- **The duel (overlay 2) is readable:** battle, turn loop, chains, summoning,
  shared card effects, screen and computer player use named fields, card names
  and command names. [`duel.md`](../duel.md) explains how it works.
- **Shared code (`src/main`):** named fields and real pointer types.
- **Prototypes:** a script gave the EUR prototypes the parameter names of the
  function's definition.
- **Calls:** the gate now fails when a call no longer fits the function it
  calls (`tools/check_call_mismatches.py --check`).
- **Bugs of the original game:** [`original-bugs.md`](../original-bugs.md).
- **USA and JPN** follow EUR. Files that are a region's own code were adapted
  by hand. `proven_objects.txt` changed only where it quotes a function's name.
- **Tool fault corrected:** `port_to_region.py` missed a second named function
  in the same file.

Natural C is unchanged: 99.18% in EUR, 99.10% in USA and JPN.

## Checked

`python tools/gate3.py --scope all` at `620d8eb93`: `[eur]`, `[usa]` and
`[jpn] SHA1 PASS`, 1,686 tests passed, 17 skipped, `GATE PASS`. The gate of the
published tree is in the pull request.

Five reviews of the EUR work rejected it for names, types and comments. The
corrections were made, then reviewed again.

## Follow-ups

| Item | Detail |
|---|---|
| `func_02007218` | Proposed name `Save_NextLastMetNumber`; the regions share the file and the header, so it has to be renamed by hand |
| Pointers and numbers | 1,383 findings of `check_call_mismatches.py --list` in EUR when the corrections were made |
| Names | 1,765 EUR functions still have an address as their name |
