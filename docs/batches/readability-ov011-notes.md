# [Overlay 11](readability-ov011.md) implementation notes (EUR)

## Files

Functions that work on one subject and lie next to each other are in one file now, for example
`ov011_radar.c`, `ov011_people.c` and `ov011_walk_grid.c`. The order in memory is that of the
original. Three files stay alone because they need another version of the compiler (`.sp1p2`). The
others that stay alone have a subject of their own between two such groups.

`Ov011_ShowPictureAt` was assembly and is C now. The address in its code, 0x021d3177, is
`gOv011_SpotPictures` minus 0x11, because the area and the spot count from 1. It had a line in
`relocs.txt` for the byte where it happens to lie, in the table before. The line names the right table
now, in all three regions, and `tools/relocs_exceptions.txt` has the evidence. The name
`gOv011_SpotPicturesFrom1` for that byte stays in `symbols.txt`, but nothing uses it.

45 lines of `tools/reference_baseline.txt` are gone, because the tables name their paths now.

## Guesses

- `SystemWork.allIcons`: `Ov011_DrawPerson` is the only function known to use it.
- `SCRIPT_FLAG_100` and `SCRIPT_FLAG_200`: a duel follows. The code only sets an opponent and a field.
- The "fields" of `gOv011_SpotFields` and `gOv011_PlaceFields`: the number goes where that field for a
  duel is stored. What each number looks like was not checked.
- `ScriptWork.rule`, which is always 0 here, and `DuelistRecord.known`, which lets the icon of a face
  show.
- `PlacePictures.cameraPoints`: four points that nothing in this overlay reads.
- The two ships: two sprites that only the harbour has, by two bits of the story.

## Left as it is

- `func_ov011_021d12bc` and `func_ov011_021d18b0` do nothing, so there is nothing to name.
- `data_ov011_021d4000` (the whole state, `MapScene`), `data_ov011_021d3f20` (the walk map of the
  North) and `data_ov011_021d3fcc` (the path of the face icons) keep their names, because
  `tools/cross_region_aliases.json` has them.
- `data_ov011_021d4800` is the record that removes the walk grid at the end. A line of
  `tools/reference_baseline.txt` has its name.
- These data are not C yet: 0x021d2f90 to 2fb4, 3034 to 3060 (`gOv011_IslandPositions`), 323c to 3374
  (routes and the start of `gOv011_Areas`), 33bc to 3594 (the rest of it and the text tables), and the
  paths from 3660 to 38a8 and from 39e0 to 3fcc. They have names, and the header has their types.
- `sinit_ov011_021d3620.c` is still assembly: the compiler ends it in a jump, where the original has a
  call and a return.
- Members called `unk`: nothing in this overlay shows what they mean.

## Oddities of the original

- `Ov011_GetPlayerPicture` takes the low 4 bits of a place's colour for its number. For three places
  they are not: the Light House gets picture 0, Seven Spirit Gates that of the Coliseum, and Dried
  Well that of the Haunted Dorm.
- `Ov011_InitGrid` frees and clears its list twice.
- `Ov011_GetSearch` gets the goal and does not use it.
- `gOv011_PlacePictures` ends with the paths of a 3D model, `/TEST/Satellite`, which this overlay does
  not load.
