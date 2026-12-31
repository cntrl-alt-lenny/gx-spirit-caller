# Where the European code differs from the American and Japanese code

As of 23 December 2026. USA and JPN are the same as each other in all of them.
Names, addresses and offsets are the European ones; those of USA and JPN follow in brackets where they differ.

**What is still assembly in USA and JPN although it differs from EUR:** `func_ov004_021d9134` (`021d9000`),
`func_02045d0c` (`02045c64`) and `func_0204f0a8` (`0204f034`). The last two differ only by the 8 bytes named under
"Libraries". Everything else that differs is C now, so the source shows both sides.

## The game

- **Pack shop:** `func_020097f0` (`020097d4`). Under the condition of `func_0201a498`, packs 14 and 17 (bits 13 and 16) need
  a level (`data_02104f3c`+0x938) of at least 24 and 32 in EUR, of 11 and 18 elsewhere.
- **Duelist list:** `func_020117e4` (`020117b0`), table entry 10: at level 19, stage 3, EUR takes the second choice,
  otherwise the first; the others the reverse. "Level" and "stage" are our names for two numbers of the save data,
  not the player's own level.
- **Duel bonus list:** `func_ov002_022b0484` (`022b0348`): bonus 41 reads duel counter 5 in EUR, 6 elsewhere. Bonuses 21
  and 24 are refused from value 9 of `data_ov002_022cd73c`+0x228 on in EUR, from 10 on elsewhere.
- **Duel bonus amounts:** `gOv002_DuelBonuses` (`022ca59c`, `022ca48c`), the factor of four rows: row 0 is 150 in EUR, 100
  elsewhere; row 24 (duel record 0x36 is still 0) is 10, 5 elsewhere; rows 71 and 72 (Ojama King,
  Mokey Mokey King) are 10, 20 elsewhere.
- **A card's condition:** `func_ov002_0227ddf8` (`0227dd08`): card 0x19cb must pass a test of two of its values with
  the player's side (`func_ov002_021ca3f0`) in EUR; elsewhere this test is missing.
- **A result with a level:** `func_0201a5f4` (`0201a5c0`): result 16 also needs a level (`func_02018f80`) of at least
  11 in EUR.
- **A question answered with no:** `func_0201174c` (`02011730`) also returns 0 in EUR when `data_021040ac`+0xb88 is 3.
- **Turning the page in the friend list** (more than six friends; `Ov016_UpdateRoster`, `021b6534`), read from the code, not
  tried in the game. Left: EUR turns the page; in USA and JPN the list jumps back when the key is released, and most rows
  keep the names of the other page. Right: in EUR rows 2 to 6 show the friend two places before; in USA and JPN rows 1 to 5
  are right and row 6 shows an old name.
- **Choosing with the stylus:** `Ov003_ChooseHand` (`021cc768`) and `func_ov000_021ae69c` (`021ae590`): USA and JPN ask
  for sound 58 twice in the same frame when a choice is confirmed by touch, EUR once (the first one in its caller
  `Ov003_PlayJanken`, the second one at its own end).
- **A sprite's animation:** `func_ov004_021d57ec` (`021d570c`) starts it while `data_ov004_022915e8` is 0 in EUR, when A has
  just been pressed elsewhere.
- **Buttons of a dialog:** `func_ov004_021d8d58` (`021d8c6c`) and `func_ov004_021d9134` (`021d9000`): the area to touch is
  56 by 24 pixels in EUR (one button 76 wide in some languages), 48 by 18 elsewhere.

## More

- [Text and pictures](region-differences-text.md)
- [Libraries, and what is not a difference](region-differences-libraries.md)
