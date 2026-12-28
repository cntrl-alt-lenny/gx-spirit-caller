# Faults of the original game: players' reports

Documentation only, started from `main` at cd9cb59e00. No source, configuration or tool changed.

**Result:** [`docs/original-bugs.md`](../original-bugs.md) has 32 new cases, 147–178. Cases 48, 49, 52,
66, 104 and 129 have additions. Case 66 is now confirmed.

| Kind | Cases |
|---|---|
| Cards in a duel | 147–161, 173, 174 |
| Duels between consoles | 162–164 |
| Map, room and menus | 165–169 |
| Wrong texts | 170–172 |
| Reports that the code explains or contradicts | 175–178 |

## How they were found

- Reports were collected in English, Japanese, French, German, Italian and Spanish, also about the sister
  games on the same console. Each one was compared with the code.
- Players' reports led to cases 153, 154, 165, 172 and 175–178, and to the additions in 48, 49 and 66.
- The rest came from reading areas that no earlier batch had covered: every Spell and Trap Card not read
  before, unusual pairs of cards, duels between two consoles, the menus, and the European texts.
- Each find was read a second time in the source, and most went to reviewers who tried to disprove them. They
  corrected many, for example where a card is forbidden or a text allows two readings. Cases 155, 156, 170,
  171 and 175–177 had no such review.
- One find was dropped because it was already case 104.

## Searched without a find

About 500 further Spell and Trap Cards were read and hold. So do attack values above 65,535, both players
losing at once, several replacements for one card, and the surrender rules.

## Not proved

- Nothing here was seen in the running game.
- Several large forums refused to be read, so only search extracts of them were used.
- That a player's report and a fault in the code are the same thing is a reading, not a proof.
- The timing for cases 166–168 is a few frames, and was only read from the code.
