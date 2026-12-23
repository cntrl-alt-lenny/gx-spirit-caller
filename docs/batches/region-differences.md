# Where the European code differs from the American and Japanese code

As of 23 December 2026. USA and JPN are the same as each other in all of them.
Names, addresses and offsets are the European ones; those of USA and JPN follow in brackets where they differ.

**The list is not complete:** at least 44 functions that differ are still assembly in USA. One of them,
`func_0201174c` (`02011730`), also returns 0 in EUR when `data_021040ac`+0xb88 is 3; USA has no such test.

## The game

- **Pack shop:** `func_020097f0` (`020097d4`). Under the condition of `func_0201a498`, packs 14 and 17 (bits 13 and 16) need
  a level (`data_02104f3c`+0x938) of at least 24 and 32 in EUR, of 11 and 18 elsewhere.
- **Duelist list:** `func_020117e4` (`020117b0`), table entry 10: at level 19, stage 3, EUR takes the second choice,
  otherwise the first; the others the reverse. "Level" and "stage" are our names for two numbers of the save data,
  not the player's own level.
- **Duel bonus list:** `func_ov002_022b0484` (`022b0348`): bonus 41 reads duel counter 5 in EUR, 6 elsewhere. Bonuses 21
  and 24 are refused from value 9 of `data_ov002_022cd73c`+0x228 on in EUR, from 10 on elsewhere.

## Text and pictures

- **Menu in a duel:** `func_ov002_022b26fc` (`022b25b8`), the page with level, missing points and money: the two level
  numbers are at x = 102 in EUR, at x = 98 elsewhere.
- **Closet:** `func_ov017_021b34c4` (`021b33c4`) clears 0xee0 bytes of text tiles in EUR, 0xe00 elsewhere.
- **Story menus:** `func_ov000_021adbdc` (`021adafc`) clears 6,144 bytes in EUR, 5,376 elsewhere.
- **Promotion exam:** `Ov020_InitQuiz` calls `func_02001a34` (load fonts, one bit each) with 14 in EUR, with 12 elsewhere:
  one font fewer.
- **Overlay 11:** `func_ov011_021cf3dc` (`021cf318`) calls `func_ov011_021cdc3c` before `func_ov011_021cf358` in EUR,
  after it elsewhere.

## Libraries

- **Wi-Fi matchmaking (DWC):** EUR has a different version. Its match record (`func_020498f0`, `0204987c`) has 8 more bytes
  behind the 32 words at 0xf4, so members from 0x17c (0x174) on lie 8 bytes higher. In the object at `data_0219daec`
  (`data_0219da0c`) the record lies at 0x354, so everything from 0x4d0 (0x4c8) on moves; our code first uses 0x4f4 (0x4ec).
  In the session object it is 0xdfc (0xdf4). `game/match_record.h` has the record with USA and JPN numbers.
- **SDK wait loop:** `func_0209b4a4` (`0209b3b0`) polls when interrupts are off in EUR, when the processor is in interrupt
  mode elsewhere.
- **Failed read in a wireless transfer:** `func_020a0e9c` (`020a0da8`) fills a block of the cache. After a failed read EUR
  sets the start to 0 and the state to 2, as after a good one, so `func_020a553c` takes the block for good data. USA and JPN
  halt for ever (`func_02093b08`).
- **Memory:** `func_02092a5c` (`02092974`): main memory's free area starts at 0x022d2980 in EUR, at 0x022d28a0 elsewhere.

## Not a difference

- `func_0203301c`: a tool paired it with the wrong one of eight setters that differ only by an offset.
- `func_02043d3c` (`02043cec`): 0x02002200 is a command word. In EUR a function happens to lie at that number.
