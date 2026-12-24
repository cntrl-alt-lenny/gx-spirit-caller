# Readability: overlay 10 (EUR)

The same work as in [`readability-ov008-012.md`](readability-ov008-012.md), on one more overlay.
Names, types, constants, comments and layout only: every function has the same bytes and
relocations as before.

## What it is

| Row of the scene table (`data_020c4204`) | Function | So |
|---|---|---|
| 19, チュートリアル (tutorial) | `Ov010_RunTutorialScene` | a list with the texts of `/DataRoom/tutotree.bin`, and the chosen text |
| 20, 詰めデュエル (duel puzzle) | `Ov010_RunPuzzleScene` | a list with the 45 puzzles of `/DataRoom/puzzletree.bin`, and a page that starts the duel |

Both run together with overlay 5, which has the tree and the list, and share six steps around their
own functions. A tutorial text about one card shows that card on the upper screen.

## Count

104 of 104 functions without a name got one (107 with the three that the compiler makes), and 35
objects. Labels that are places inside an object or a table keep their address.

`include/game/ov010_core.h` replaces the notes `ov010_core.h` and `ov010_screens.h` in
`src/overlay010`. Added to shared headers, with nothing changed that was there:

- `ov005_core.h`: the tree and the list of overlay 5 (`Tree`, `TreeItem`, `TreeFile`, `TreeList`,
  `ITEM_...`, `LIST_...`, `NO_ICON`) and their functions, the same text as for overlay 15.
- `scene2d.h`: the registers and masks of the windows and the mosaic (moved here from the files of
  overlays 8, 10 and 15), `ALL_PLANES`, `OBJ_TILES`, `SharedState.puzzle`, `duelResult` and
  `duelStep`, and in `Save` the bits of the tutorial and the puzzles.

## Scroll bar, button, cursor and layers

Overlay 15 has the same functions; they have the same names there.

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov010_021b2280` | `Ov010_AddScrollBarSprite` | One cell at the place of an arrow or the thumb | sure |
| `func_ov010_021b2334`, `021b2348` | `Ov010_ConstructScrollBar`, `Ov010_DestructScrollBar` | Used by the static initialiser; they call those of overlay 5's scroll bar, the base of this one | sure |
| `func_ov010_021b235c` | `Ov010_ClearScrollBar` | Fills 0xa4 bytes with 0, calls `Ov005_ClearScrollBar` | sure |
| `func_ov010_021b238c`, `021b23f4` | `Ov010_GetScrollValue`, `Ov010_SetScrollValue` | The value for the place of the thumb, and the other way round | sure |
| `func_ov010_021b2450`, `021b2480`, `021b2488`, `021b2490`, `021b24f4` | `Ov010_SetScrollRange`, `Ov010_GetScrollMin`, `Ov010_GetScrollMax`, `Ov010_SetScrollPage`, `Ov010_CanScroll` | The two limits, the height of the list as the step, and whether the limits differ | sure |
| `func_ov010_021b2514`, `021b25f8`, `021b2630` | `Ov010_PlaceScrollBarPart`, `Ov010_SetScrollBarCells`, `Ov010_UpdateScrollBar` | The areas of the parts, their six cells, and touch and sprites | sure |
| `func_ov010_021b27d8`, `021b28a8`, `021b28f0`, `021b2924` | `Ov010_AddButtonSprite`, `Ov010_IsButtonDown`, `Ov010_SetButtonCells`, `Ov010_UpdateButton` | Two cells, plain and pressed; touch, state, callback, sprite | sure |
| `func_ov010_021b285c`, `021b2860`, `021b365c`, `021b3660` | `Ov010_ConstructButton`, `Ov010_DestructButton`, `Ov010_ConstructCursor`, `Ov010_DestructCursor` | Empty; the static initialisers and the destructors of the two screens call them with the object | sure |
| `func_ov010_021b2864` to `021b2890` | `Ov010_ClearButton`, `Ov010_SetButtonCallback`, `Ov010_SetButtonKind`, `Ov010_SetButtonArea` | They set the members that `Ov010_UpdateButton` reads | sure |
| `func_ov010_021b2b08`, `021b2b80`, `021b2db8`, `021b2ddc`, `021b35e4` | `Ov010_GetLayerTiles`, `Ov010_GetLayerMap`, `Ov010_ClearTiles`, `Ov010_ClearMap`, `Ov010_WriteMap` | The addresses of one of eight layers, and work on them | sure |
| `func_ov010_021b2bf8` | `Ov010_InitSpriteProxies` | Calls `NNS_G2dInitImageProxy` and `NNS_G2dInitImagePaletteProxy` | sure |
| `func_ov010_021b2c18`, `021b32ac` | `Ov010_DrawTitle`, `Ov010_LoadBackground` | "Tutorial", "Puzzle" or "Mail" in an area; one of six 5bg files to a layer | sure |
| `func_ov010_021b34dc`, `021b3564`, `021b35a4` | `Ov010_LoadSpriteGraphics`, `Ov010_LoadSpriteBanks`, `Ov010_FreeSpriteBanks` | The four files `/DataRoom/parts` | sure |
| `func_ov010_021b3664`, `021b36e4`, `021b3734`, `021b3a14` | `Ov010_InitCursor`, `Ov010_SetCursorArea`, `Ov010_SetCursorRange`, `Ov010_SetCursorRow` | They set the members of the bar on the chosen row | sure |
| `func_ov010_021b3774`, `021b3998`, `021b39c0` | `Ov010_UpdateCursor`, `Ov010_MoveCursorUp`, `Ov010_MoveCursorDown` | Moves and draws it; starts a move for the keys up and down | sure |

## The scene around both

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov010_021b2df8`, `021b2e44`, `021b3168` | `Ov010_ShowCard`, `Ov010_UnpackCardPicture`, `Ov010_AddCardSprites` | Get the number of a card, load its picture and draw it from sprites on the upper screen | sure |
| `func_ov010_021b3a1c`, `021b3c38`, `021b3c48` | `Ov010_StartScene`, `Ov010_StartTutorial`, `Ov010_StartPuzzles` | Clear the scene; the other two choose its mode, 1 or 2 | sure |
| `func_ov010_021b3c58`, `021b3ce4`, `021b3dd8`, `021b3ea0`, `021b3f50` | `Ov010_LoadGraphics`, `Ov010_FadeIn`, `Ov010_UpdateScene`, `Ov010_FadeOut`, `Ov010_FinishScene` | The steps in the order of the two tables; each calls the function of the tutorial or the puzzles | sure |
| `func_ov010_021b3f98` | `Ov010_RunSteps` | Calls the current step of a table and goes on when it returns 1 | sure |
| `func_ov010_021b4014`, `021b4028` | `Ov010_RunTutorialScene`, `Ov010_RunPuzzleScene` | Rows 19 and 20 of the scene table | sure |

## The tutorial

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov010_021b403c`, `021b4090` | `Ov010_GetTutorialScrollMax`, `Ov010_ToggleTutorialBranch` | The height of the rows without the list's own; sets or clears the "open" bit | sure |
| `func_ov010_021b4144`, `021b4194`, `021b421c` | `Ov010_MakeTutorialPath`, `Ov010_GetTutorialTextSize`, `Ov010_ReadTutorialText` | The letter of the language for "#"; size and text from TUTO_Indx, TUTO_Name and TUTO_Text | sure |
| `func_ov010_021b4320` | `Ov010_OpenTutorialPage` | Draws name and text of an item in place of the list | sure |
| `func_ov010_021b4678`, `021b4690`, `021b46a8`, `021b4750`, `021b476c` | `Ov010_OnTutorialReturn`, `Ov010_OnTutorialCardPage`, `Ov010_OnTutorialTouched`, `Ov010_OnTutorialScrolled`, `Ov010_GetTutorialRow` | Callbacks of the two buttons and the list | sure |
| `func_ov010_021b4884`, `021b4ae0`, `021b4d58`, `021b4e6c` | `Ov010_UpdateTutorialList`, `Ov010_ReadTutorialListKeys`, `Ov010_UpdateTutorialPage`, `Ov010_ReadTutorialPageKeys` | Drawing and keys of the two pages | sure |
| `func_ov010_021b4fdc`, `021b5168` | `Ov010_BlendTutorialOut`, `Ov010_BlendTutorialIn` | Weights of the layers and the size of the mosaic | sure |
| `func_ov010_021b534c`, `021b5898`, `021b5c3c`, `021b5d88`, `021b6514`, `021b65e4` | `Ov010_InitTutorial`, `Ov010_LoadTutorialGraphics`, `Ov010_FadeTutorialIn`, `Ov010_UpdateTutorial`, `Ov010_FadeTutorialOut`, `Ov010_FinishTutorial` | Called by the six steps of the scene in mode 1 | sure |
| `func_ov010_021b67ec` | `Ov010_DestructTutorial` | Registered as the destructor of `gOv010_Tutorial` | sure |

## The puzzles

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov010_021b6814`, `021b6868` | `Ov010_GetPuzzleScrollMax`, `Ov010_TogglePuzzleBranch` | As in the tutorial | sure |
| `func_ov010_021b691c` | `Ov010_CountShownPuzzles` | Counts the items with the "shown" bit down to one item | sure |
| `func_ov010_021b69b4` | `Ov010_GetPuzzleDifficulty` | The number of the item above: "Beginner", "Intermediate" or "Advanced" | sure |
| `func_ov010_021b6a00`, `021b6b58`, `021b6c00`, `021b6c1c`, `021b6c34` | `Ov010_GetPuzzleRow`, `Ov010_OnPuzzleTouched`, `Ov010_OnPuzzleScrolled`, `Ov010_OnPuzzleReturn`, `Ov010_OnPuzzleStart` | Callbacks of the list and the two buttons | sure |
| `func_ov010_021b6c4c`, `021b6e84`, `021b7104`, `021b7128` | `Ov010_UpdatePuzzleList`, `Ov010_ReadPuzzleListKeys`, `Ov010_UpdateStartButton`, `Ov010_ReadPuzzlePageKeys` | Drawing and keys of the two pages | sure |
| `func_ov010_021b718c`, `021b7218` | `Ov010_ClosePuzzleWindow`, `Ov010_OpenPuzzleWindow` | Window 0 of the lower screen, to and from its middle line | sure |
| `func_ov010_021b72c0`, `021b799c`, `021b7d60`, `021b7eac`, `021b8514`, `021b8608` | `Ov010_InitPuzzles`, `Ov010_LoadPuzzleGraphics`, `Ov010_FadePuzzlesIn`, `Ov010_UpdatePuzzles`, `Ov010_FadePuzzlesOut`, `Ov010_FinishPuzzles` | Called by the six steps of the scene in mode 2 | sure |
| `func_ov010_021b8848` | `Ov010_DestructPuzzles` | Registered as the destructor of `gOv010_Puzzles` | sure |

## Data

| Old | New | Evidence | How sure |
|---|---|---|---|
| `data_ov010_021b8900`, `021b8c14` | `gOv010_LanguageLetters`, `gOv010_LanguageMark` | A letter for each language, and "#", whose place it takes | sure |
| `data_ov010_021b8a60`, `021b8a70`, `021b8bb4` | `gOv010_SpriteFiles`, `gOv010_BackgroundFiles`, `gOv010_TutorialFiles` | Tables of paths | sure |
| 13 strings from `021b8a88` to `021b8bf8` | `gOv010_Path...` | Named after the file | sure |
| `data_ov010_021b8b7c`, `021b8b98` | `gOv010_PuzzleSteps`, `gOv010_TutorialSteps` | The step functions, 0 at the end | sure |
| `data_ov010_021b8c2c`, `021b8d44`, `021b9260`, `021b9890` | `gOv010_ScrollBar`, `gOv010_Scene`, `gOv010_Tutorial`, `gOv010_Puzzles` | The state of the parts named so | sure |
| `data_ov010_021b8c20`, `021b91b4`, `021b9884` | `gOv010_ScrollBarDestructor`, `gOv010_TutorialDestructor`, `gOv010_PuzzlesDestructor` | Third argument of `__register_global_object` | sure |
| `data_ov010_021b8cd0`, `021b8ce4`, `021b8d08`, `021b8d18` | `gOv010_PaletteProxy`, `gOv010_ImageProxy`, `gOv010_Allocator`, `gOv010_AnimationControl` | Given to the library functions for these types | sure |
| `data_ov010_021b8db4`, `021b9484`, `021b9bec` | `gOv010_CardSprites`, `gOv010_TutorialSprites`, `gOv010_PuzzleSprites` | 128 sprites each, given to the sprite manager | sure |
| `data_ov010_021b91c0` | `gOv010_HeadingOffsets` | Where each of the 40 headings begins in the block of texts | sure |

## Notes

- Guesses, marked in the sources: that the originals of two static initialisers were C++, and
  what `Puzzles.level` means to the duel. `func_02012560` puts it where a normal duel has the
  opponent's level: 0 for a puzzle that is solved already, else 1 to 3 by difficulty.
- Not known: `Tutorial.unkfc`, `Puzzles.unk38` and `unk104`, and the third mode of the scene, which
  nothing sets.
- `Ov010_InitPuzzles` works out the row of the puzzle that was played, and nothing uses it.
- `gOv010_LanguageLetters` has no C file: its eight bytes are in no range of `delinks.txt`.
- The four empty functions of button and cursor moved from `libs/nitro` to `src/overlay010`: they
  are the game's, and the usual compiler makes the same bytes.
- The comments on `/DataRoom/puzzletree.bin` in `data_020c3f4c.c` and on two functions of main were
  wrong or out of date and are corrected.
- `config/eur/proven_objects.txt`: two lines have the new names, with the same addresses.
- `tools/cross_region_aliases.json` and `tools/corpus/matched-pairs-eur.jsonl` still have old names.
- USA and JPN are unchanged.
