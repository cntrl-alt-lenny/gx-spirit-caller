# Readability: overlay 0, the story base (EUR)

The same work as in [`readability-ov008-012.md`](readability-ov008-012.md): names, types, constants,
comments and layout. Every function has the same bytes and relocations as before.

## What it is

Overlay 0 is no screen of its own. It is loaded below overlays 1 (logo), 4 (wireless and Wi-Fi),
11 (map and scripts), 12 (the player's room) and 13 (Duel Academy) and gives them what tells the
story: the event scripts, the window for texts, menus, the portraits and the picture behind them,
the camera of the 3D scenes, fades, and a way finder. `func_ov000_021add44`, called the story text
box in [`region-differences.md`](region-differences.md), is `Ov000_DrawText`.

The scripts (`/BSC/*.bysc`) are programs for a stack machine, `Ov000_StepScript`. The names of its
53 commands come from the game itself: a table of names stands beside the table of the functions
(`gOv000_CommandNames`, `gOv000_Commands`).

## Headers

- `ov000_core.h`: what the scenes above use. Overlays 11 and 12 include it; `ov013_core.h` still has
  a copy of most of it.
- `ov000_curve.h`: the scroll bar, which overlay 4 uses in the other regions.
- `ov000_story.h` (new): what overlay 0 and the map, overlay 11, use, with one structure for each
  object.
- `ov000_route.h` (new): the way finder, for overlay 11 as well.
- Changed in `ov000_core.h`: `Ov000_StartScript` takes the address of a script, and
  `func_02018b94` gives a `ScriptWork`; both had `int` before.
- Added to `scene2d.h`: in `TextState` the members between 0x10 and 0x33 in place of padding, and
  seven functions of main for a text that comes letter by letter.

Symbols inside an object, like `data_ov000_021c75c4` (the window in `gOv000_Story`), keep their
address.

## Camera, colours and screens

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov000_021aa4a0`, `021aa4b4`, `021aa4c4` | `Ov000_SetCameraCallback`, `Ov000_ChooseCamera`, `Ov000_InitCamera` | They set the callback and the camera in use, and fill in the default one | sure |
| `func_ov000_021aa5b8` | `Ov000_ApplyCameraAngles` | Works out position or target from the angles and the distance, by the mode | sure |
| `func_ov000_021aa7e0`, `021aa840`, `021aa898` | `Ov000_SetCameraMode`, `Ov000_SetCameraAngles`, `Ov000_SetCameraPosition` | They set members of the camera; a running move ends | sure |
| `func_ov000_021aa8d4` | `Ov000_FindCameraAngles` | The other way round: the angles from position and target | sure |
| `func_ov000_021aa9cc`, `021aaa20` | `Ov000_SetCameraTarget`, `Ov000_SetCameraView` | They set the target, or both points | sure |
| `func_ov000_021aaa58`, `021aaac8` | `Ov000_StartCameraMove`, `Ov000_StepCameraMove` | A move over 128 steps from the present view to another one | sure |
| `func_ov000_021aae34` | `Ov000_LoadModel` | Loads a model and binds it to its textures | sure |
| `func_ov000_021aae54`, `021aae70` | `Ov000_ClearBlockList`, `Ov000_FreeBlockList` | A list of memory blocks that nothing fills | sure |
| `func_ov000_021aaee4`, `021ab01c` | `Ov000_RgbToHsv`, `Ov000_HsvToRgb` | Red, green and blue to hue, saturation and value, and back | sure |
| `func_ov000_021ab1b0` | `Ov000_CountBits` | How many bits are set | sure |
| `func_ov000_021ab21c`, `021ab258`, `021ab474` | `Ov000_InitScreens`, `Ov000_WriteScreenWindow`, `Ov000_WriteWindowMode` | They clear the state of both screens, and write the window registers | sure |
| `func_ov000_021ab4bc`, `021ab4ec`, `021ab520`, `021ab564`, `021ab5ac`, `021ab5d8`, `021ab62c`, `021ab688` | `Ov000_ShowPlanes`, `Ov000_HidePlanes`, `Ov000_AddBrightPlanes`, `Ov000_RemoveBrightPlanes`, `Ov000_SetBrightness`, `Ov000_AddBlendPlanes`, `Ov000_RemoveBlendPlanes`, `Ov000_SetBlendWeights` | They note planes, brightness and blending; `Ov000_UpdateScreens` writes them | sure |
| `func_ov000_021ab6cc`, `021ab6ec`, `021ab740`, `021ab798` | `Ov000_IsFadeOver`, `Ov000_FadeIn`, `Ov000_FadeOut`, `Ov000_UpdateFade` | A fade from or to black or white, 255 to 0 | sure |
| `func_ov000_021ab850`, `021ab8b4`, `021ab8f8` | `Ov000_StopBrightnessEffect`, `Ov000_StopEffect`, `Ov000_UpdateScreens` | They end the effects, and write what has changed to the registers | sure |

## Scroll bar and button

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov000_021abd50`, `021abe54`, `021abe64`, `021abec8`, `021abf28`, `021abf40`, `021abf50` | `Ov000_InitScrollBar`, `Ov000_GetThumbY`, `Ov000_PlaceThumb`, `Ov000_FindScrollValue`, `Ov000_SetScrollBarActive`, `Ov000_GetScrollValue`, `Ov000_SetScrollValue` | The members of a scroll bar, and thumb from value and value from thumb | sure |
| `func_ov000_021abf78`, `021abfbc`, `021abfec`, `021ac050` | `Ov000_ScrollDown`, `Ov000_ScrollUp`, `Ov000_ScrollPageDown`, `Ov000_ScrollPageUp` | The value changes by a line or by a page | sure |
| `func_ov000_021ac098`, `021ac144` | `Ov000_FindScrollBarPart`, `Ov000_UpdateScrollBar` | Which part the pen touches, and what that does | sure |
| `func_ov000_021ac478`, `021ac508`, `021ac530`, `021ac538`, `021ac550`, `021ac560` | `Ov000_InitButton`, `Ov000_SetButtonAnimation`, `Ov000_SetButtonDraw`, `Ov000_SetButtonActive`, `Ov000_IsButtonActive`, `Ov000_ShowButton` | They set the members of a button | sure |
| `func_ov000_021ac578`, `021ac72c` | `Ov000_UpdateButton`, `Ov000_DrawButton` | Touch input for a button, and its drawing function | sure |
| `func_ov000_021ac750`, `021ac760`, `021ac770`, `021ac78c`, `021ac7a8`, `021ac7c4` | `Ov000_IsPenOnButton`, `Ov000_IsButtonChosen`, `Ov000_ClearButtonChosen`, `Ov000_SetButtonChosen`, `Ov000_IsButtonPressed`, `Ov000_SetButtonState` | They read and set the bits that `Ov000_UpdateButton` keeps | sure |

## Portraits

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov000_021ac85c`, `021ac890` | `Ov000_InitPortrait`, `Ov000_IsPortraitMoving` | Clears a portrait; is the time of a move less than its length? | sure |
| `func_ov000_021ac8b0`, `021ac920` | `Ov000_LoadPortrait`, `Ov000_LoadPortraitFiles` | They write the four paths `/Bustup/bu...` and load the files | sure |
| `func_ov000_021aca28`, `021acaac` | `Ov000_SendPortraitColours`, `Ov000_FreePortrait` | They send the colours in the vertical blank, and free the files | sure |
| `func_ov000_021acae0` | `Ov000_SetExpression` | Chooses one of up to eight groups of three animations | sure |
| `func_ov000_021acaf8` | `Ov000_UpdatePortrait` | Runs the three animations and the move. In the files the second one rests for 300 frames and then changes twice (the eyes), the third one changes all the time (the mouth) | sure |
| `func_ov000_021acc58` | `Ov000_DrawPortrait` | Adds the sprites. Persons 0x4c to 0x5d, the spirits, go up and down | sure |
| `func_ov000_021acdc0`, `021acdcc`, `021ace14` | `Ov000_SetPortraitPosition`, `Ov000_MovePortrait`, `Ov000_SetPortraitTalking` | Place, move and the bit for the third animation | sure |
| `func_ov000_021b0e74` | `Ov000_WritePortraitPaths` | Formats by language only for person 0x37 | sure |
| `func_ov000_021b2220`, `021b22f4`, `021b2324`, `021b2350`, `021b2384`, `021b23b0`, `021b2420` | `Ov000_InitPortraits`, `Ov000_CmdBustupSet`, `Ov000_CmdBustupExp`, `Ov000_CmdBustupMove`, `Ov000_CmdWaitMove`, `Ov000_UpdatePortraits`, `Ov000_SendPortraits` | The same for both portraits of the scripts | sure |

## The window for texts

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov000_021ace2c` | `Ov000_SetCursorSounds` | The one user plays the same sound for all values | sure |
| `func_ov000_021ace4c`, `021ace6c` | `Ov000_SetWindowStyle`, `Ov000_GetWindowStyle` | Two areas of the frame's picture: with room for a name, or for one line in the middle | sure |
| `func_ov000_021ace84`, `021acea4` | `Ov000_HideTimeBar`, `Ov000_GetTimeBarHeight` | Whether `/map/TimeBar.LZ5bg` is loaded, and how many of its rows are there | sure |
| `func_ov000_021acebc`, `021acef8`, `021ad084`, `021ad3e8` | `Ov000_InitWindow`, `Ov000_LoadWindowFrame`, `Ov000_LoadWindowGraphics`, `Ov000_OpenWindow` | They clear, load and open the window | sure |
| `func_ov000_021ad464`, `021ad484` | `Ov000_SetWindowOpen`, `Ov000_IsWindowOpen` | Its two layers are shown when it is open | sure |
| `func_ov000_021adb9c`, `021adbdc`, `021adc50`, `021add44` | `Ov000_ClearName`, `Ov000_ClearText`, `Ov000_DrawName`, `Ov000_DrawText` | They clear and draw the name (12 by 3 tiles) and the text | sure |
| `func_ov000_021ac7dc`, `021add24` | `Ov000_GetTextLength`, `Ov000_FindCentredX` | The length of a text, and where it begins to be in the middle | sure |
| `func_ov000_021adc1c`, `021adc30` | `Ov000_DropRestOfText`, `Ov000_SetNameColour` | They set the rest of the text to 0, and the colour of the name | sure |
| `func_ov000_021ae218` | `Ov000_ReadTextKeys` | A key or the pen: the rest a letter in every frame, or no more waiting | sure |
| `func_ov000_021aecd8`, `021aecf8` | `Ov000_IsTextDone`, `Ov000_HasTextLeft` | Nothing waits for a key; letters are left | sure |
| `func_ov000_021aed18` | `Ov000_ShowFinger` | A finger that points down instead of a hand on a console (`MapObj_01`, animations 2 and 1) | sure |
| `func_ov000_021aed38` | `Ov000_StartWindowWave` | A sine that gets weaker, in the horizontal scrolling | sure |
| `func_ov000_021aed8c` | `Ov000_UpdateWindow` | Phases 1 to 6 open and close the window; phase 3 draws the text | sure |
| `func_ov000_021af378`, `021af3b8`, `021af3f0`, `021af420` | `Ov000_IsWindowMoving`, `Ov000_IsTextRunning`, `Ov000_ShowWindow`, `Ov000_HideWindow` | Moving, letters come, opening, closing | sure |

## The menu

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov000_021ad49c`, `021ad540`, `021ad5e4` | `Ov000_AddCursorSprite`, `Ov000_AddButtonSprite`, `Ov000_DrawBackButton` | Sprites of the cursor and the back button | sure |
| `func_ov000_021ad660`, `021ad8dc`, `021adb58` | `Ov000_LoadMenuGraphics`, `Ov000_LoadMenuGraphicsOnBg0`, `Ov000_RunMenuLoader` | Two versions load picture, label and button, for the menu on BG3 or on BG0 | sure |
| `func_ov000_021adb70` | `Ov000_RunWindowFree` | Calls a pointer of the window that nothing sets, when `Ov000_OpenWindow` empties the window | sure; that it frees the window is a guess |
| `func_ov000_021adf18` | `Ov000_CopyLine` | Copies one line of a text | sure |
| `func_ov000_021adfc4` | `Ov000_DrawMenu` | Draws heading and choices | sure |
| `func_ov000_021ae2cc` | `Ov000_DrawChosenLabel` | The chosen line on sprites, half transparent | sure |
| `func_ov000_021ae394`, `021ae42c`, `021ae474`, `021ae48c`, `021ae4ac`, `021ae4c4` | `Ov000_OpenMenu`, `Ov000_SetMenuChoice`, `Ov000_CloseMenu`, `Ov000_IsMenuDone`, `Ov000_GetMenuChoice`, `Ov000_GetMenuPhase` | They start a menu, and read its choice and phase; 8 is done | sure |
| `func_ov000_021ae4d8`, `021ae510`, `021ae654` | `Ov000_MoveMenuCursor`, `Ov000_DrawMenuCursor`, `Ov000_PlayCursorSound` | The cursor moves in 16 steps, with a sound | sure |
| `func_ov000_021ae69c`, `021ae95c` | `Ov000_ReadMenuInput`, `Ov000_UpdateMenu` | Input, and one frame by the phase | sure |
| `func_ov000_021af338`, `021af358`, `021af368` | `Ov000_SetMenuPlanes`, `Ov000_SetMenuLoader`, `Ov000_SetMenuTiles` | Planes, loading function and tiles of the menu | sure |
| `func_ov000_021b3314`, `021b33d8`, `021b33f8`, `021b3414`, `021b342c`, `021b3458`, `021b3474`, `021b3544` | `Ov000_InitLabel`, `Ov000_SetLabelText`, `Ov000_SetLabelPosition`, `Ov000_ShowLabel`, `Ov000_GetLabelSize`, `Ov000_GetLabelTiles`, `Ov000_DrawLabel`, `Ov000_UpdateLabel` | A text on sprites of 32 by 8 pixels, used for the chosen line | sure |
| `data_ov000_021b55dc`, `021b55de`, `021b55e4`, `021b5600`, `021b5610`, `021b5614`, `021b561c`, `021b5628` | `gOv000_BackButtonAnimations`, `gOv000_BackButtonAnimationsOnBg0`, `gOv000_BackButtonDraws`, `gOv000_BackButtonPlaces`, `gOv000_BackButtonDrawsOnBg0`, `gOv000_BackButtonPlacesOnBg0`, `gOv000_BackButtonSizes`, `gOv000_BackButtonSizesOnBg0` | Tables of the back button, in both versions; one button each | sure |
| `data_ov000_021b562c`, `021b5638`, `021b5644`, `021b5650`, `021b565c`, `021b566c`, `021b567c`, `021b568c`, `021b569c`, `021b56b4` | `gOv000_MenuPicturesOnBg0`, `gOv000_LabelPositionOnBg0`, `gOv000_MenuPictures`, `gOv000_LabelPosition`, `gOv000_ButtonFilesOnBg0`, `gOv000_TextIconFiles`, `gOv000_CursorFiles`, `gOv000_ButtonFiles`, `gOv000_WipeFiles`, `gOv000_MenuLayouts` | Files and places for the menu, and its lines by size | sure |

## The picture behind the portraits

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov000_021af47c`, `021af4bc`, `021af4d8`, `021af560` | `Ov000_IsBackgroundChanging`, `Ov000_ClearBackground`, `Ov000_ChangeBackground`, `Ov000_SetBackground` | A change or a wipe runs; clears the state; asks for another picture; loads one at once | sure |
| `func_ov000_021af5c0`, `021af5e0` | `Ov000_IsWipeDone`, `Ov000_StartWipe` | A counter from 255 to 0, and a black picture on BG2 whose map covers more and more | sure |
| `func_ov000_021af720` | `Ov000_LoadBackgroundPalette` | Loads a file that nothing uses; one of its formats ends in `.5pl` | a guess: a palette |
| `func_ov000_021af780`, `021af7a8` | `Ov000_StartRisingEffect`, `Ov000_StartSwingingEffect` | They start the effects of the pictures 0x40 and 0x33, the only ones that anything known starts | sure |
| `func_ov000_021af7d0`, `021afadc` | `Ov000_ShiftColours`, `Ov000_SwingColours` | They shift hue, saturation or value of the 256 colours of the picture, to and fro | sure |
| `func_ov000_021afb10` | `Ov000_TurnHue` | Adds 5 degrees to the hue in each frame | sure |
| `func_ov000_021afce8` | `Ov000_SetBackgroundBlend` | The blending that the window has | sure |
| `func_ov000_021afd10` | `Ov000_UpdateBackground` | Wipe, change and effect of a frame | sure |
| `func_ov000_021b06fc`, `021b074c`, `021b0b04`, `021b0b38` | `Ov000_GetBackground`, `Ov000_LoadBackground`, `Ov000_LoadChosenBackground`, `Ov000_LoadBackgroundNow` | Which picture is there, and loading another one | sure |
| `func_ov000_021b0b44` | `Ov000_SendGraphics` | Runs in the vertical blank: colours, time bar, label | sure |
| `func_ov000_021b0e18` | `Ov000_FreeWindow` | Frees the files of frame and time bar, and the texts of a menu | sure |
| `func_ov000_021b0f3c` | `Ov000_AdjustBackground` | Replaces two pictures by others | sure |
| `func_ov000_021b0f94`, `021b11ac` | `Ov000_WriteBackgroundFilePath`, `Ov000_WriteBackgroundPath` | Paths from the formats `b_bg%02d_%x` and the like | sure |
| `func_ov000_021b11d0` | `Ov000_WriteBackgroundPalettePath` | The same with the second group of formats, of which one ends in `.5pl` | a guess: palettes |
| `data_ov000_021b572c`, `021b5744`, `021b5764`, `021b68d0` | `gOv000_SpecialBackgroundFormats`, `gOv000_PortraitFormats`, `gOv000_BackgroundFormats`, `gOv000_BlackBackground` | Formats of paths | sure |
| `data_ov000_021c7840`, `021c7a40` | `gOv000_BackgroundColours`, `gOv000_ShiftedColours` | 256 colours each: as in the file, and as shown | sure |

## The scripts

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov000_021b11f4` | `Ov000_GetDuelistName` | A name from func_02019528 | sure |
| `func_ov000_021b1200`, `021b1268`, `021b12a4`, `021b13b8`, `021b13e4`, `021b13f4`, `021b1414`, `021b142c` | `Ov000_InitScripts`, `Ov000_FreeScript`, `Ov000_StartScript`, `Ov000_RunScriptFile`, `Ov000_GetScript`, `Ov000_PauseScript`, `Ov000_IsScriptPaused`, `Ov000_IsScriptDone` | Loading, starting, pausing and ending one; the word at 0x1f54 is the script | sure |
| `func_ov000_021b1444` | `Ov000_StepScript` | Reads instructions of three words, works on a stack, calls commands by number | sure |
| `func_ov000_021b1888`, `021b18c8`, `021b1910`, `021b1930` | `Ov000_StopLoopSound`, `Ov000_PlayLoopSound`, `Ov000_SetAmbience`, `Ov000_UpdateAmbience` | One sound that goes on, and random ones of two pairs | sure |
| `func_ov000_021b1ab4` | `Ov000_UpdateStory` | Calls the script, window, portraits, background and fades once a frame | sure |
| `func_ov000_021b1af8` | `Ov000_GetTextLength2` | Counts bytes | sure |
| `func_ov000_021b1b2c` | `Ov000_SetPortraitsTalking` | A bit for each portrait | sure |
| `func_ov000_021b1b70`, `021b1b88`, `021b1ba0`, `021b1bb0`, `021b1bdc`, `021b1c08`, `021b1c28`, `021b1c4c`, `021b1cfc`, `021b1d10`, `021b1d24`, `021b1d3c`, `021b1d94`, `021b1dac`, `021b1dc0`, `021b1dd0`, `021b1de8`, `021b1dfc`, `021b1e10`, `021b1e20`, `021b1e2c`, `021b2074`, `021b20ec`, `021b2104`, `021b215c`, `021b21b8`, `021b2208`, `021b2214`, `021b244c`, `021b24a8`, `021b24c0`, `021b2624`, `021b26d8`, `021b2734`, `021b277c`, `021b2790`, `021b27a8`, `021b27c0`, `021b27f8`, `021b2820`, `021b28d4`, `021b296c`, `021b2984`, `021b2a00`, `021b2a98`, `021b2acc`, `021b2b08`, `021b2c50`, `021b2d94` | `Ov000_CmdGetFirstSpirit`, `Ov000_CmdMapWarp`, `Ov000_CmdInitTarget`, `Ov000_CmdSetBlackRoom`, `Ov000_CmdStopMapWin`, `Ov000_CmdStopMapBGM`, `Ov000_CmdWaitTime`, `Ov000_CmdSetDuelType`, `Ov000_CmdSetNextMode`, `Ov000_CmdMoveToStructure`, `Ov000_CmdWaitMoveToStructure`, `Ov000_CmdSaveGame`, `Ov000_CmdGetWriteError`, `Ov000_CmdSetFold`, `Ov000_CmdGameHalt`, `Ov000_CmdSetFlag`, `Ov000_CmdGetFlag`, `Ov000_CmdAddTime`, `Ov000_CmdGotoNextDay`, `Ov000_CmdGetTime`, `Ov000_CmdSetTimeMin`, `Ov000_CmdDrawText`, `Ov000_CmdWaitText`, `Ov000_CmdName`, `Ov000_CmdNameIdx`, `Ov000_CmdSelect`, `Ov000_CmdWaitSelect`, `Ov000_CmdGetSelResult`, `Ov000_CmdWindow`, `Ov000_CmdWinWait`, `Ov000_CmdWinWave`, `Ov000_CmdSetBg`, `Ov000_CmdSetBgImm`, `Ov000_CmdSetBgNow`, `Ov000_CmdSetBgRoomBtm`, `Ov000_CmdWaitBg`, `Ov000_CmdGetBgNum`, `Ov000_CmdRetBg`, `Ov000_CmdWipe`, `Ov000_CmdWaitWipe`, `Ov000_CmdPlayBGM`, `Ov000_CmdStopBGM`, `Ov000_CmdPlaySE`, `Ov000_CmdStopSE`, `Ov000_CmdPlayLastBGM`, `Ov000_CmdPlayFirstBGM`, `Ov000_CmdSetBright`, `Ov000_CmdSetBlend`, `Ov000_CmdSetBrightWait` | Commands of the scripts; the names are those of the game, from its table `gOv000_CommandNames` | sure; what `SetFold` sets is a guess |
| `func_ov000_021b1e40` | `Ov000_FillInNames` | Replaces `PLAYER_NAME()`, `OWNCARD()`, `YOURCARD()` and `YOURPACK()` | sure |
| `func_ov000_021b2198` | `Ov000_SetScriptMenuBack` | The fourth argument for the menu of `Select`, whether one can go back | sure |
| `func_ov000_021b24d8`, `021b256c` | `Ov000_FindAcademyPlace`, `Ov000_SetAcademyBackground` | Turns pictures into places of overlay 13, and starts the fade there | sure |
| `func_ov000_021b282c`, `021b284c` | `Ov000_SetPlace`, `Ov000_PlayPlaceMusic` | 0 the map, 1 the room, 2 the academy, from the scenes that set it; the music by part of the day | sure |
| `func_ov000_021b2db4` | `Ov000_UpdateScriptFades` | Moves brightness or blending to the value that the script has set | sure |
| `func_ov000_021b2f64`, `021b2f98`, `021b3004`, `021b3030`, `021b30dc`, `021b3130`, `021b318c`, `021b31c0` | `Ov000_LoadScriptByName`, `Ov000_FindChapterScript`, `Ov000_LoadChapterScript`, `Ov000_FindDuelistScript`, `Ov000_FindScript`, `Ov000_LoadScript`, `Ov000_HasScript`, `Ov000_HasDuelScript` | Paths `/BSC/*.bysc` by name, by chapter or by duelist | sure |
| `func_ov000_021b31f4`, `021b3230`, `021b32f4` | `Ov000_FreeScriptTexts`, `Ov000_LoadScriptTexts`, `Ov000_GetScriptText` | Loads `BSC/SCR_Indx`, `BSC/SCR_Text`; an offset for each text | sure |

## A path through points

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov000_021b36f4`, `021b3744`, `021b3754`, `021b3774`, `021b37f8`, `021b3804`, `021b3810`, `021b3838`, `021b3920`, `021b42a8` | `Ov000_InitPath`, `Ov000_CreatePath`, `Ov000_AddPathPoint`, `Ov000_FinishPath`, `Ov000_GetPathPoint`, `Ov000_GetPathLength`, `Ov000_FreePath`, `Ov000_FindCurvePoint`, `Ov000_ReservePathPoints`, `Ov000_AppendPathPoint` | Makes, fills and frees a list of points; b3838 multiplies with the matrix of Hermite curves | sure |
| `func_ov000_021b397c`, `021b3ac0`, `021b3c78`, `021b3d9c`, `021b4014`, `021b4328` | `Ov000_FindPathTangents`, `Ov000_FindPathPoint`, `Ov000_FindStartTangent`, `Ov000_FindEndTangent`, `Ov000_SmoothPathTangents`, `Ov000_ScalePathTangents` | Tangents from the neighbours of a point, then smoother ones; a point by its time | sure |
| `func_ov000_021b3ebc` | `Ov000_MeasurePath` | Adds up the distances of points a step apart | sure |
| `data_ov000_021b63bc` | `gOv000_HermiteMatrix` | 2, -2, 1, 1, -3, 3, -2, -1, ...: the matrix of Hermite curves | sure |

## The way finder

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov000_021b44b4`, `021b44dc`, `021b4758`, `021b49d8`, `021b49ec`, `021b4ac4` | `Ov000_PopOpenNode`, `Ov000_PushOpenNode`, `Ov000_ResortOpenNodes`, `Ov000_IsOpenListEmpty`, `Ov000_FindNode`, `Ov000_FindOrAddNode` | A sorted list of open nodes, and buckets for the nodes by tile | sure |
| `func_ov000_021b4cdc`, `021b4db4`, `021b4e1c`, `021b4e38`, `021b5358`, `021b53a0`, `021b5500` | `Ov000_InitSearch`, `Ov000_IsGoal`, `Ov000_GetParentNode`, `Ov000_SearchRoute`, `Ov000_FreeSearch`, `Ov000_BuildRoute`, `Ov000_InitRouteFinder` | The loop of the search A*; the map gives tiles, costs and neighbours | sure |

## Other data

| Old | New | Evidence | How sure |
|---|---|---|---|
| `data_ov000_021b5798` | `gOv000_DuelPlaces` | Bytes by the third argument of `SetDuelType` and the part of the day; main shows the number as the place of the duel | sure |
| `data_ov000_021b57fc` | `gOv000_DuelistChapters` | 100 * chapter + part of the scripts of each duelist, 16 numbers each | sure |
| `data_ov000_021b6400`, `021b6418`, `021b6430`, `021b6448`, `021b6558`, `021b6574`, `021b6590`, `021b65ac` | `gOv000_MapObjNcer`, `gOv000_MapObjNanr`, `gOv000_MapObjNcgr`, `gOv000_MapObjNclr`, `gOv000_MapButtonNcer`, `gOv000_MapButtonNanr`, `gOv000_MapButtonNcgr`, `gOv000_MapButtonNclr` | Paths `map/MapObj_01`, `map/SitaMapButton` of sprite files | sure |
| `data_ov000_021b6460`, `021b6478`, `021b6490`, `021b64a8`, `021b64c0`, `021b64d8`, `021b6508`, `021b65e4`, `021b6600` | `gOv000_MenuPicture2`, `gOv000_MenuPicture3`, `gOv000_MenuPicture4`, `gOv000_MenuCursorNcer`, `gOv000_MenuCursorNcgr`, `gOv000_MenuCursorNclr`, `gOv000_MenuCursorNanr`, `gOv000_TextFramePicture`, `gOv000_TimeBarPicture` | Paths of the pictures of the menu, its cursor, the frame of the window and the time bar | sure |
| `data_ov000_021b64f0`, `021b6520`, `021b653c`, `021b65c8` | `gOv000_FadeMaskPicture`, `gOv000_WipeBottomPicture`, `gOv000_WipeSquarePicture`, `gOv000_WipeSquareLtPicture` | Paths of the pictures for the wipes | sure; "bottom" and "square" are guesses from `chrfade_bt` and `chrfade_sq` |
| `data_ov000_021b6618`, `021b6630`, `021b6648`, `021b6660`, `021b6678`, `021b6690`, `021b66c0`, `021b66d8`, `021b68c8`, `021b68cc` | `gOv000_PersonFormatNclr`, `gOv000_PersonFormatNcer`, `gOv000_PersonFormatNcgr`, `gOv000_PersonFormatNanr`, `gOv000_ExpressionFormatNcer`, `gOv000_ExpressionFormatNcgr`, `gOv000_ExpressionFormatNanr`, `gOv000_ExpressionFormatNclr`, `gOv000_SuffixE`, `gOv000_SuffixJ` | Formats of the paths of the portraits | sure |
| `data_ov000_021b68ec`, `021b69c4` | `gOv000_Commands`, `gOv000_CommandNames` | The functions and names of 53 commands, from entry 1 on, with their numbers of arguments | sure |
| `data_ov000_021ba09c`, `021ba0ac`, `021ba0b8`, `021ba0c4` | `gOv000_PlayerNameTag`, `gOv000_OwnCardTag`, `gOv000_YourCardTag`, `gOv000_YourPackTag` | The tags that `Ov000_FillInNames` looks for | sure |
| `data_ov000_021be6dc` | `gOv000_ScriptNames` | Kinds of scripts of a duelist, for the paths | sure |
| `data_ov000_021c7318`, `021c7328`, `021c7340`, `021c7348`, `021c7364`, `021c7380`, `021c739c`, `021c73b0`, `021c73c8` | `gOv000_ScriptFormat`, `gOv000_ChapterScriptFormat`, `gOv000_ScriptFolderFormat`, `gOv000_NoEventScript`, `gOv000_DuelistScriptFormat`, `gOv000_PlainScriptFormat`, `gOv000_TextOffsetsFormat`, `gOv000_PackedTextsFormat`, `gOv000_TextsFormat` | Formats of the paths of the scripts and their texts | sure |
| `data_ov000_021c73e0`, `021c73e4`, `021c752c`, `021c7530`, `021c7588`, `021c758c`, `021c7c40`, `021c7c44`, `021c7c50`, `021c7c8c`, `021c9bcc`, `021c9c18`, `021c9d58` | `gOv000_Camera`, `gOv000_DefaultCamera`, `gOv000_BlockList`, `gOv000_Screens`, `gOv000_Fade`, `gOv000_Story`, `gOv000_ScriptWork`, `gOv000_PackNamesWork`, `gOv000_CardDataWork`, `gOv000_Script`, `gOv000_LevelBases`, `gOv000_Portraits`, `gOv000_ScriptTexts` | State: camera, blocks, screens, fade, story, scripts, portraits, texts | sure |

## Left alone

- `func_ov000_021aaea0`, `021aaeb8` and `021aaec4` work on a path inside an object that no scene
  fills.
- `func_ov000_021ac810` and `021ac834` set and compare two members that are always 0.
- `func_ov000_021af3d0` sets a bit that nothing known reads.
- The strings from `data_ov000_021ba0d0` to `021be6c4` are the names of all scripts. A table of 140
  rows with place for 64 names, at 0x021be718 behind `gOv000_ScriptNames`, points to them. Nothing
  known reads it; perhaps it was the menu of a test program.
- The strings `data_ov000_021b6614` to `021b68a8` are the formats and paths of the pictures behind
  the portraits, for `gOv000_BackgroundFormats` and `gOv000_SpecialBackgroundFormats`.

## Not known

- Which mistakes the original has is written in the sources where the code shows one:
  `Ov000_MeasurePath`, `Ov000_CmdStopSE`, `Ov000_ReservePathPoints`, `Ov000_LoadScriptTexts`,
  `Ov000_ShiftColours`, and the cost of a step for the way finder (`ov000_route.h`).
- `Ov000_CmdSetFold`: the value goes to `func_020085c4`; that it is for closing the console is a
  guess from the name.
- `ScriptWork.nextScene` and `flags`: only 1, a duel, is known of the numbers.
