# Faults of the original game: players' reports

Documentation only, started from `main` at cd9cb59e00. No source, configuration or tool changed.
Later combined with `main` at 75e69b21c5, which had used 147–161 for other cases, so these were renumbered.

**Result:** [`docs/original-bugs.md`](../original-bugs.md) has 32 new cases, 162–193. Cases 48, 49, 52,
66, 104 and 129 have additions. Case 66 is now confirmed.

| Kind | Cases |
|---|---|
| Cards in a duel | 162–176, 188, 189 |
| Duels between consoles | 177–179 |
| Map, room and menus | 180–184 |
| Wrong texts | 185–187 |
| Reports that the code explains or contradicts | 190–193 |

## How they were found

- Reports were collected in English, Japanese, French, German, Italian and Spanish, also about the sister
  games on the same console. Each one was compared with the code.
- Players' reports led to cases 168, 169, 180, 187 and 190–193, and to the additions in 48, 49 and 66.
- The rest came from reading areas that no earlier batch had covered: every Spell and Trap Card not read
  before, unusual pairs of cards, duels between two consoles, the menus, and the European texts.
- Each find was read a second time in the source, and most went to reviewers who tried to disprove them. They
  corrected many, for example where a card is forbidden or a text allows two readings. Cases 170, 171, 185,
  186 and 190–192 had no such review.
- One find was dropped because it was already case 104.

## Searched without a find

About 500 further Spell and Trap Cards were read and hold. So do attack values above 65,535, both players
losing at once, several replacements for one card, and the surrender rules.

## Not proved

- Nothing here was seen in the running game.
- Several large forums refused to be read, so only search extracts of them were used.
- That a player's report and a fault in the code are the same thing is a reading, not a proof.
- The timing for cases 181–183 is a few frames, and was only read from the code.
