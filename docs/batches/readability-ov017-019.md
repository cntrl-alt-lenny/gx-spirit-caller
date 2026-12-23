# Readability: overlays 19 (duelist list) and 17 (closet and player status), EUR

Names, types, constants, comments and layout, after [`docs/source-style.md`](../source-style.md) and
the pilot, [`readability-pilot-ov020.md`](readability-pilot-ov020.md). Every changed object was
compiled before and after and compared: bytes and relocations by address are the same. One thing
differs: the list of overlay 19 in .bss is aligned to 4 now, not 1; its address does not change.

What the overlays are: the scene table in main (0x020c4204) names them デュエリスト一覧 (duelist
list) and クローゼット (closet), and their files are in /MyRoom/PDA, /Closet and /CharaMake.

| EUR | functions | data |
|---|---:|---:|
| overlay 19 | 44 of 47 | 47 of 48 |
| overlay 17 | 55 of 59 | 70 of 71 |

The other seven functions are static initialisers, `__sinit_...`, whose names the compiler makes.
Their pointers in .ctor are not counted as data.

## One line in `config/eur/proven_objects.txt`

`Ov017_OpenList`, `Ov017_RestoreChoice`, `Ov017_ShowStatus` and `Ov017_TryChoice` write
`gOv017_Player` + 0x100 where the original has the label `data_ov017_021b8994` inside that object, at
the same address. The Brain added this line for them, after a review:

| Module | Base | Start | End | Evidence |
|---|---|---|---|---|
| `overlay(17)` | `gOv017_Player` | `0x021b8894` | `0x021b8a90` | Ov017_UpdateCloset gives the base to Ov017_AddPlayerSprites, which reaches every part up to the last word, +0x1f8, through it, 0x1fc bytes; the start-up code __sinit_ov017_021b7fb4 registers one destructor, Ov017_DestructPlayer, for the whole object |

## New headers

- `include/game/scene2d.h`: what these two overlays share with 18, 21 and 22: registers, sprites,
  backgrounds, texts, the saved game and the state that all scenes share. It began in the clean-up
  of those three; the general half of `pda_screen.h` has moved there. Beside the placeholders of
  main it says what is known about them.
- `include/game/pda_screen.h`: only what the two PDA screens share: their sprites, buttons and the
  dialog. It includes the other one.
- `ov005_core.h`: the scroll bar of overlay 5. `ov010_screens.h` still has a longer `ScrollBar` of
  its own, for whoever cleans up overlays 10 and 15. `ov019_core.h` and `ov017_core.h`: one for each
  overlay.

## Main and overlay 5

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov005_021aa4b0` | `Ov005_ClearScrollBar` | Clears the object | sure |
| `func_ov005_021aa4d0` | `Ov005_UpdateScrollBar` | Tests the touch point against arrows, track and thumb, and changes the value | sure |
| `func_ov005_021aaea8` | `Ov005_GetScrollThumbPosition` | Returns the place of the thumb from the value; both lists draw the thumb there | sure |
| `data_ov005_021b1d4c` | `gOv005_ScrollBar` | The object of these three | sure |
| `func_020195b8` | `Duelist_GetRecord` | Returns entry n of the saved duelists: won, lost, drawn | sure |
| `func_020117ac` | `Player_GetNextLevelExp` | Table by level; the status shows it minus the experience, under "Next level" | sure |

## Overlay 19

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov019_021b2280` | `Ov019_InitDuelistList` | Step 0: video memory, layers, then the two screens | sure |
| `func_ov019_021b2610` | `Ov019_UpdateDuelistList` | Step 1: calls the update of both screens | sure |
| `func_ov019_021b266c` | `Ov019_FinishDuelistList` | Step 2: hides the layers and frees everything | sure |
| `func_ov019_021b26d0` | `Ov019_RunDuelistListScene` | Runs the step table; row "duelist list" of the scene table | sure |
| `func_ov019_021b2728` | `Ov019_IsTouchInRect` | Reads the touch point and compares it with a rectangle | sure |
| `func_ov019_021b27a0` | `Ov019_IsReleaseInRect` | The same with the point where the stylus left the screen | sure |
| `func_ov019_021b2818` | `Ov019_DrawNumber` | Prints with "%02d" and draws into tiles; called for won, lost, drawn | sure |
| `func_ov019_021b28dc` | `Ov019_AddNumberSprite` | Adds the sprite of such a number | sure |
| `func_ov019_021b2938` | `Ov019_DrawSpriteText` | Draws a text, then sorts its tiles in blocks of 32 x 16 pixels | sure |
| `func_ov019_021b2a48` | `Ov019_AddTextSprites` | Adds a sprite of 32 x 16 pixels for each such block | sure |
| `func_ov019_021b2ae8` | `Ov019_InitList` | Collects the duelists, loads the Senseki pictures and draws the first rows | sure |
| `func_ov019_021b3028` | `Ov019_FreeListSprites` | Frees the sprite set | sure |
| `func_ov019_021b3068` | `Ov019_AddListSprites` | Adds buttons, selection, scroll bar and rows | sure |
| `func_ov019_021b3488` | `Ov019_UpdateList` | Fades in, reads the input, fades out | sure |
| `func_ov019_021b35dc` | `Ov019_ReadListInput` | Reads keys, buttons, scroll bar and rows | sure |
| `func_ov019_021b3cf0` | `Ov019_DoListAction` | Switch over back, go and "duelist changed" | sure |
| `func_ov019_021b3e38` | `Ov019_AddSprite` | Calls the drawing of an animation (or one frame) for the lower screen | sure |
| `func_ov019_021b3f00` | `Ov019_AddSpriteAt` | AddSprite with x and y in place of a button | sure |
| `func_ov019_021b3f34` | `Ov019_AddButtonSprite` | AddSprite at a button, moved by two numbers | sure |
| `func_ov019_021b3f7c` | `Ov019_CollectDuelists` | Goes through the records 1 to 95 with a result | sure |
| `func_ov019_021b40d4` | `Ov019_DrawListRow` | Draws name and three numbers into the tiles of a row | sure |
| `func_ov019_021b4258` | `Ov019_SetScrollBar` | Fills the scroll bar object of overlay 5 from the list | sure |
| `func_ov019_021b4324` | `Ov019_GetTouchedRow` | Tests the rows; returns the number or -1 | sure |
| `func_ov019_021b43a8` | `Ov019_CanListDuelist` | Refuses numbers that are the same person as one in the list | sure |
| `func_ov019_021b4560` | `Ov019_SendPortraitPalettes` | Sends loaded nclr files to the palettes; called at the vertical blank | sure |
| `func_ov019_021b45fc` | `Ov019_ShowTiles` | Writes following tile numbers to a rectangle of a map | sure |
| `func_ov019_021b4660` | `Ov019_InitInfo` | Draws "Duelist Info" and the labels | sure |
| `func_ov019_021b49bc` | `Ov019_FreePortraits` | Frees the two sprite sets of the upper screen | sure |
| `func_ov019_021b4a4c` | `Ov019_AddPortraitSprites` | Adds the /Bustup portrait and the spirit beside it | sure |
| `func_ov019_021b4c30` | `Ov019_UpdateInfo` | Calls DrawInfo and LoadPortraits after a change | sure |
| `func_ov019_021b4c74` | `Ov019_DrawInfo` | Draws the name, the deck and the stars | sure |
| `func_ov019_021b4ed0` | `Ov019_HasSpirit` | True for Jaden and Chazz from some chapter on; then the portraits 0x5c and 0x5d are loaded, Winged Kuriboh and Ojama Yellow | sure |
| `func_ov019_021b4f1c` | `Ov019_GetPortrait` | Returns the number for /Bustup/bu%03d, by the chapter | sure |
| `func_ov019_021b4fdc` | `Ov019_LoadPortraits` | Loads the four files of a portrait | sure |
| `func_ov019_021b52f0` | `Ov019_OpenDialog` | Loads /Common/dialog_base and dialog_unite and draws a text | sure |
| `func_ov019_021b56f8` | `Ov019_CloseDialog` | Clears the maps and hides the layers of the dialog | sure |
| `func_ov019_021b573c` | `Ov019_UpdateDialog` | States: comes from above, waits for A, B or the button, goes | sure |
| `func_ov019_021b5948` | `Ov019_AddDialogSprites` | Adds the sprite of the OK button, by touch | sure |
| `data_ov019_021b5a18` | `gOv019_PdaSpriteFiles` | The four pda_obj paths | sure |
| `data_ov019_021b5a28` | `gOv019_ScrollBarAreas` | Five rectangles, copied into the scroll bar | sure |
| `data_ov019_021b5a50` | `gOv019_Strengths` | Six texts from no star to five, by the strength of the deck | sure |
| `data_ov019_021b5a68` | `gOv019_FloatOffsets` | 0 to 2 to -2 pixels, added to the y of the spirit | sure |
| `data_ov019_021b5b20` | `gOv019_DuelistListSteps` | Step functions, 0 at the end | sure |
| `data_ov019_021b5ba0` | `gOv019_BackButton` | Rectangle; leads to the "back" action | sure |
| `data_ov019_021b5baa` | `gOv019_GoButton` | Rectangle; leads to the "go" action, and two unused ones follow | likely |
| `data_ov019_021b5bc8` | `gOv019_NumberFormat` | "%02d" | sure |
| `data_ov019_021b5e20` | `gOv019_SceneState` | The step number, read by the scene function | sure |
| `data_ov019_021b5e28` | `gOv019_GameText` | Given to the function that opens the game texts | likely |
| `data_ov019_021b5e70` | `gOv019_List` | The object of the list functions, cleared before use | sure |
| `data_ov019_021b6334` | `gOv019_TextBuffer` | Tiles of a text before they are sorted | sure |
| `data_ov019_021b6834` | `gOv019_PortraitPalettes` | nclr files that wait for the vertical blank | sure |
| `data_ov019_021b6848` | `gOv019_Info` | The object of the upper screen | sure |
| `data_ov019_021b6920` | `gOv019_Dialog` | The object of the dialog functions | sure |

By rule, and sure: empty constructors and destructors of the C++ objects and their entries in
the list of destructors, the texts with stars, and path strings, named after their file.

| Old | New |
|---|---|
| `func_ov019_021b2ae0` | `Ov019_ConstructList` |
| `func_ov019_021b2ae4` | `Ov019_DestructList` |
| `func_ov019_021b4658` | `Ov019_ConstructInfo` |
| `func_ov019_021b465c` | `Ov019_DestructInfo` |
| `func_ov019_021b52e8` | `Ov019_ConstructDialog` |
| `func_ov019_021b52ec` | `Ov019_DestructDialog` |
| `data_ov019_021b5e64` | `gOv019_ListDestructor` |
| `data_ov019_021b683c` | `gOv019_InfoDestructor` |
| `data_ov019_021b6914` | `gOv019_DialogDestructor` |
| `data_ov019_021b5c6c` | `gOv019_FourStars` |
| `data_ov019_021b5c78` | `gOv019_FiveStars` |
| `data_ov019_021b5c84` | `gOv019_ThreeStars` |
| `data_ov019_021b5c90` | `gOv019_NoStars` |
| `data_ov019_021b5c9c` | `gOv019_OneStar` |
| `data_ov019_021b5ca8` | `gOv019_TwoStars` |
| `data_ov019_021b5b30` | `gOv019_PathPdaObjNcer` |
| `data_ov019_021b5b4c` | `gOv019_PathPdaObjNanr` |
| `data_ov019_021b5b68` | `gOv019_PathPdaObjNcgr` |
| `data_ov019_021b5b84` | `gOv019_PathPdaObjNclr` |
| `data_ov019_021b5bd0` | `gOv019_PathSensekiUe` |
| `data_ov019_021b5bf0` | `gOv019_PathNameBar` |
| `data_ov019_021b5c0c` | `gOv019_PathTuyosaBar` |
| `data_ov019_021b5c2c` | `gOv019_PathSensekiSita` |
| `data_ov019_021b5c4c` | `gOv019_PathSensekiIta` |
| `data_ov019_021b5cb4` | `gOv019_PathBustupJNcer` |
| `data_ov019_021b5ccc` | `gOv019_PathBustupJNanr` |
| `data_ov019_021b5ce4` | `gOv019_PathBustupJNcgr` |
| `data_ov019_021b5cfc` | `gOv019_PathBustupJNclr` |
| `data_ov019_021b5d14` | `gOv019_PathBustupENcer` |
| `data_ov019_021b5d2c` | `gOv019_PathBustupENanr` |
| `data_ov019_021b5d44` | `gOv019_PathBustupENcgr` |
| `data_ov019_021b5d5c` | `gOv019_PathBustupENclr` |
| `data_ov019_021b5d74` | `gOv019_PathBustupNcer` |
| `data_ov019_021b5d8c` | `gOv019_PathBustupNanr` |
| `data_ov019_021b5da4` | `gOv019_PathBustupNcgr` |
| `data_ov019_021b5dbc` | `gOv019_PathBustupNclr` |
| `data_ov019_021b5dd4` | `gOv019_PathDialogBase` |
| `data_ov019_021b5df4` | `gOv019_PathDialogUnite` |

## Overlay 17

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov017_021b2280` | `Ov017_CountBits` | The usual sum of neighbouring bits | sure |
| `func_ov017_021b22ec` | `Ov017_InitCloset` | Step 0: video memory, titles, then the two screens | sure |
| `func_ov017_021b2bdc` | `Ov017_UpdateCloset` | Step 1: calls the update of both screens | sure |
| `func_ov017_021b2c48` | `Ov017_FinishCloset` | Step 2: saves the player and frees everything | sure |
| `func_ov017_021b2c8c` | `Ov017_RunClosetScene` | Runs the step table; row "closet" of the scene table | sure |
| `func_ov017_021b2ce4` | `Ov017_IsTouchInRect` | Reads the touch point and compares it with a rectangle | sure |
| `func_ov017_021b2d5c` | `Ov017_IsReleaseInRect` | The same with the point where the stylus left the screen | sure |
| `func_ov017_021b2ddc` | `Ov017_InitMenu` | Loads the lower screen and calls ShowStatus | sure |
| `func_ov017_021b30d4` | `Ov017_FreeMenuSprites` | Frees the sprite sets of the lower screen | sure |
| `func_ov017_021b312c` | `Ov017_AddMenuSprites` | Adds the five buttons or the list, and the play time | sure |
| `func_ov017_021b33dc` | `Ov017_UpdateMenu` | Fades in, reads the input, fades out | sure |
| `func_ov017_021b34c4` | `Ov017_ShowStatus` | Draws "Your DP", "Spirit", "School Lv.", "Wi-Fi Lv." and their values | sure |
| `func_ov017_021b3ca8` | `Ov017_ReadMenuInput` | Reads keys and buttons; runs an open dialog or list | sure |
| `func_ov017_021b3e6c` | `Ov017_PressMenuButton` | Switch over the five buttons; opens a list | sure |
| `func_ov017_021b3fa4` | `Ov017_AddSprite` | Calls the drawing of an animation (or one frame) for the lower screen | sure |
| `func_ov017_021b405c` | `Ov017_AddSpriteAt` | AddSprite with x and y in place of a button | sure |
| `func_ov017_021b4090` | `Ov017_AddButtonSprite` | AddSprite at a button, moved by two numbers | sure |
| `func_ov017_021b40d8` | `Ov017_AddNumberSprites` | A sprite for each digit, from the right | sure |
| `func_ov017_021b41fc` | `Ov017_AddPlayTimeSprites` | Saved frames / 216000 and / 3600 % 60, with a colon and a clock | sure |
| `func_ov017_021b4334` | `Ov017_DrawSpriteText` | Draws a text, then sorts its tiles in blocks of 32 x 16 pixels | sure |
| `func_ov017_021b44d4` | `Ov017_AddTextSprites` | Adds a sprite of 32 x 16 pixels for each such block | sure |
| `func_ov017_021b4570` | `Ov017_OpenList` | Collects the saved bits of a kind and loads its background | sure |
| `func_ov017_021b4db0` | `Ov017_CloseList` | Hides BG2 and clears its map | sure |
| `func_ov017_021b4df8` | `Ov017_AddListSprites` | Adds scroll bar, selection, rows and buttons | sure |
| `func_ov017_021b5130` | `Ov017_UpdateList` | States: comes, reads the input, goes | sure |
| `func_ov017_021b5de8` | `Ov017_PressListButton` | OK or back; back calls RestoreChoice | sure |
| `func_ov017_021b5f24` | `Ov017_ShowEffectWindow` | Loads MojiWaku_2 for the spirit list and calls DrawSpiritEffect | sure |
| `func_ov017_021b611c` | `Ov017_HideEffectWindow` | Clears those map rows | sure |
| `func_ov017_021b61dc` | `Ov017_DrawSpiritEffect` | Draws game text 0x79f + the spirit, what it does | sure |
| `func_ov017_021b6264` | `Ov017_GetChoiceName` | Text 0x7bc, 0x7d0 or 0x76c + number, or the name of a card | sure |
| `func_ov017_021b63ec` | `Ov017_GetTouchedRow` | Tests the rows; returns the number or -1 | sure |
| `func_ov017_021b646c` | `Ov017_TryChoice` | Copies the entry at the cursor to the player shown above | sure |
| `func_ov017_021b6610` | `Ov017_RestoreChoice` | Copies back what OpenList has kept | sure |
| `func_ov017_021b66a8` | `Ov017_SetScrollBar` | Fills the scroll bar object of overlay 5 from the list | sure |
| `func_ov017_021b6774` | `Ov017_SendPlayerPalettes` | Sends loaded nclr files to the palettes; called at the vertical blank | sure |
| `func_ov017_021b680c` | `Ov017_InitPlayer` | Draws name, deck and title, reads the saved looks, loads /CharaMake | sure |
| `func_ov017_021b6f40` | `Ov017_SavePlayer` | Packs the looks into the save and frees the sprites | sure |
| `func_ov017_021b7010` | `Ov017_AddPlayerSprites` | Adds hair, face, clothes, disk and spirit at a moving position | sure |
| `func_ov017_021b7330` | `Ov017_UpdatePlayer` | Loads again what has changed | sure |
| `func_ov017_021b73a8` | `Ov017_LoadClothes` | Loads /CharaMake/wear | sure |
| `func_ov017_021b7490` | `Ov017_LoadDisk` | Loads /CharaMake/disc | sure |
| `func_ov017_021b7578` | `Ov017_LoadSpirit` | Loads /Bustup/bu%03d with 75 + the spirit | sure |
| `func_ov017_021b768c` | `Ov017_DrawTitle` | Draws text 0x76c + the title | sure |
| `func_ov017_021b7740` | `Ov017_OpenDialog` | Loads /Common/dialog_base and dialog_unite and draws a text | sure |
| `func_ov017_021b7b5c` | `Ov017_CloseDialog` | Clears the maps and hides the layers of the dialog | sure |
| `func_ov017_021b7ba0` | `Ov017_UpdateDialog` | States: comes from above, waits for A, B or the button, goes | sure |
| `func_ov017_021b7dac` | `Ov017_AddDialogSprites` | Adds the sprite of the OK button, by touch | sure |
| `data_ov017_021b7e7c` | `gOv017_PdaSpriteFiles` | The four pda_obj paths | sure |
| `data_ov017_021b7e8c` | `gOv017_StatusSpiritCards` | 17 card numbers; ShowStatus takes the names from them | sure |
| `data_ov017_021b7ed0` | `gOv017_ScrollBarAreas` | Five rectangles, copied into the scroll bar | sure |
| `data_ov017_021b7ef8` | `gOv017_ListSpiritCards` | The same numbers, for GetChoiceName | sure |
| `data_ov017_021b7f3c` | `gOv017_FloatOffsets` | 0 to 2 to -2 pixels, added to the y of the spirit | sure |
| `data_ov017_021b8020` | `gOv017_ClosetSteps` | Step functions, 0 at the end | sure |
| `data_ov017_021b80a0` | `gOv017_ClothesButton` | First of five rectangles; opens the /Closet list "huku" | sure |
| `data_ov017_021b80aa` | `gOv017_DiskButton` | Second one; "disck" | sure |
| `data_ov017_021b80b4` | `gOv017_SpiritButton` | Third one; "seirei" | sure |
| `data_ov017_021b80be` | `gOv017_TitleButton` | Fourth one; "syougo" | sure |
| `data_ov017_021b80c8` | `gOv017_BackButton` | Fifth one; ends the scene | sure |
| `data_ov017_021b8128` | `gOv017_TimeCharacters` | "0123456789:", drawn as tiles for the play time | sure |
| `data_ov017_021b816c` | `gOv017_ListOkButton` | Rectangle in a list; keeps the choice | sure |
| `data_ov017_021b8176` | `gOv017_ListBackButton` | Rectangle in a list; undoes the choice | sure |
| `data_ov017_021b8228` | `gOv017_PathBuffers` | Pointers to the four buffers below, in the order of a sprite set | sure |
| `data_ov017_021b8520` | `gOv017_SceneState` | The step number, read by the scene function | sure |
| `data_ov017_021b8528` | `gOv017_GameText` | Given to the function that opens the game texts | likely |
| `data_ov017_021b8570` | `gOv017_Menu` | The object of the lower screen | sure |
| `data_ov017_021b8610` | `gOv017_List` | The object of the list functions, cleared before use | sure |
| `data_ov017_021b867c` | `gOv017_ChoiceName` | GetChoiceName puts the name of a card here | sure |
| `data_ov017_021b877c` | `gOv017_PlayerPalettes` | nclr files that wait for the vertical blank | sure |
| `data_ov017_021b8894` | `gOv017_Player` | The object of the player functions | sure |
| `data_ov017_021b8a9c` | `gOv017_Dialog` | The object of the dialog functions | sure |

By rule, and sure: empty constructors and destructors of the C++ objects and their entries in
the list of destructors, the four path buffers by the file type, and path strings, named after
their file (`Wear` and `Disk` are /CharaMake/wear and disc).

| Old | New |
|---|---|
| `func_ov017_021b2dd4` | `Ov017_ConstructMenu` |
| `func_ov017_021b2dd8` | `Ov017_DestructMenu` |
| `func_ov017_021b4568` | `Ov017_ConstructList` |
| `func_ov017_021b456c` | `Ov017_DestructList` |
| `func_ov017_021b6804` | `Ov017_ConstructPlayer` |
| `func_ov017_021b6808` | `Ov017_DestructPlayer` |
| `func_ov017_021b7738` | `Ov017_ConstructDialog` |
| `func_ov017_021b773c` | `Ov017_DestructDialog` |
| `data_ov017_021b8564` | `gOv017_MenuDestructor` |
| `data_ov017_021b8604` | `gOv017_ListDestructor` |
| `data_ov017_021b8788` | `gOv017_PlayerDestructor` |
| `data_ov017_021b8a90` | `gOv017_DialogDestructor` |
| `data_ov017_021b8794` | `gOv017_NcerPath` |
| `data_ov017_021b87d4` | `gOv017_NanrPath` |
| `data_ov017_021b8814` | `gOv017_NcgrPath` |
| `data_ov017_021b8854` | `gOv017_NclrPath` |
| `data_ov017_021b8030` | `gOv017_PathPdaObjNcer` |
| `data_ov017_021b804c` | `gOv017_PathPdaObjNanr` |
| `data_ov017_021b8068` | `gOv017_PathPdaObjNcgr` |
| `data_ov017_021b8084` | `gOv017_PathPdaObjNclr` |
| `data_ov017_021b80d4` | `gOv017_PathClosetUebg` |
| `data_ov017_021b80f0` | `gOv017_PathClosetSitabg` |
| `data_ov017_021b810c` | `gOv017_PathMenuBar` |
| `data_ov017_021b8134` | `gOv017_PathTimeIcon` |
| `data_ov017_021b814c` | `gOv017_PathClosetSitaAlpha` |
| `data_ov017_021b8180` | `gOv017_PathHuku` |
| `data_ov017_021b819c` | `gOv017_PathDisck` |
| `data_ov017_021b81b8` | `gOv017_PathSeirei` |
| `data_ov017_021b81d4` | `gOv017_PathSyougo` |
| `data_ov017_021b81f0` | `gOv017_PathListBar` |
| `data_ov017_021b820c` | `gOv017_PathEffectWindow` |
| `data_ov017_021b8238` | `gOv017_PathNameBar` |
| `data_ov017_021b8254` | `gOv017_PathMojiWaku2` |
| `data_ov017_021b8270` | `gOv017_PathHairNcer` |
| `data_ov017_021b8290` | `gOv017_PathHairNanr` |
| `data_ov017_021b82b0` | `gOv017_PathHairNcgr` |
| `data_ov017_021b82d0` | `gOv017_PathHairNclr` |
| `data_ov017_021b82f0` | `gOv017_PathFaceNcer` |
| `data_ov017_021b8310` | `gOv017_PathFaceNanr` |
| `data_ov017_021b8330` | `gOv017_PathFaceNcgr` |
| `data_ov017_021b8350` | `gOv017_PathFaceNclr` |
| `data_ov017_021b8370` | `gOv017_PathWearNcer` |
| `data_ov017_021b8390` | `gOv017_PathWearNanr` |
| `data_ov017_021b83b0` | `gOv017_PathWearNcgr` |
| `data_ov017_021b83d0` | `gOv017_PathWearNclr` |
| `data_ov017_021b83f0` | `gOv017_PathDiskNcer` |
| `data_ov017_021b8410` | `gOv017_PathDiskNanr` |
| `data_ov017_021b8430` | `gOv017_PathDiskNcgr` |
| `data_ov017_021b8450` | `gOv017_PathDiskNclr` |
| `data_ov017_021b8470` | `gOv017_PathBustupNcer` |
| `data_ov017_021b8488` | `gOv017_PathBustupNanr` |
| `data_ov017_021b84a0` | `gOv017_PathBustupNcgr` |
| `data_ov017_021b84b8` | `gOv017_PathBustupNclr` |
| `data_ov017_021b84d0` | `gOv017_PathDialogBase` |
| `data_ov017_021b84f0` | `gOv017_PathDialogUnite` |

## Left alone, and why

- `data_ov019_021b5a64`: marked "ambiguous", inside the table before it.
- `data_ov017_021b8994`: a label inside `gOv017_Player`.
- Functions of main without a sure name: what is known stands beside the declaration.
- `unk` members: nothing in these overlays shows what they mean.
- USA and JPN.

## Notes

- The 16 spirits and the texts were looked up in the card and text files. The old sources called
  the spirit "partner"; the game's texts say "Spirit". The old headers called overlay 19 a quiz.
- Where the code only matches in an odd form, a comment says so.
