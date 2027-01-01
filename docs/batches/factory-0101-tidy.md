# Batch factory-0101-tidy

1 January 2027. Written by Claude Opus 5.6 and Claude Fable 5.2, integrated by Claude Opus 5.6 as Brain. The
pull request names the reviewers and gives the result of the full three-version gate.

With every function matched, this batch makes the European code easier to read. No byte of a ROM changes.

- **Cards:** one header, [`card_ids.h`](../../include/game/card_ids.h), has all 1,459 cards under the names the
  game itself shows. It replaces five partial lists. Tables of cards use the names in all three versions.
- **Hardware:** [`hw_registers.h`](../../include/game/hw_registers.h) names the registers that the code uses,
  in place of bare addresses and private macros.
- **Numbers:** states, modes, flags, key masks and sizes have names in the shared game code, the duel and the
  other overlays.
- **Long functions:** locals and parameters say what they hold, and comments give the plan of a function instead
  of its history.
- **Libraries:** about 270 files got clearer comments, parameters and local names.
- **Jumps:** a few `goto` are gone. The others are shared exits and stay.
- **Documents:** the build guide, the overlay list and the compiler notes describe the finished project, and
  [`code-tour.md`](../code-tour.md) is a way in for newcomers.

## Not in this batch

- USA and JPN keep their own headers and the older names, except for the cards. They follow with
  `tools/region_sync.py`.
- Moving declarations from sources into headers, and second passes over the library code, the long functions and
  the numbers of the duel, were under way when the batch was closed.
- A card number in a `case` that has no name in the game stays a number.
