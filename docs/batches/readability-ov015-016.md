# Readability: overlays 15 and 16 (EUR)

The same work as in [`readability-ov009-023.md`](readability-ov009-023.md), on two more overlays.
Names, types, constants, comments and layout only: every function has the same bytes and
relocations as before.

## What they are

| Overlay | Row of the scene table (`data_020c4204`) | So |
|---|---|---|
| 15 | メール (mail) and メール送信 (send mail), together with overlay 5 | reads the messages of the other duelists: a list on the touch screen, and the text of the chosen one. The second row's function only returns 0 |
| 16 | 友達メニュー (friend menu), together with overlay 5 | the Wi-Fi friends: a page to type a friend code, and the roster with the duels won, lost and drawn |

## Count

| | functions | data | left because of the baseline |
|---|---:|---:|---:|
| overlay 15 | 72 of 72 | 29 of 42 | 0 |
| overlay 16 | 77 of 78 | 95 of 100 | 2 (1 function, 1 data) |

Shared headers, only extended: `ov005_core.h` (the tree and the list that overlay 5 draws from it),
`pda_screen.h` (the dialog with YES and NO, the erase button), `scene2d.h` (`ATTR01_32X32` and
`KEY_X`). New: `friend.h`. `ov015_core.h` and `ov016_core.h` replace the old notes.

## Overlay 15

Six names were there already; "(was ...)" marks them, with the reason for the change.

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov015_021b2280` | `Ov015_AddScrollBarSprite` | One cell at the place of an arrow or the thumb | sure |
| `func_ov015_021b2334`, `021b2348` | `Ov015_ConstructScrollBar`, `Ov015_DestructScrollBar` | Used by `__sinit_ov015_021b5b14`; they call those of overlay 5's scroll bar, the base of this one | sure |
| `func_ov015_021b235c` | `Ov015_ClearScrollBar` | Fills 0xa4 bytes with 0, calls `Ov005_ClearScrollBar` | sure |
| `021b238c` (was `UpdateScrollTarget`) | `Ov015_GetScrollValue` | Every caller wants the value; it is worked out again only when the thumb moved | sure |
| `func_ov015_021b23f4` | `Ov015_SetScrollValue` | Limits it and puts the thumb there | sure |
| `func_ov015_021b2450`, `021b2480`, `021b2488` | `Ov015_SetScrollRange`, `Ov015_GetScrollMin`, `Ov015_GetScrollMax` | The two limits | sure |
| `func_ov015_021b2490` | `Ov015_SetScrollPage` | Gets 151, the height of the list; sets the step of overlay 5's `page` | sure |
| `func_ov015_021b24f4` | `Ov015_CanScroll` | 0 when both limits are the same | sure |
| `func_ov015_021b2514` | `Ov015_PlaceScrollBarPart` | Fills the areas of the arrows, then track and thumb | sure |
| `func_ov015_021b25f8` | `Ov015_SetScrollBarCells` | Looks up six cells | sure |
| `func_ov015_021b2630` | `Ov015_UpdateScrollBar` | Calls `Ov005_UpdateScrollBar`, adds three sprites | sure |
| `func_ov015_021b27d8` | `Ov015_AddButtonSprite` | One cell at the place of the button | sure |
| `func_ov015_021b285c`, `021b2860` | `Ov015_ConstructButton`, `Ov015_DestructButton` | Empty; `__sinit_ov015_021b5b40` and the destructor of the screen call them with the button | sure |
| `func_ov015_021b2864` to `021b2890` | `Ov015_ClearButton`, `Ov015_SetButtonCallback`, `Ov015_SetButtonKind`, `Ov015_SetButtonArea` | They set the members that `Ov015_UpdateButton` reads | sure |
| `func_ov015_021b28a8` | `Ov015_IsButtonDown` | Chooses between the two cells | sure |
| `func_ov015_021b28f0` | `Ov015_SetButtonCells` | Looks up two cells: the return arrow, plain and pressed | sure |
| `func_ov015_021b2924` | `Ov015_UpdateButton` | Touch, state, callback, sprite | sure |
| `021b2b08`, `021b2b80` (were `SelectVramBank`, `SelectVramBankSub`) | `Ov015_GetLayerTiles`, `Ov015_GetLayerMap` | They select nothing: they return the address of the tiles or the map of one of eight layers | sure |
| `021b2bf8` (was `RegisterCallbacks`) | `Ov015_InitSpriteProxies` | It only calls `NNS_G2dInitImageProxy` and `NNS_G2dInitImagePaletteProxy` | sure |
| `func_ov015_021b2c18` | `Ov015_DrawTitle` | "Tutorial", "Puzzle" or "Mail" in the middle of an area | sure |
| `func_ov015_021b2db8`, `021b2ddc`, `021b30f0` | `Ov015_ClearTiles`, `Ov015_ClearMap`, `Ov015_WriteMap` | Work on the addresses above | sure |
| `func_ov015_021b2df8` | `Ov015_LoadBackground` | Loads one of six 5bg files to a layer | sure |
| `021b3028` (was `DrawStatusFields`) | `Ov015_LoadSpriteGraphics` | It draws nothing: it loads the ncgr and the nclr file | sure |
| `func_ov015_021b30b0` | `Ov015_LoadSpriteBanks` | Loads the nanr and the ncer file | sure |
| `func_ov015_021b3168`, `021b316c` | `Ov015_ConstructCursor`, `Ov015_DestructCursor` | As for the button | sure |
| `021b3170` (was `InitScroller`) | `Ov015_InitCursor` | Its object is the frame around the chosen row; it does not scroll | sure |
| `func_ov015_021b31f0`, `021b3240`, `021b3520` | `Ov015_SetCursorArea`, `Ov015_SetCursorRange`, `Ov015_SetCursorRow` | They set the members | sure |
| `func_ov015_021b3280` | `Ov015_UpdateCursor` | Moves it, follows the touch, adds the sprite | sure |
| `func_ov015_021b34a4`, `021b34cc` | `Ov015_MoveCursorUp`, `Ov015_MoveCursorDown` | Start a move; called for the keys up and down | sure |
| `func_ov015_021b3528` | `Ov015_GetMailPath` | Puts the letter of the language for '#' | sure |
| `func_ov015_021b3578`, `021b35d0` | `Ov015_LoadSubjects`, `Ov015_GetSubject` | Mail_Indx and Mail_Subject | sure |
| `func_ov015_021b3614` | `Ov015_ReadMessage` | Reads from Mail_Text | sure |
| `func_ov015_021b36c4` | `Ov015_GetListScrollMax` | Height of all rows without the 151 pixels on the screen; the upper limit of the bar | sure |
| `func_ov015_021b3718` | `Ov015_InsertPlayerName` | Copies a text with the player's name for "^p" | sure |
| `func_ov015_021b37fc`, `021b3e14` | `Ov015_OpenMail`, `Ov015_CloseMail` | Draws a message in place of the list, and the way back | sure |
| `func_ov015_021b3d2c` | `Ov015_DrawNoMail` | "You have no mail." | sure |
| `func_ov015_021b3ecc` | `Ov015_GetMailRow` | The list's callback for the text and the icons of a row | sure |
| `func_ov015_021b3f80`, `021b3f98`, `021b4040` | `Ov015_OnReturnButton`, `Ov015_OnRowTouched`, `Ov015_OnListScrolled` | Callbacks of the button and the list | sure |
| `func_ov015_021b405c`, `021b43a8` | `Ov015_UpdateList`, `Ov015_DrawList` | The list with input, and without while it fades | sure |
| `func_ov015_021b429c`, `021b4574` | `Ov015_ReadListKeys`, `Ov015_ReadMessageKeys` | The keys of the two pages | sure |
| `func_ov015_021b4444` | `Ov015_UpdateMessage` | Scrolls the message | sure |
| `func_ov015_021b46c8`, `021b4740` | `Ov015_FadeLayerOut`, `Ov015_FadeLayerIn` | Mix BG0 and the sprites with BG3, the background | sure |
| `func_ov015_021b47cc` to `021b59a4` | `Ov015_StartMail`, `Ov015_LoadMailGraphics`, `Ov015_FadeMailIn`, `Ov015_UpdateMail`, `Ov015_FadeMailOut`, `Ov015_FinishMail` | The six steps, in the order of the table | sure |
| `func_ov015_021b5a14` | `Ov015_RunMailScene` | Row "mail" of the scene table; walks through the steps | sure |
| `func_ov015_021b5a64` | `Ov015_RunSendMailScene` | Row "send mail"; returns 0 | the name is only that of the table |
| `func_ov015_021b5a6c` | `Ov015_DestructMailScreen` | Registered as the destructor of the screen | sure |
| `data_ov015_021b5a8c`, `021b5ae8` | `gOv015_ButtonCells`, `gOv015_ListIcons` | Cells of /DataRoom/parts, looked at: the return arrow; "NEW", an open and a closed letter | sure |
| `data_ov015_021b5ac8` | `gOv015_TextColours` | Eight colours, a palette is made of each | sure |
| `data_ov015_021b5b0c`, `021b5d30` | `gOv015_LanguageLetters`, `gOv015_LanguageMark` | "JEGFIS" and "#" | sure |
| `data_ov015_021b5ba0`, `021b5bb0`, `021b5cbc` | `gOv015_SpriteFiles`, `gOv015_BackgroundFiles`, `gOv015_MailFiles` | Tables of paths | sure |
| 13 strings from `021b5bc8` to `021b5d14` | `gOv015_Path...` | Named after the file | sure |
| `data_ov015_021b5cc8` | `gOv015_MailSteps` | The step functions, 0 at the end | sure |
| `data_ov015_021b5d4c`, `021b5e44` | `gOv015_ScrollBar`, `gOv015_MailScreen` | The two objects | sure |
| `data_ov015_021b5d40`, `021b5e28` | `gOv015_ScrollBarDestructor`, `gOv015_MailScreenDestructor` | Third argument of `__register_global_object` | sure |
| `data_ov015_021b5df0`, `021b5e04`, `021b5e34` | `gOv015_PaletteProxy`, `gOv015_ImageProxy`, `gOv015_Allocator` | Given to the three functions of the library with these names | sure |

Left: 13 labels from `data_ov015_021b5e54` on, places inside `gOv015_MailScreen`.

## Overlay 16

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov016_021b2280`, `021b22c8`, `021b22d8`, `021b23b4` | `Ov016_SwapFriends`, `Ov016_CompareFriends`, `Ov016_SortFriends`, `Ov016_SortRoster` | Three copies of 0x54 bytes; a difference; a sort with both; the sort of those in use | sure |
| `func_ov016_021b23f0`, `021b2788`, `021b27cc` | `Ov016_InitFriendMenu`, `Ov016_UpdateFriendMenu`, `Ov016_FinishFriendMenu` | The three steps, in the order of the table | sure |
| `func_ov016_021b2824` | `Ov016_RunFriendMenuScene` | Row of the scene table; walks through the steps | sure |
| `func_ov016_021b287c`, `021b28f4` | `Ov016_IsTouchInRect`, `Ov016_IsReleaseInRect` | Compare the touched point, or where it was let go, with a button | sure |
| `func_ov016_021b296c`, `021b2a8c`, `021b60cc` | `Ov016_DrawCentredSpriteText`, `Ov016_AddTextSprites`, `Ov016_DrawSpriteText` | Draw a text into sprite tiles, and add those sprites | sure |
| `func_ov016_021b2b24` and nine more | `Ov016_Construct...`, `Ov016_Destruct...` for the menu, the code input, the dialog, the roster and the friend | Empty; given to `__register_global_object` with the object | sure |
| `func_ov016_021b2b2c`, `021b2cf4` | `Ov016_InitMenu`, `Ov016_FreeMenu` | Start and end of the menu object | sure |
| `func_ov016_021b2d4c`, `021b2f6c`, `021b3174`, `021b32f0` | `Ov016_AddMenuSprites`, `Ov016_UpdateMenu`, `Ov016_ReadMenuInput`, `Ov016_DoMenuAction` | Sprites, states, keys and touch, and what a choice does | sure |
| `func_ov016_021b3498`, `021b3560`, `021b3594` | `Ov016_AddSprite`, `Ov016_AddSpriteAt`, `Ov016_AddButtonSprite` | A cell at a button, at a point, at a button with an offset | sure |
| `func_ov016_021b35dc`, `021b3650`, `021b398c`, `021b39e4` | `Ov016_ClearPage`, `Ov016_LoadMenuPage`, `Ov016_LoadSprites`, `Ov016_DrawMenuHelp` | Files of en_sita; texts 0x6bb and 0x6bc | sure |
| `func_ov016_021b3a78` | `Ov016_SplitFriendCode` | Three groups of four digits for "%04d-%04d-%04d" | sure |
| `func_ov016_021b3b14`, `021b4204`, `021b423c`, `021b47c8` | `Ov016_OpenCodeInput`, `Ov016_CloseCodeInput`, `Ov016_AddCodeSprites`, `Ov016_UpdateCodeInput` | The page with the files fc_ue and fc_sita | sure |
| `func_ov016_021b4c14` | `Ov016_PressCodeKey` | Twelve digits, arrows, erase; OK gives the code to `DWC_CheckFriendKey` | sure |
| `func_ov016_021b509c`, `021b5154`, `021b5188` | `Ov016_AddCodeSprite`, `Ov016_AddCodeSpriteAt`, `Ov016_AddCodeDigits` | The digits on the upper screen | sure |
| `func_ov016_021b5244`, `021b5284`, `021b5390`, `021b5414` | `Ov016_IsCodeKeyReleased`, `Ov016_FindTouchedCodeKey`, `Ov016_GetChosenKey`, `Ov016_GetKeyButton` | The keys on the touch screen | sure |
| `func_ov016_021b5424` | `Ov016_PulseColours` | The same as `Ov009_PulseColours` | sure |
| `func_ov016_021b5544`, `021b5a28`, `021b5a6c`, `021b5dd0` | `Ov016_OpenDialog`, `Ov016_CloseDialog`, `Ov016_UpdateDialog`, `Ov016_AddDialogSprites` | The same dialog as in overlays 17 and 19, here with YES and NO as well | sure |
| `func_ov016_021b61dc`, `021b6324`, `021b6350`, `021b6688`, `021b6f08` | `Ov016_OpenRoster`, `Ov016_CloseRoster`, `Ov016_AddRosterSprites`, `Ov016_UpdateRoster`, `Ov016_DoRosterAction` | The page of the list, text 0x6b9 | sure |
| `func_ov016_021b700c` | `Ov016_EraseFriend` | Called for YES to "erase?"; moves the later friends up and clears the last record | sure |
| `func_ov016_021b7230`, `021b7504`, `021b5fb0`, `021b6074` | `Ov016_LoadRosterGraphics`, `Ov016_DrawRosterRow`, `Ov016_DrawNumber`, `Ov016_AddNumberSprite` | Rows of names and three numbers | sure |
| `func_ov016_021b75c8`, `021b7694` | `Ov016_SetScrollBar`, `Ov016_GetTouchedRow` | As in overlay 19 | sure |
| `func_ov016_021b894c`, `021b8a30`, `021b8b10`, `021b8bf4`, `021b8cd8` | `Ov016_LoadFace`, `Ov016_LoadHair`, `Ov016_LoadClothes`, `Ov016_LoadDisk`, `Ov016_LoadSpirit` | The files of /CharaMake and /Bustup with the number from `looks` | sure |
| `func_ov016_021b7718` | `Ov016_SendFriendPalettes` | Called at the vertical blank; copies the palettes and frees the files | sure |
| `func_ov016_021b77cc`, `021b7fbc`, `021b8040`, `021b82e4`, `021b83a0` | `Ov016_InitFriendInfo`, `Ov016_FreeFriendInfo`, `Ov016_AddFriendSprites`, `Ov016_UpdateFriendInfo`, `Ov016_DrawFriendInfo` | The figure of the chosen friend, with name, deck, title and levels | sure |
| `data_ov016_021b8de8`, `021b8e04`, `021b8e14`, `021b8e24` | `gOv016_EnSitaFiles`, `gOv016_FcSitaFiles`, `gOv016_FcUeFiles`, `gOv016_PdaSpriteFiles` | Four paths each | sure |
| `data_ov016_021b8df8` | `gOv016_CursorColours` | Given to `Ov016_PulseColours` | sure |
| `data_ov016_021b8e34`, `021b8e5c` | `gOv016_ScrollBarAreas`, `gOv016_FloatOffsets` | Copied to overlay 5's bar; the heights at which the spirit floats | sure |
| `data_ov016_021b8f80` | `gOv016_FriendMenuSteps` | The step functions, 0 at the end | sure |
| `data_ov016_021b9000`, `021b9184`, `021b918e` to `021b91ac`, `021b9374`, `021b937e` | `gOv016_MenuButtons`, `gOv016_CodeButtons`, `gOv016_LeftButton`, `gOv016_RightButton`, `gOv016_OkButton`, `gOv016_EraseAllButton`, `gOv016_RosterBackButton`, `gOv016_RosterButtons` | Records of ten bytes; the cells drawn there | sure |
| `data_ov016_021b92b4`, `021b939c`, `021b9454` | `gOv016_FriendCodeFormat`, `gOv016_CountFormat`, `gOv016_NumberFormat` | "%04d-%04d-%04d", "%02d", "%d" | sure |
| 56 strings from `021b8f90` to `021b9720` | `gOv016_Path...` | Named after the file | sure |
| `data_ov016_021b9740`, `021b9748`, `021b9784` | `gOv016_SceneState`, `gOv016_GameText`, `gOv016_Friends` | The number of the step; given to `func_0202adf8`; loaded and saved, 60 records | sure |
| `data_ov016_021bab44`, `021babec`, `021bac38`, `021bac64`, `021bb2c4` | `gOv016_Menu`, `gOv016_CodeInput`, `gOv016_Dialog`, `gOv016_Roster`, `gOv016_FriendInfo` | The five objects | sure |
| `data_ov016_021bb1b0` | `gOv016_FriendPalettes` | The nclr files of the five parts, until `Ov016_SendFriendPalettes` sends them | sure |
| `data_ov016_021bab38`, `021babe0`, `021bac2c`, `021bac58`, `021bb1a4` | `gOv016_...Destructor` | Third argument of `__register_global_object` | sure |
| `data_ov016_021bac8c`, `021baca4`, `021bb1c4` to `021bb284` | `gOv016_NameBuffer`, `gOv016_TextBuffer`, `gOv016_NcerPath`, `gOv016_NanrPath`, `gOv016_NcgrPath`, `gOv016_NclrPath` | A name, tiles of a text, and four paths are made there | sure |

Left:

- Because of the baseline: `func_ov016_021b8774`, which loads the figure and its five parts, and
  `data_ov016_021b940c`, the four path buffers. One line of the baseline is about these two.
- Places inside an object: `data_ov016_021b900a` and `021b9014` (`gOv016_MenuButtons`),
  `021ba740` (`gOv016_Friends`), `021bb3c4` (`gOv016_FriendInfo`).

## Notes

- A friend without looks was not met since the code was typed: the code makes a record without them,
  and overlay 4 fills them in (`func_ov004_021ce364`, `func_ov004_021d38c4`). The roster then shows
  the MisetteiBU files ("not set"), a red figure with a "?" on its head.
- A guess, marked as likely in the source: `Mail.unk2` is the day the message came.
- Not known: `Friend.unk4c` and `unk53`, `Roster.unk18` and `unk1c`, and the last parameter of
  `Ov016_PulseColours`, which nothing reads.
- A bug of the original, kept: after the key right, `Ov016_UpdateRoster` draws friend n - 1 into the
  tiles of friend n + 1. Rows 2 to 6 then show the names of other friends, two places off.
- `Friend` is now in `include/game/friend.h`. Overlay 4 had the same record as `Ov004Record`, which
  is the same type from now on; four files of overlay 4 use the new names of its members.
- Overlay 10 has the scroll bar, the button, the cursor and the layers of overlay 15 a second time.
- `ov015_mail.cpp` stays C++. As C, all functions that reach the screen through the variable before
  it come out shorter.
- `Ov015_GetSubject` reads the index as words, `Ov016_LoadRosterGraphics` keeps a pointer in an int,
  and three functions of the mail set a pointer that nothing uses: plain forms do not match.
- `config/eur/proven_objects.txt` has one more line, `gOv016_FriendInfo`.
- `tools/cross_region_aliases.json` and `tools/corpus/matched-pairs-eur.jsonl` still have old names.
- USA and JPN are unchanged.
