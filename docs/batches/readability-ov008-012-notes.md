# Overlays 8 and 12: guesses, open points and notes

The names are in [`readability-ov008-012.md`](readability-ov008-012.md).

## What is only a guess

- The words for the rarities (`RARITY_RARE`, `RARITY_SUPER_RARE`, `RARITY_ULTRA_RARE`). The code only
  shows the order and that func_0202b6b4 gives 4, 3 and 1 or 2 for their cards.
- That bit 24 at 0x90c of the saved game has something to do with the story. It is called `unk90c`;
  the code only shows what it does here: new packs come at once when nothing is left.
- `SystemWork.staysUp` in overlay 12 (bit 24 at 0x900): with it the bed says that it is not the time
  to sleep, and the door also works at the end of the day.
- The places on the map (`gOv012_PathMap...`) have the names of their files; nothing sets that view.
- The meaning of the two icons in the computer menu: from the lines they stand at.

## Left alone, and why

- `data_ov008_021b275c`, the path of a card picture: about 1450 comments in `src/main/data` point to
  it as an example. `data_ov008_021b2680`, the path of a pack picture: it is in
  `tools/cross_region_aliases.json`.
- The labels inside the state objects (`data_ov008_021b2790` to `021b2c8c`, `021b2cec` to `021b2d74`,
  `021b2dcc` to `021b2dec`, and `data_ov012_021cc74c` to `021ccbc4`): they are members now, and the
  names are only in `symbols.txt`.
- Functions of main have no new names. What is known about them stands beside the declarations.

## Notes

- **Two addresses in one function.** `Ov008_InitPackShop` and `Ov008_InitPackList` needed a second
  name for the same object (`data_ov008_021b2780_alias`, `data_ov008_021b2dc0_alias`). With the
  object defined in the file of the function mwccarm loads the address twice by itself. Both extra
  names and the assembly files for `.bss` are gone.
- **Tables of addresses.** A `const` table of pointers with names in it stays in `.rodata`, so the
  tables of overlay 12 no longer have plain numbers.
- `Ov008_LoadScrolledPacks.c` had the ending `.legacy_sp3.c`. With the real types it matches with the
  normal compiler.
- Two pairs of labels in `.data` were one string each: `021b26c4` with `021b26d0` and `021b26dc` with
  `021b26ec`. Nothing points to the second half, so these two are no longer in `symbols.txt`.
- Oddities of the original: `Ov008_FreeSprites` frees the same set twice and the signs for the cards
  never; `Ov008_StartOpeningScript` starts the list of commands and not the script;
  `Ov008_DealCards` keeps the address of a pack without the 0x10 bytes before the first one.
- USA and JPN are unchanged.

## For the baseline

54 lines of `tools/reference_baseline.txt` were out of date because the source is right now. They
were removed with `python tools/check_references.py --version eur --prune-baseline`:

- two of overlay 8: `func_ov008_021aa94c.c` (.text+0x154) and `func_ov008_021ac2ac.c` (.text+0xac),
  both "wrong-target";
- 52 of overlay 12: one for `data_ov012_021cc07c.c`, 16 for `data_ov012_021cc180.c` and 35 for
  `data_ov012_021cc1e8.c`, all "missing-reloc".
