# How a battle works in EUR overlay 2

`022627ac` calls `022cb96c[battleStep]`. Returning 1 resets state and advances.
Returning 0 allows waits or jumps. A null entry ends the loop. Last Turn shares this table.
Request 20 (`02262804`) sets `shortRoute`, entering at step 6, state 1 and stopping at 9 or later.

| Step | Function | What happens |
|---|---|---|
| 0 | 0225ac68 | Reset attacks and enter the Battle Phase, or skip to 13. |
| 1 | 0225ada4 | Choose an attacker and reset costs, or go to 12. |
| 2 | 0225b338 | Choose a monster or attack directly. Some effects let the opponent decide. |
| 3 | 0225bd4c | Check eligibility, save the field, then assess monster costs. Recheck after tributes. |
| 4 | 0225c0f8 | Pay for Gravekeeper's Servant and Toll. Replays skip paid costs. |
| 5 | 0225c1d8 | Save the field. Negation can jump to 11 via command 0x20. Recheck legality before declaration effects and during replies. |
| 6 | 0225ca60 | Record the attack, check copies, reveal hidden targets and refresh stats. |
| 7 | 0225d628 | Compare ATK against ATK or DEF, allow effects, recalculate and display damage. Save destroyed monsters, attacker first. |
| 8 | 0225e32c | Apply hits separately. Direct attacks skip monster effects in 9 and 10. |
| 9 | 0225e870 | Check both monsters' after-damage effects, then flip effects. |
| 10 | 0225ee48 | Resolve destruction from saved slots. Destinations include graveyard, removal and deck. |
| 11 | 02260ce0 | Check survivors and equipment. Return to 1, repeat at 2 or finish Last Turn's battle at 12. |
| 12 | 02261c44 | Resolve phase-end effects. Weather Report can restart at 0. |
| 13 | 02262738 | Clear Fairy Box links even after skips. |

`0225a66c` compares the snapshot with the field. A changed attacker restarts at 1.
Changed targets can prompt a replay at 2. During damage, `0225a874` checks only the
participants and their record counts.

## Dimension Wall in the original game

`021ab874` reads past both cards at index 2 (`022cd420 + 2 * 0x38 = 022cd490`).
It compares the source player with the first damage amount instead of the recipient
to choose a slot. The recipient still switches.

Against opponents, amounts above one mask the fault. For source player 1 and first amount 1,
slot 5 replaces the source slot. The display can omit damage and Relinquished can check
the wrong slot. Self-damage above one reverses this error. Whether either case occurs
in play is unknown. Both behaviours are preserved.

## Evidence and limits

`021aa558` copies stat +0x10 into the former `attr` field. `021c84f0` applies Demotion's
two-level reduction there. IDs missing from the EUR English data stay numeric.
Unwritten high bits in flip and damage events have no known effect.
