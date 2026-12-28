# Faults of the original game: other areas

Documentation only, started from `main` at 9288555e65. No source, configuration or tool changed.

**Result:** [`docs/original-bugs.md`](../original-bugs.md) has 34 new cases, 101–134, from areas that the
earlier batches had not searched.

| Area | Cases |
|---|---|
| Deck editor, closet, lists and tutorials | 101–104, 111 |
| Duel rules | 105–107 |
| Wireless and Wi-Fi play | 108–110, 113, 116 |
| Saving | 112, 117 |
| Texts and data files | 114, 115, 118–121, 134 |
| The computer opponent | 122–128 |
| The exam, the story and the calendar | 129–133 |

## How they were found

- Each area was read on its own, with the callers and guards of every suspect function. A find was logged
  only after it had been checked in the source a second time.
- Texts were compared between the five European languages: placeholders, numbers in card texts, exam
  questions and Yes/No answers. Decks, puzzles and reward lists were read from the extracted files.
- For case 112, a model of the save functions was run through 1,024 combinations of two power cuts.
- Cases 101–128 were then given to reviewers who tried to disprove them. None fell, but about half needed a
  correction, which is in the text. The word filter that refuses "Dragon" (134) turned up that way. Cases
  129–134 had no such review.

## Not proved

- Nothing here was seen in the running game. That includes the stop in case 101, the missing picture in case
  109 and the endless choice in case 122.
- How often the rare cases happen (107, 109, 112, 122) is not known.
- The functions were read in the EUR source. The duel functions behind cases 105–107 and 122–128 were also
  compared with the USA and JPN copies. Some menu and save functions differ there in a few lines that were not
  looked at one by one.
