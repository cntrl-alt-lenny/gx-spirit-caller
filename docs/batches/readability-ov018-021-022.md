# Readability: overlays 18, 21 and 22 (EUR)

The pilot of overlay 20 ([`readability-pilot-ov020.md`](readability-pilot-ov020.md)) repeated on
three small overlays. Names, types, constants, comments and layout only: every object has the same
bytes and relocations as before.

## What they are

The table of scenes in main (`data_020c4204`) has rows {function, overlay, second overlay, Japanese
name}. Together with the files that each overlay opens:

| Overlay | Row | Files | So |
|---|---|---|---|
| 18 | 24: 0x021ace14, タイトル (title) | `/Title/...` | title screen: animation, "Continue" / "New Game", warning before a new game |
| 21 | 25: 0x021aa4a0, クレジット (credits) | `/credit/...`, `/card128/%04d.5tx`; its own data holds the staff names | credits, and on the touch screen a game of pairs with the player's cards |
| 22 | 26: 0x021ab460, ゲームオーバー (game over) | `/Gameover/...` | game over screen |

## Count

| | functions | data | left because of the baseline |
|---|---:|---:|---:|
| overlay 22 | 15 of 15 | 18 of 27 | 7 |
| overlay 18 | 29 of 29 | 44 of 70 | 12 |
| overlay 21 | 40 of 40 (two had names) | 168 of 234 | 0 |

"Because of the baseline": a file with a line in `tools/reference_baseline.txt` mentions the symbol,
even when the line itself is about another symbol.
The other data left are labels inside larger variables, not variables of their own.

New: `include/game/scene2d.h` holds what these scenes share (registers, sprites, backgrounds,
texts, and what the functions of main do). `ov018_core.h`, `ov021_core.h` and `ov022_core.h` hold
the types of each overlay and replace the old notes.

## Overlay 22

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov022_021aa4a0` | `Ov022_VBlank` | Given to `func_02005800`, which calls it at each vertical blank | sure |
| `func_ov022_021aa540` | `Ov022_LoadBackground` | Loads a file of the path table to a layer, as `Ov018_LoadBackground` | sure |
| `func_ov022_021aa680` | `Ov022_SetBackgroundSaturation` | Converts the palettes of the backgrounds with a new saturation | sure |
| `func_ov022_021aa6e0` | `Ov022_AddCellSprites` | As in overlay 20 | sure |
| `func_ov022_021aa758` | `Ov022_InitGameOver` | Step 0: clears the object, sets up the screens | sure |
| `func_ov022_021aaa34` | `Ov022_LoadGameOverGraphics` | Step 1: loads the backgrounds and sprites of /Gameover | sure |
| `func_ov022_021aabe8` | `Ov022_FadeInGameOver` | Step 2: brightness from black | sure |
| `func_ov022_021aadf0` | `Ov022_AnimateGameOver` | Step 3: letters, flash, wait for B or 900 frames | sure |
| `func_ov022_021ab330` | `Ov022_FadeOutGameOver` | Step 4: brightness to black | sure |
| `func_ov022_021ab3f0` | `Ov022_FinishGameOver` | Step 5: frees the files | sure |
| `func_ov022_021ab460` | `Ov022_RunGameOverScene` | Row 26 of the scene table; walks through the steps | sure |
| `func_ov022_021ab4b0` | `Ov022_Rgb555ToHsv` | Same code as in overlay 20 | sure |
| `func_ov022_021ab5c8` | `Ov022_HsvToRgb555` | Same code as in overlay 20 | sure |
| `func_ov022_021ab760` | `Ov022_AdjustSaturation` | Adds to the saturation of each colour | sure |
| `func_ov022_021ab804` | `Ov022_AdjustBrightness` | Adds to the value (V of HSV) of each colour and changes nothing else | sure |
| `data_ov022_021ab8a8` | `gOv022_LetterWidths` | Used for the places of the letters; fits the drawn cells | sure |
| `data_ov022_021ab8e4` | `gOv022_Messages` | Six messages by language; the cells spell GAME OVER, FINE PARTITA, FIN DEL JUEGO | sure |
| `data_ov022_021ab9bc` | `gOv022_GameOverSteps` | The step functions, 0 at the end | sure |
| `data_ov022_021abaa0` | `gOv022_Allocator` | As in overlay 20 | likely |
| `data_ov022_021abab0` | `gOv022_PaletteProxy` | Given to `NNS_G2dInitImagePaletteProxy` | sure |
| `data_ov022_021abac4` | `gOv022_ImageProxy` | Given to `NNS_G2dInitImageProxy` | sure |
| `data_ov022_021abae8` | `gOv022_GameOver` | 0x1154 bytes, cleared in step 0 | sure |
| `data_ov022_021ab8fe` | `gOv022_MessageLengths` | The length in the first record of `gOv022_Messages`, read with the same stride | sure |
| `data_ov022_021abaf8`, `021abf14` | `gOv022_UpperSprites`, `gOv022_LowerSprites` | Sprite lists for the two engines | sure |
| `data_ov022_021ac330` | `gOv022_UnusedControl` | Set up by `func_0207e8b8`; nothing else uses it | likely |
| `data_ov022_021ac364`, `021ac368` | `gOv022_AnimationBank`, `gOv022_CellBank` | Filled by the loads of nanr and ncer | sure |
| `data_ov022_021ac36c`, `021ac56c` | `gOv022_UpperColours`, `gOv022_LowerColours` | Copies of the palettes of the backgrounds | sure |
| `data_ov022_021ac76c`, `021ac96c` | `gOv022_ShownUpperColours`, `gOv022_ShownLowerColours` | What VBlank copies to the video memory | sure |
| `data_ov022_021acc08` | `gOv022_LetterColours` | Copy of the first sprite palette | sure |

Left: `data_ov022_021ab9a0` and the six paths in it, which have six baseline lines; `data_ov022_021ac7f4` and `data_ov022_021acaa0`, places in the middle of `gOv022_GameOver`.

The last eleven names are places inside larger variables; the symbols exist because the original
code loads their addresses. Except for `gOv022_MessageLengths`, the code writes plain members of
`gOv022_GameOver`, which its line in `config/eur/proven_objects.txt` allows.

## Overlay 18

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov018_021aa4a0` | `Ov018_VBlank` | Given to `func_02005800`; sets the scroll registers | sure |
| `func_ov018_021aa5fc` | `Ov018_LoadBackground` | Path table, then a load with extended palette, now or in VBlank | sure |
| `func_ov018_021aa794` | `Ov018_LoadBackground16` | The same without extended palette; the only file it loads, MaruC, has 16 colours | sure |
| `func_ov018_021aa818` | `Ov018_GetSpriteLanguage` | Row of the sprite table: the saved language, or the version for the whirl | sure |
| `func_ov018_021aa880` | `Ov018_LoadSpriteGraphics` | Loads ncgr and nclr | sure |
| `func_ov018_021aa920` | `Ov018_LoadSpriteBanks` | Loads nanr and ncer | sure |
| `func_ov018_021aa978` | `Ov018_FreeSpriteBanks` | Frees those two | sure |
| `func_ov018_021aa9b8` | `Ov018_PulseColours` | Darkens and back in 60 frames; for the current choice | sure |
| `func_ov018_021aaa3c` | `Ov018_BlinkColours` | Bright and normal every two frames; after the choice | sure |
| `func_ov018_021aaa88` | `Ov018_AddCellSprites` | As in overlay 20 | sure |
| `func_ov018_021aaaf0` | `Ov018_AddNewGameSprites` | Draws cells 2 and 3 of StartObj: "NEW GAME" | sure |
| `func_ov018_021aabd8` | `Ov018_AddContinueSprites` | Draws cells 0 and 1: "CONTINUE" | sure |
| `func_ov018_021aace4` | `Ov018_AddWhirlSprites` | Draws and plays /Title/Uzu (whirl) | sure |
| `func_ov018_021aad64` | `Ov018_CheckSkipTouch` | A touch sets the flag that ends the animation | sure |
| `func_ov018_021aad90` | `Ov018_CheckSkipKeys` | A or B does | sure |
| `func_ov018_021aaddc` | `Ov018_ReadMenuTouch` | Compares the touch with the two words | sure |
| `func_ov018_021ab054` | `Ov018_ReadMenuKeys` | A, up, down | sure |
| `func_ov018_021ab13c` | `Ov018_ReadWarningKeys` | START and B; text 0x322 asks for just these | sure |
| `func_ov018_021ab1c4` | `Ov018_InitTitle` | Step 0 | sure |
| `func_ov018_021ab48c` | `Ov018_LoadTitleBackgrounds` | Step 1: UeGamen and SitaGamen, sky and island | sure |
| `func_ov018_021ab4f4` | `Ov018_FadeInTitle` | Step 2: brightness from black, stream OP1 | sure |
| `func_ov018_021ab694` | `Ov018_RunTitle` | Step 3: animation, menu, warning | sure |
| `func_ov018_021accc8` | `Ov018_FadeOutTitle` | Step 4 | sure |
| `func_ov018_021acda0` | `Ov018_FinishTitle` | Step 5: loads the saved game or starts a new one | sure |
| `func_ov018_021ace14` | `Ov018_RunTitleScene` | Row 24 of the scene table | sure |
| `func_ov018_021ace68` | `Ov018_Rgb555ToHsv` | Same code as in overlay 20 | sure |
| `func_ov018_021acf80` | `Ov018_HsvToRgb555` | Same code as in overlay 20 | sure |
| `func_ov018_021ad118` | `Ov018_DarkenColours` | Lowers V by a share of the lowest V | sure |
| `func_ov018_021ad1f4` | `Ov018_BrightenColours` | Raises V the same way | sure |
| `data_ov018_021ad2e4`, `021ad2f0` | `gOv018_NewGameWidths`, `gOv018_SelectedNewGameWidths` | Used for the touch rectangle of that word; fit the drawn cells | sure |
| `data_ov018_021ad2fc`, `021ad308` | `gOv018_ContinueWidths`, `gOv018_SelectedContinueWidths` | The same | sure |
| `data_ov018_021ad71c` | `gOv018_TitleSteps` | The step functions, 0 at the end | sure |
| `data_ov018_021ad738` | `gOv018_BgFiles` | Three versions of eight background paths | sure |
| `data_ov018_021ad798`, `021ad79c`, `021ad7a0` | `gOv018_SpriteNcgrFiles`, `...Nclr...`, `...Nanr...` | Columns 0 to 2 of the sprite table | sure |
| `data_ov018_021ad860` | `gOv018_Allocator` | As in overlay 20 | likely |
| `data_ov018_021ad870`, `021ad884` | `gOv018_PaletteProxy`, `gOv018_ImageProxy` | Given to the two NNS functions | sure |
| `data_ov018_021ad8a8` | `gOv018_Title` | 0x9b8 bytes, cleared in step 0 | sure |
| 31 strings from `021ad320` to `021ad690` | `gOv018_Path...` | Named after the file | sure |

"No saved game" is `func_02008598`, which tests the number of the slot that `func_020085e4` loads.
The version (0 Japanese, 1 American, 2 European) comes from the last letter of the game code, read
at 0x02006448. Left: `data_ov018_021ad7a4`, the part of the sprite table from the first ncer
on, whose file has two baseline lines; its eleven paths; and `data_ov018_021ad660`, which is the end of a path string.

A bug of the original, noted in the source: when the logo leaves, the planes of the main engine are
computed from those of the sub engine.

## Overlay 21

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov021_021aa4a0` | `Ov021_RunCreditsScene` | Row 25 of the scene table | sure |
| `Audio_Init` | `Ov021_LoadTexts` | Loads fonts, /bin/CARD_* and GAME_Text; no sound. The old name was wrong | sure |
| `func_ov021_021aa5a0` | `Ov021_FreeTexts` | Frees the same files | sure |
| `func_ov021_021aa5cc` | `Ov021_InitScreens` | Video memory banks, with or without 3D | sure |
| `func_ov021_021aa7d8` | `Ov021_CloseScreens` | Layers off, scripts and 3D objects closed | sure |
| `func_ov021_021aa820` | `Ov021_UpdateScripts` | Calls the script player's update; called for each tick | sure |
| `func_ov021_021aa848` | `Ov021_DrawScripts` | Calls its drawing, then swaps the 3D buffers; called once a frame | sure |
| `func_ov021_021aa898` | `Ov021_StartCredits` | Starts both parts | sure |
| `func_ov021_021aa8d4` | `Ov021_FinishCredits` | Ends both parts | sure |
| `Scene_Update` | `Ov021_RunCredits` | The step that runs both parts | sure |
| `func_ov021_021aa9b4`, `021aa9b8` | `Ov021_ConstructStaffRoll`, `Ov021_DestructStaffRoll` | Empty; given to `__register_global_object` | sure |
| `func_ov021_021aa9bc` | `Ov021_InitStaffRoll` | Clears the object, starts SEQ_ENDING | sure |
| `func_ov021_021aa9fc` | `Ov021_EndStaffRoll` | Closes the script | sure |
| `func_ov021_021aaa40` | `Ov021_UpdateStaffRoll` | Three states: wait, scroll, over | sure |
| `func_ov021_021aaad4` | `Ov021_DrawStaffRoll` | Only returns 1. `Ov021_RunCredits` calls it where `Ov009_RunPassword`, which has the same frame, calls functions that draw | likely |
| `func_ov021_021aaadc` | `Ov021_OpenStaffRoll` | Opens the script with /credit/staff_*, draws the first line | sure |
| `func_ov021_021aab7c` | `Ov021_ScrollStaffRoll` | Moves the layer, draws the next line every 16 pixels, changes the picture | sure |
| `func_ov021_021aad5c` | `Ov021_ShowStaffRoll` | Turns the layer of the names on or off | sure |
| `func_ov021_021aadbc` | `Ov021_InitStaffRollLayer` | Its control, palette and map | sure |
| `func_ov021_021aae68` | `Ov021_DrawStaffRollLine` | Draws one text of the tables below, centred | sure |
| `func_ov021_021aaf54`, `021aaf58` | `Ov021_ConstructPairGame`, `Ov021_DestructPairGame` | As above | sure |
| `func_ov021_021aaf5c` | `Ov021_InitPairGame` | Clears the object, lists the cards | sure |
| `func_ov021_021ab05c` | `Ov021_EndPairGame` | Closes the script | sure |
| `func_ov021_021ab090` | `Ov021_UpdatePairGame` | States: wait, choose, compare | sure |
| `func_ov021_021ab150` | `Ov021_DealCards` | Picks and shuffles the cards of a round and loads their pictures | sure |
| `func_ov021_021ab148` | `Ov021_DrawPairGame` | The same | likely |
| `func_ov021_021ab3fc` | `Ov021_ChooseCard` | Cursor by keys or touch; turns the card | sure |
| `func_ov021_021ab6c0` | `Ov021_CompareCards` | Compares two turned cards, counts the pair or turns them back | sure |
| `func_ov021_021ab9d0` | `Ov021_TurnCard` | Sets the two flags that turn the card at the cursor | sure |
| `func_ov021_021aba18` | `Ov021_PickCards` | Five different cards at random from the list | sure |
| `func_ov021_021abaa0` | `Ov021_ShuffleCards` | Ten places, each card twice | sure |
| `func_ov021_021abb40` | `Ov021_GetRandom` | Linear congruential generator on a member | sure |
| `func_ov021_021abb6c` | `Ov021_ShowPairGame` | Turns the layer of the texts on or off | sure |
| `func_ov021_021abbc8` | `Ov021_InitPairGameLayer` | Its control, palette and map | sure |
| `func_ov021_021abcac` | `Ov021_DrawCardName` | Name of the card at the cursor, when face up | sure |
| `func_ov021_021abd78` | `Ov021_DrawScore` | Text 0x30d "SCORE" with "%s: %d" | sure |
| `data_ov021_021abea0` | `gOv021_CreditsSteps` | The step functions | sure |
| `data_ov021_021ac874` | `gOv021_RollPictures` | Numbers given to the script for staff_01 to staff_11 | sure |
| `data_ov021_021ac8a0`, `021ac9e0` | `gOv021_RollTextsEnglish`, `gOv021_RollTextsJapanese` | 80 strings each, chosen by the version | sure |
| `data_ov021_021acb20` | `gOv021_RollLines` | Text number of each line, -1 for an empty one | sure |
| `data_ov021_021ace58`, `021ace6c` | `gOv021_CardPathFormat`, `gOv021_ScoreFormat` | The strings | sure |
| `data_ov021_021ace80` | `gOv021_Credits` | Step, 3D flag | sure |
| `data_ov021_021ace8c` | `gOv021_GameText` | Given to `func_0202adf8` | sure |
| `data_ov021_021acec8` | `gOv021_FontBuffer` | Given to the font loader with the size 0x80000, which ends where the next variable begins | sure |
| `data_ov021_0222ced4`, `0222cf44` | `gOv021_StaffRoll`, `gOv021_PairGame` | The two objects | sure |
| `data_ov021_0222cec8`, `0222cf38` | `gOv021_StaffRollDestructor`, `gOv021_PairGameDestructor` | Third argument of `__register_global_object` | sure |
| 154 strings from `021abeb8` to `021ac84c` | `gOv021_RollTextJnn`, `...Enn`, `...nn` | Place nn in the Japanese table, the English one, or both | sure |

Left:

- `data_ov021_021ad7d4` is a place inside the font buffer. It got a label because `relocs.txt` took
  the address in `Ov021_RunCreditsScene` for overlay 21. The code passes it on with the number 9,
  and row 23 of the scene table is the same pair: the password scene. `relocs.txt` says so now.
- `data_ov021_021ace14` is not a variable but line 189 of `gOv021_RollLines`: 206 lines end exactly
  at the next variable. The other labels are places inside the font buffer.

## Notes

- Not known: `func_020379f8`, what exactly bit 0 of a card's
  byte in the saved game means (`func_0202bb20`), and the `unk` members.
- Numbers of sounds: the names are in `/sound/sound_data.sdat`. Music numbers count the 40 sequences
  that the file uses, then its streams: 0x26 is `SEQ_ENDING`, whose own number there is 48. The
  number of an effect is 49 + the number of its archive.
- The commits 41029cd29, 321efbf1f and 910e4f045 do not pass `check_references.py`, because of
  overlay 22: it reached members through the larger variables. 865d132c5 corrects that and passes.
- A name in `include/game/prototypes.h` that USA also has as an address was changed there by hand;
  no USA or JPN file that includes the header uses it.
- The saved game is one structure, `data_02104f4c` in `scene2d.h`; the macro `SAVED_LANGUAGE` is
  gone.
- `gOv021_PairGame.c` differs in form, not in bytes: it is aligned to 4 now, and its address is a
  multiple of 4 anyway.
- USA and JPN are unchanged.
