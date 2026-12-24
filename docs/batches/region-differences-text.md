# Regional differences: text and pictures

Part of [`region-differences.md`](region-differences.md). Names, addresses and offsets are the European ones; those of USA and JPN follow in brackets where they differ.

- **Message for a card:** `func_ov002_0223e21c` (`0223e12c`): card 0x13eb shows text 0x64, like 25 other cards, in EUR, and
  a text of its own, 0x96, elsewhere.
- **Overlay 11, a text more:** `func_ov011_021ca9e8` (`021ca908`): USA and JPN show text 0x4b2 when the kind asked for is the
  one already there; EUR shows none.
- **Overlay 11, looking direction:** `func_ov011_021d191c` (`021d1858`) works the direction out again from the position in
  EUR; elsewhere the value of the table stays.
- **Duelist information:** `Ov019_InitInfo` (`021b4560`): the title is 22 columns wide and starts at column 10 in EUR,
  14 columns at column 18 elsewhere.
- **Story text box:** `func_ov000_021add44` (`021adc64`) has two modes in all three games. In the second one lines are 32
  columns wide and centred in 256 pixels in EUR, 28 columns and 224 pixels elsewhere. The first one is the same (28 columns).
- **Title screen, "initialising":** `ov018_title.c`: the text is centred over 32 columns in EUR, over the inner 30
  elsewhere. Only EUR looks whether it is too long; then it starts 8 pixels from the left edge.
- **Long texts:** `Ov003_LoadGraphics` (`021ca1dc`) takes another text when one is wider than 144 pixels; only in EUR.
- **Friend code screen:** `Ov016_OpenCodeInput` (`021b3a14`): text 0x6b7 has 27 columns, and a smaller font for the
  languages from 4 on, in EUR; 20 columns elsewhere.
- **Text cut at the edge:** `func_02003f70` (`02003f50`): a text of one line that does not fit reports the letter that did
  not fit as its end in EUR, the one after it elsewhere.
- **Menu in a duel:** `func_ov002_022b26fc` (`022b25b8`), the page with level, missing points and money: the two level
  numbers are at x = 102 in EUR, at x = 98 elsewhere.
- **Closet:** `Ov017_ShowStatus` (`021b33c4`) clears 0xee0 bytes of text tiles in EUR, 0xe00 elsewhere.
- **Story menus:** `func_ov000_021adbdc` (`021adafc`) clears 6,144 bytes in EUR, 5,376 elsewhere.
- **Promotion exam:** `Ov020_InitQuiz` calls `func_02001a34` (load fonts, one bit each) with 14 in EUR, with 12 elsewhere:
  one font fewer.
- **Overlay 11:** `func_ov011_021cf3dc` (`021cf318`) calls `func_ov011_021cdc3c` before `func_ov011_021cf358` in EUR,
  after it elsewhere.
