# Faults of the original game: USA and JPN, and players' reports

Documentation only, started from `main` at 388df66573. No source, configuration or tool changed.

**Result:** [`docs/original-bugs.md`](../original-bugs.md) has 53 new cases, 48 to 100. Case 48 came from the owner:
a player's video of the pack shop trick on a US cartridge.

| Cases | Where | What |
|---|---|---|
| 48, 55–65 | Only in USA and JPN | Faults that EUR no longer has |
| 49–54 | Confirmed in the code | In all three games |
| 66–68 | Likely faults | Code and card text disagree |
| 69 | Open questions | The daily reset clears too much |
| 70–73 | Reports explained | Players' reports without a fault |
| 74–92 | Confirmed in the code | Second hunt: 74–88 in duels, 89–92 in menus and story |
| 93–95 | Likely faults | Code and card text disagree, or one step was not traced |
| 96–98 | Open questions | No visible effect found |
| 99 | Confirmed in the code | Pack rarities can be learned before buying |
| 100 | Open questions | A trade saved on one console only |

## How they were found

- Of 9,247 functions named in both EUR and USA, 34 differ in size. All were read in both versions. JPN has the
  USA sizes in all 34, and 9,107 functions of equal size in USA and JPN have the same instructions.
- 9,022 functions of equal size in EUR and USA were compared by instruction. 31 differ. This gave cases 58 and 59
  and the last sentence of case 55.
- Players' reports from forums and cheat sites were traced in the code.
- For cases 74–98 the texts of 1,305 effect cards were compared with their code, cards that change the rules were
  tried against effects that count or wait, and the menus and story were read. Each claim was read again in the
  source before it was logged. The duel functions compared by instruction are the same in EUR, USA and JPN.
- Two reviewers tried to disprove cases 74–98. None fell. Ten were reworded.
- The EUR pack shop was searched for another way to free packs. None was found: every step that changes an order
  also selects that pack and adds the price up again.

## Not proved

- Nothing was run. Case 48 is the only one seen in the game.
- Cases 49, 52, 53, 57, 60, 63, 64, 66, 77, 88, 93, 96, 97 and 100 state in the text what is missing.
- Not reproduced from the code: the reported freeze of The Winged Dragon of Ra, a duelist list that is not
  refreshed on weekend mornings, and a missed effect of Ra after Premature Burial.
- The code of other Yu-Gi-Oh! games was not compared.
- Cases 4 and 42 may describe the same fault. They were left as they are.

[`region-differences.md`](region-differences.md) already listed several of these differences without the effect on the player.
