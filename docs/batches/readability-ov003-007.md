# Readability: overlays 3 and 7 (EUR)

The same work as in [`readability-ov009-023.md`](readability-ov009-023.md), on two more overlays.
Names, types, constants, comments and layout only: every function has the same bytes and
relocations as before.

| Overlay | Functions with a name | Data with a name | Left because of the baseline |
|---|---|---|---|
| overlay 3 | 34 of 35 | 61 | 0 |
| overlay 7 | 32 of 34 | 48 | 1 (data) |

The rest is start-up code (`__sinit_...`) and places inside objects.

## Overlay 3

A game of rock, paper, scissors (じゃんけん, "Janken" in the paths) before a duel. `func_0201261c` in
main starts it when it is not decided who begins. Each side chooses one of three coins, and the
winner says who goes first. Over wireless or Wi-Fi the consoles send each other their choices.

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov003_021ca1fc` | `Ov003_RunJankenScene` | Given to `func_020071a4` by main; walks through the steps | sure |
| `func_ov003_021c9d60`, `021ca0c8`, `021ca10c` | `Ov003_InitJanken`, `Ov003_UpdateJanken`, `Ov003_FinishJanken` | The three steps, in the order of the table | sure |
| `func_ov003_021ca2b4`, `021ca2b8` | `Ov003_ConstructJanken`, `Ov003_DestructJanken` | Empty; the start-up code gives them the object | sure |
| `func_ov003_021ca254` | `Ov003_WriteSpritePaths` | Writes the four paths of a sprite set (ncer, nanr, ncgr, nclr) from one name | sure |
| `func_ov003_021ca2bc`, `021cbb78` | `Ov003_LoadGraphics`, `Ov003_FreeSprites` | The first opens all files and draws the texts, the second frees each sprite set | sure |
| `func_ov003_021cbdf4` | `Ov003_AddSprites` | Calls all functions that add sprites | sure |
| `func_ov003_021cbe8c`, `021cbf08`, `021cc0d8`, `021cc010` | `Ov003_RunJanken`, `Ov003_WipeIn`, `Ov003_PlayJanken`, `Ov003_WipeOut` | Three states; the wipes move the tiles of /Bustup/chrfade_bt over both screens | sure |
| `func_ov003_021cc8b8`, `021cca88` | `Ov003_ChooseHand`, `Ov003_ChooseOrder` | Keys, touch and time limit for the three coins and for the rows "FIRST TO GO" and "SECOND TO GO" | sure |
| `Bg_FillTileRect` | `Ov003_WriteMap` | Writes tile numbers that count up, so it does not fill | sure |
| `func_ov003_021ccd80`, `021ccdb8`, `021ccdf0` | `Ov003_GetPlayerName`, `Ov003_GetDeckName`, `Ov003_GetPlayerTitle` | Drawn below "Name", "Deck" and "Title" (texts 0x6cc to 0x6ce) | sure |
| `func_ov003_021cce58` | `Ov003_HasSpirit` | The same test as `Ov019_HasSpirit` | sure |
| `func_ov003_021ccea4`, `021cd358` | `Ov003_LoadFigure`, `Ov003_LoadFigurePart` | Files of /CharaMake (hair, face, wear, disc) and /Bustup | sure |
| `func_ov003_021cd420`, `021cd628` | `Ov003_AddFigure`, `Ov003_AddFigurePart` | Draw what those load | sure |
| `func_ov003_021cd7dc` | `Ov003_AddCoins` | Sprites of Coin_Obj, Coin_Cursor and Coin_Kati | sure |
| `func_ov003_021ce4e4`, `021ceb84` | `Ov003_AddOrderBars`, `Ov003_AddOrderText` | Sprites of SenkouBar, and the two texts on them | sure |
| `func_ov003_021cec24` | `Ov003_AddClock` | Sprites of Time_Obj: a stop watch with digits | sure |
| `func_ov003_021cedf8` | `Ov003_AddSprite` | One animation, at a place | sure |
| `func_ov003_021ceeb4`, `021cef78` | `Ov003_ReceiveMessage`, `Ov003_SendOrder` | The first number of a message is 0 to 3; what the other console sends is stored as such | sure |
| `func_ov003_021cefec`, `021cf064` | `Ov003_IsTouchInRect`, `Ov003_IsReleaseInRect` | The touched point and the point where the pen left, against x, y, width, height | sure |
| `data_ov003_021cf160`, `021cf1b8` | `gOv003_JankenSteps`, `gOv003_Buttons` | The step functions; five areas | sure |
| `data_ov003_021cf0dc`, `021cf170` to `021cf1ac` | `gOv003_StrengthTexts`, `gOv003_TextNoStars` to `gOv003_TextFiveStars` | Six strings of black and white stars, drawn beside "Strength" | sure |
| `data_ov003_021cf0f4` | `gOv003_FloatOffsets` | Added to the height of spirits; `gOv017_FloatOffsets` has the same use | sure |
| 47 strings from `021cf1d8` to `021cf690` | `gOv003_NcerFormat` and others, `gOv003_Path...` | The paths themselves | sure |
| `data_ov003_021cf6c0`, `021cf6c8` | `gOv003_SceneState`, `gOv003_GameText` | The number of the step; given to `func_0202adf8` | sure |
| `data_ov003_021cf72c`, `021cf720` | `gOv003_Janken`, `gOv003_JankenDestructor` | The object; third argument of `__register_global_object` | sure |

Members of shared types with a new name: `SharedState.opponentLooks` (used where the player's looks
are for the other side), `player` (chooses this player's entry in tables of two) and `firstPlayer`
(written at the end from the choice; main starts this scene when it is 2 or more).

Notes:

- The hands are numbered 0 rock, 1 scissors, 2 paper, as the pictures of Coin_Obj show.
- `Ov003_LoadGraphics` had its code twice, for the upper and the lower screen. The common parts are
  macros now.
- Oddities of the original, kept and commented: two functions look at `data_02104c68[side]`, the
  others at `[player ^ side]`; `Ov003_AddCoins` does not draw the opponent's coins while it waits in
  `STEP_COIN_TO_EDGE`; the file of the stars is only freed when the opponent has won a duel.
- Guesses: the names of the steps, from what is drawn in them.
- Sound effects have the names of their archives in sound_data.sdat, as in `scene2d.h`.
- `scene2d.h` is extended: the three members, and the windows.

## Overlay 7

Row 攻撃エフェクト (attack effect) of the scene table (`data_020c4204`), together with overlay 5. A
tool of the developers, all in Japanese: its menu, エフェクトビュー (effect view), plays the 19 attack
effects of the 3D cards.

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov007_021b2280` | `Ov007_RunEffectViewerScene` | Row of the scene table; walks through the steps | sure |
| `func_ov007_021b22d8`, `021b24e0`, `021b24a4` | `Ov007_InitEffectViewer`, `Ov007_UpdateEffectViewer`, `Ov007_FinishEffectViewer` | The three steps, in the order of the table | sure |
| `func_ov007_021b2560`, `021b2564`, `021b2a90`, `021b2a94` | `Ov007_ConstructMenu`, `Ov007_DestructMenu`, `Ov007_ConstructView`, `Ov007_DestructView` | Empty; the start-up code gives them the object | sure |
| `func_ov007_021b2568`, `021b2a98` | `Ov007_InitMenu`, `Ov007_InitView` | Clear 0x50 and 0x44 bytes | sure |
| `func_ov007_021b2598`, `021b2ac8` | `Ov007_EndMenu`, `Ov007_EndView` | Only return 1; called first in the last step | likely |
| `func_ov007_021b2628`, `021b2b6c` | `Ov007_DrawMenu`, `Ov007_DrawView` | Only return 1; called after the updates and before the script player draws | likely |
| `func_ov007_021b25a0`, `021b2ad0` | `Ov007_UpdateMenu`, `Ov007_UpdateView` | Three states: wait, run, done | sure |
| `func_ov007_021b2630` | `Ov007_StartMenu` | First monster, middle position, text, layer on | sure |
| `func_ov007_021b2694` | `Ov007_ReadMenuKeys` | Does for each key what the menu's text says | sure |
| `func_ov007_021b28c4`, `021b2920`, `021b299c` | `Ov007_ShowMenuLayer`, `Ov007_SetUpMenuLayer`, `Ov007_WriteMenuText` | BG3 of the sub engine: on or off, registers and map, the text | sure |
| `func_ov007_021b2b74` | `Ov007_SetMonster` | Path of the card's picture, and the line of `data_020c9694` | sure |
| `func_ov007_021b2c44` | `Ov007_SetPosition` | Called with the position; the menu calls it 位置 | sure |
| `func_ov007_021b2c58`, `021b2d3c`, `021b2ee4` | `Ov007_StartAttack`, `Ov007_UpdateAttack`, `Ov007_OnAttackEnd` | Opens the script of a line of the table; counts its frames; the callback that clears the pointer | sure |
| `func_ov007_021b2ce8`, `021b2cf8` | `Ov007_GetAttackName`, `Ov007_GetAttackSound` | Printed behind 種類; given to `func_02037208` | sure |
| `func_ov007_021b2d0c` | `Ov007_OpenMonsterScript` | Opens `data_020f7a00`; the monster's card is in it | sure |
| `func_ov007_021b2e00` | `Ov007_SetUpEffect` | Sets variant and place of all 3D objects of a script | sure |
| `func_ov007_021b2e84` | `Ov007_IsSoundFrame` | If it returns 1 the sound is played | sure |
| `func_ov007_021b2ef0` | `Ov007_FindMonster` | Looks for a card in `data_020c9694` | sure |
| `data_ov007_021b2fa0` | `gOv007_EffectViewerSteps` | The step functions, 0 at the end | sure |
| `data_ov007_021b2fb0` to `021b2fcc` | `gOv007_TextLarge`, `Right`, `Left`, `Middle`, `Small`, `No`, `Yes` | 大, 右, 左, 中, 小, なし, あり | sure |
| `data_ov007_021b2fd4`, `021b2fdc`, `021b2fe8`, `021b2ff4` | `gOv007_ReflectionTexts`, `gOv007_SizeTexts`, `gOv007_PositionTexts`, `gOv007_MenuFormat` | Printed behind 反射, 段階, 位置; the whole menu | sure |
| `data_ov007_021b30b8` | `gOv007_Attacks` | 19 lines of 0x20 bytes: script, name, sounds, frames | sure |
| nine lists from `021b3078` to `021b30ae` | `gOv007_SoundFrames...` | Named after the attack and the size that use them; `...Once` is that of all others | sure |
| 18 strings from `021b3324` to `021b3458` | `gOv007_NameE1001` to `gOv007_NameE1030` | The number at the start of the string | sure |
| `data_ov007_021b346c` | `gOv007_CardPathFormat` | "/card128/%04d.5tx" | sure |
| `data_ov007_021b3480`, `021b3488`, `021b34c4` | `gOv007_SceneState`, `gOv007_GameText`, `gOv007_FontBuffer` | The number of the step; given to `func_0202adf8`; given to the font loader with the size 0x80000 | sure |
| `data_ov007_022334d0`, `0223352c` | `gOv007_Menu`, `gOv007_View` | The two objects | sure |
| `data_ov007_022334c4`, `02233520` | `gOv007_MenuDestructor`, `gOv007_ViewDestructor` | Third argument of `__register_global_object` | sure |

Left:

- Because of the baseline: `data_ov007_021b3318`, the name of the last attack, "E0019".
- Places inside an object: `data_ov007_021b30bc` and `021b30c0` (`gOv007_Attacks`), `021b343c` (the
  second half of `gOv007_NameE1015`), and the labels from `021b3a1c` to `0223194e` (the font buffer).

Notes:

- 段階 is "step"; its three values are 小, 中, 大 (small, middle, large), so the code says size.
- `Ov007_StartAttack` and `Ov007_SetPosition` both get the position; what the scripts do with the
  flag 0x4000, set when nothing is reflected, is not known, only when it is set.
- `Ov007_SetPosition` was `void f(void)`: it passes its second argument on without touching it.
- `gOv007_Attacks` is one object, with a line in `proven_objects.txt`; the source of its largest part
  begins 8 bytes later.
- Likely, not proven: that the scripts load the picture of a card when they see `FLAG_NEW_MONSTER`.
- Shared headers, only extended: `scene2d.h` (`KEY_SELECT`, `KEY_X`, `Keys.repeatedFast` with
  `func_020057c8`, which sets its times) and `script_player.h` (`func_02021650`, `VALUE_LOOK`).
