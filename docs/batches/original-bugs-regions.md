# Faults of the original game: USA and JPN, and players' reports

Documentation only, started from `main` at 388df66573. No source, configuration or tool changed.

**Result:** [`docs/original-bugs.md`](../original-bugs.md) has 26 new cases, 48 to 73. Case 48 came from the owner:
a player's video of the pack shop trick on a US cartridge.

| Cases | Where | What |
|---|---|---|
| 48, 55–65 | Only in USA and JPN | Faults that EUR no longer has |
| 49–54 | Confirmed in the code | In all three games |
| 66–68 | Likely faults | Code and card text disagree |
| 69 | Open questions | The daily reset clears too much |
| 70–73 | Reports explained | Players' reports without a fault |

## How they were found

- Of 9,247 functions named in both EUR and USA, 34 differ in size. All were read in both versions. JPN has the
  USA sizes in all 34, and 9,107 functions of equal size in USA and JPN have the same instructions.
- 9,022 functions of equal size in EUR and USA were compared by instruction. 31 differ. This gave cases 58 and 59
  and the last sentence of case 55.
- Players' reports from forums and cheat sites were traced in the code.

## Not proved

- Nothing was run. Case 48 is the only one seen in the game.
- Cases 49, 52, 53, 57, 60, 63, 64 and 66 state in the text what is missing.
- Not reproduced from the code: the reported freeze of The Winged Dragon of Ra, a duelist list that is not
  refreshed on weekend mornings, and a missed effect of Ra after Premature Burial.
- Reports about other Yu-Gi-Oh! games were used as hints only. Their code was not compared.
- Cases 4 and 42 may describe the same fault. They were left as they are.

[`region-differences.md`](region-differences.md) already listed several of these differences without the effect on the player.
