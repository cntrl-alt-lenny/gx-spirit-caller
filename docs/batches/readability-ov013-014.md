# Readability: overlays 13 (Duel Academy) and 14 (character creation), EUR

Names, types, constants, comments and layout, after [`docs/source-style.md`](../source-style.md) and
the same way as [overlays 17 and 19](readability-ov017-019.md). Every changed object was compiled
before and after and compared: bytes and relocations by address are the same.

The scene table in main (0x020c4204) names the scenes アカデミア (Academia) and キャラ作成 (character
creation). Overlay 13 runs on top of overlay 0, overlay 14 together with overlay 5.

- **Overlay 13:** the player chooses a place on the campus. Its picture comes up on the upper screen
  and a script runs there. The code was probably made from that of the player's room, overlay 12:
  four steps that nothing sets, a table of menus ("Bed", "Duelist Menu" ...), the text "This is your
  room" and most of the paths (`MyRoom/...`, `map/...`) belong to the room.
- **Overlay 14:** the scene goes to the name keyboard of overlay 5 first, and shows its own screens
  only after that. "Name" opens the keyboard again.

No new line in `config/eur/proven_objects.txt` is needed.

## Headers

- `ov013_core.h` and `ov014_core.h`, both on `scene2d.h`.
- `scene2d.h` now also has the bits of the saved looks (from `ov017_core.h`) and the steps of a scene
  (from `pda_screen.h`), because overlay 14 uses them. In `data_021040ac`, `titleResult` is `result`
  now, with `choice` behind it: the academy uses the same two words when the player comes back from
  the shop.

## Main, overlays 0 and 5

No new names. What is known about their functions stands beside the declarations in the two headers,
for example that `func_ov000_021ae394` opens a menu and `func_ov000_021b13b8` runs a script.

## Overlay 13

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov013_021c9d60` | `Ov013_OnVBlank` | Ov013_StartAcademy gives it to func_02005800, which sets the vertical blank callback | sure |
| `func_ov013_021c9d74` | `Ov013_InitAcademy` | Step 0: clears the work, sets video memory and engines up, loads the texts | sure |
| `func_ov013_021ca024` | `Ov013_LoadNewBackground` | Loads the file at +0x20c of the work into BG0 and clears the pointer; nothing in the overlay sets it | sure |
| `func_ov013_021ca15c` | `Ov013_LoadBackgrounds` | Loads Academy_Sita into BG1 of the main engine and b_bg101 into BG1 of the sub engine | sure |
| `func_ov013_021ca2b8` | `Ov013_OpenPlaceMenu` | Joins the names of three open places (texts 0x70c + n) under "Where will you go?" and opens a menu | sure |
| `func_ov013_021ca42c` | `Ov013_StartAcademy` | Step 1: layers, backgrounds, window, music, first menu | sure |
| `Ov013_SetBlendAlpha` | `Ov013_ScrollBackgrounds` | Writes 0x04000014 and 0x04001014, the scroll registers of BG1. The old name took them for blending | sure |
| `Ov013_SlotToCell` | `Ov013_GetPlacePicture` | Place to a number that func_ov000_021af560 keeps and overlay 0 puts into the path /BustupBG/b_bg; func_ov000_021b24d8 is the reverse table | sure |
| `Ov013_SetPage` | `Ov013_GoToPlace` | Stores the place, loads its picture; called with the choice of the menu, and on the way back from a scene | sure |
| `func_ov013_021ca70c` | `Ov013_StartPlaceScript` | Chooses SYSMSG_ACDM_SHOP_..., ACDM_REFERENCE... or SYSMSG_ACDM_NO_EVENT by the place and starts it | sure |
| `func_ov013_021ca7cc` | `Ov013_UpdateAcademy` | Step 2: the state machine, once a frame | sure |
| `Ov013_InitGraphics` | `Ov013_FreeAcademy` | Frees callback, texts and sprite lists; the last step calls it. The old name said the opposite | sure |
| `func_ov013_021cb674` | `Ov013_FinishAcademy` | Step 3: leaves the choice in data_021040ac and frees everything | sure |
| `func_ov013_021cb700` | `Ov013_RunAcademyScene` | Runs the step table; row "Academia" of the scene table | sure |
| `data_ov013_021cb9b0` | `gOv013_AcademySteps` | The four steps | sure |
| `data_ov013_021cbb1c` | `gOv013_LineBreak` | "\n", added after each choice | sure |
| `data_ov013_021cbb20` | `gOv013_PathShopTome` | SYSMSG_ACDM_SHOP_TOME | sure |
| `data_ov013_021cbb40` | `gOv013_PathShopSeiko` | SYSMSG_ACDM_SHOP_SEIKO | sure |
| `data_ov013_021cbb60` | `gOv013_PathReferenceRet` | ACDM_REFERENCE_RET | sure |
| `data_ov013_021cbb7c` | `gOv013_PathReference` | ACDM_REFERENCE | sure |
| `data_ov013_021cbb94` | `gOv013_PathReferenceNo` | ACDM_REFERENCE_NO | sure |
| `data_ov013_021cbbb0` | `gOv013_PathNoEvent` | SYSMSG_ACDM_NO_EVENT | sure |
| `data_ov013_021cbbd0` | `gOv013_PathSave` | SYSMSG_SAVE | sure |
| `data_ov013_021cbbe8` | `gOv013_PathSleep` | SYSMSG_SLEEP | sure |
| `data_ov013_021cbc00` | `gOv013_Scene` | Place for the texts (func_0202adf8), and behind it the work: the code reaches it from this address too | sure |
| `data_ov013_021cbc3c` | `gOv013_Work` | Ov013_InitAcademy clears 0x598 bytes from here; all functions use it, and func_ov000_021b256c of overlay 0 | sure |
| `data_ov013_021cbcac` | `gOv013_Allocator` | Work + 0x70; func_0207deb0 initialises an allocator | sure |
| `data_ov013_021cbdc0` | `gOv013_MenuText` | Work + 0x184; the text of the menu is built there | sure |

`Ov013_GetPageCount` stays.

## Overlay 14

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov014_021b2280` | `Ov014_InitCharaMake` | Steps 0 and 5: video memory, layers, texts, then menu and character | sure |
| `Ov014_UpdatePanes` | `Ov014_UpdateCharaMake` | Step 1: calls the update of both screens | sure |
| `func_ov014_021b2644` | `Ov014_FinishCharaMake` | Step 2: frees and saves, or prepares the keyboard | sure |
| `func_ov014_021b26ec` | `Ov014_RunCharaMakeScene` | Runs the step table; row "character creation" of the scene table | sure |
| `func_ov014_021b2744` | `Ov014_ConstructMenu` | Empty; the start-up code calls it for gOv014_Menu | sure |
| `func_ov014_021b2748` | `Ov014_DestructMenu` | Empty; registered for the same object | sure |
| `func_ov014_021b274c` | `Ov014_InitMenu` | Clears the menu and copies the saved name into it | sure |
| `func_ov014_021b280c` | `Ov014_FinishMenu` | Frees the sprites; writes looks, name, first titles, clothes and disk to the saved game | sure |
| `func_ov014_021b2908` | `Ov014_AddMenuSprites` | Adds the six buttons and the frame around the chosen one | sure |
| `func_ov014_021b2eec` | `Ov014_UpdateMenu` | Fades in, reads input, fades out | sure |
| `Ov014_HitTestPrimary` | `Ov014_IsButtonTouched` | Compares the touch point with a button and makes it the chosen one | sure |
| `Ov014_HitTestSecondary` | `Ov014_IsButtonReleased` | The same with the point where the stylus left the screen | sure |
| `func_ov014_021b3568` | `Ov014_ReadMenuInput` | Keys and touches, and the dialog | sure |
| `func_ov014_021b379c` | `Ov014_PressMenuButton` | Name: keyboard; arrows: hair or face plus or minus one, 1 to 10; OK: the dialog | sure |
| `func_ov014_021b3938` | `Ov014_DrawChoice` | Draws "Hair" or "Face" and "No.%02d" | sure |
| `func_ov014_021b3a84` | `Ov014_PulseColours` | Moves colours to white and back in 64 frames; used for the frame around the chosen button | sure |
| `func_ov014_021b3b9c` | `Ov014_SendPlayerPalettes` | The vertical blank callback: copies colours of hair and face, frees the files | sure |
| `func_ov014_021b3c18` | `Ov014_ConstructPlayer` | Empty; the start-up code calls it for gOv014_Player | sure |
| `func_ov014_021b3c1c` | `Ov014_DestructPlayer` | Empty; registered for the same object | sure |
| `func_ov014_021b3c20` | `Ov014_InitPlayer` | Sets hair, face, clothes and disk to 1 and loads their sprites | sure |
| `func_ov014_021b3fc4` | `Ov014_FreePlayerSprites` | Frees the four sprite sets and the waiting colours | sure |
| `func_ov014_021b4040` | `Ov014_AddPlayerSprites` | Adds the cells of the four sets at one position | sure |
| `func_ov014_021b41b8` | `Ov014_UpdatePlayer` | Loads what has changed, with the sprites hidden | sure |
| `func_ov014_021b4248` | `Ov014_GetLooks` | Packs hair, face, clothes and disk; the result goes into the saved looks | sure |
| `func_ov014_021b4294` | `Ov014_LoadHair` | /CharaMake/hair/hair%02d | sure |
| `func_ov014_021b43b8` | `Ov014_LoadFace` | /CharaMake/face/face%02d | sure |
| `func_ov014_021b44e0` | `Ov014_ConstructDialog` | Empty; the start-up code calls it for gOv014_Dialog | sure |
| `func_ov014_021b44e4` | `Ov014_DestructDialog` | Empty; registered for the same object | sure |
| `func_ov014_021b44e8` | `Ov014_OpenDialog` | Draws "Is this OK?", "YES", "NO" and a frame | sure |
| `func_ov014_021b4810` | `Ov014_CloseDialog` | Hides BG0 and BG1 of the sub engine | sure |
| `func_ov014_021b484c` | `Ov014_UpdateDialog` | Moves it down, waits for the answer, moves it up | sure |
| `func_ov014_021b4ac4` | `Ov014_AddDialogSprites` | Adds the pictures of the two buttons | sure |
| `data_ov014_021b4bf8` | `gOv014_NumberFormat` | "No.%02d" | sure |
| `data_ov014_021b4cc0` | `gOv014_CharaMakeSteps` | Init, update, finish, end, the keyboard of overlay 5, init | sure |
| `data_ov014_021b4cd8` | `gOv014_PathBottanNcer` | /CharaMake/bottan | sure |
| `data_ov014_021b4cf4` | `gOv014_PathBottanNclr` | /CharaMake/bottan | sure |
| `data_ov014_021b4d10` | `gOv014_PathBottanNanr` | /CharaMake/bottan | sure |
| `data_ov014_021b4d2c` | `gOv014_PathBottanNcgr` | /CharaMake/bottan | sure |
| `data_ov014_021b4d48` | `gOv014_Buttons` | Six rectangles with row and column; the drawing and the input use them | sure |
| `data_ov014_021b4d90` | `gOv014_PathBg` | /CharaMake/bg | sure |
| `data_ov014_021b4da4` | `gOv014_PathDialogBase` | /Common/dialog_base01 | sure |
| `data_ov014_021b4dc0` | `gOv014_PathDialogUnite` | /Common/dialog_unite01 | sure |
| `data_ov014_021b4de0` | `gOv014_PathCursor01` | /CharaMake/cursor_01 to 03 | sure |
| `data_ov014_021b4dfc` | `gOv014_PathCursor02` | /CharaMake/cursor_01 to 03 | sure |
| `data_ov014_021b4e18` | `gOv014_PathCursor03` | /CharaMake/cursor_01 to 03 | sure |
| `data_ov014_021b4e34` | `gOv014_PathHairNcer` | /CharaMake/hair/hair%02d | sure |
| `data_ov014_021b4e54` | `gOv014_PathHairNanr` | /CharaMake/hair/hair%02d | sure |
| `data_ov014_021b4e74` | `gOv014_PathHairNcgr` | /CharaMake/hair/hair%02d | sure |
| `data_ov014_021b4e94` | `gOv014_PathHairNclr` | /CharaMake/hair/hair%02d | sure |
| `data_ov014_021b4eb4` | `gOv014_PathFaceNcer` | /CharaMake/face/face%02d | sure |
| `data_ov014_021b4ed4` | `gOv014_PathFaceNanr` | /CharaMake/face/face%02d | sure |
| `data_ov014_021b4ef4` | `gOv014_PathFaceNcgr` | /CharaMake/face/face%02d | sure |
| `data_ov014_021b4f14` | `gOv014_PathFaceNclr` | /CharaMake/face/face%02d | sure |
| `data_ov014_021b4f34` | `gOv014_PathWearNcer` | /CharaMake/wear/wear01 | sure |
| `data_ov014_021b4f54` | `gOv014_PathWearNanr` | /CharaMake/wear/wear01 | sure |
| `data_ov014_021b4f74` | `gOv014_PathWearNcgr` | /CharaMake/wear/wear01 | sure |
| `data_ov014_021b4f94` | `gOv014_PathWearNclr` | /CharaMake/wear/wear01 | sure |
| `data_ov014_021b4fb4` | `gOv014_PathDiskNcer` | /CharaMake/disc/disk01 | sure |
| `data_ov014_021b4fd4` | `gOv014_PathDiskNanr` | /CharaMake/disc/disk01 | sure |
| `data_ov014_021b4ff4` | `gOv014_PathDiskNcgr` | /CharaMake/disc/disk01 | sure |
| `data_ov014_021b5014` | `gOv014_PathDiskNclr` | /CharaMake/disc/disk01 | sure |
| `data_ov014_021b5040` | `gOv014_Scene` | The step at +0; +0x44 is 1 only at the start and leads to the keyboard | sure |
| `data_ov014_021b5048` | `gOv014_GameText` | +8 of the same object, given to func_0202adf8 | sure |
| `data_ov014_021b5088` | `gOv014_FontMemory` | 0x80000 bytes, given to func_0200197c, which loads fonts to a given place | sure |
| `data_ov014_02235088` | `gOv014_MenuDestructor` | Registered by the start-up code for gOv014_Menu | sure |
| `data_ov014_02235094` | `gOv014_Menu` | The object of the menu functions, 0x4c bytes | sure |
| `data_ov014_022350e0` | `gOv014_PlayerPalettes` | Two nclr files that wait for the vertical blank | sure |
| `data_ov014_022350e8` | `gOv014_PlayerDestructor` | Registered by the start-up code for gOv014_Player | sure |
| `data_ov014_022350f4` | `gOv014_Player` | The object of the character functions, 0x5c bytes | sure |
| `data_ov014_02235150` | `gOv014_DialogDestructor` | Registered by the start-up code for gOv014_Dialog | sure |
| `data_ov014_0223515c` | `gOv014_Dialog` | The object of the dialog functions | sure |
| `data_ov014_021b4d54` | `gOv014_HairBackButton` | Entry 1: row 1, column 0 takes the hair before | sure |
| `data_ov014_021b4d60` | `gOv014_HairOnButton` | Entry 2 | sure |
| `data_ov014_021b4d6c` | `gOv014_FaceBackButton` | Entry 3 | sure |
| `data_ov014_021b4d78` | `gOv014_FaceOnButton` | Entry 4 | sure |
| `data_ov014_021b4d84` | `gOv014_OkButton` | Entry 5; opens the dialog | sure |

## Left alone, and why

- In `tools/reference_baseline.txt`, so not renamed: `func_ov014_021b2fb8` (it draws the menu and
  loads its sprites; `Ov014_LoadMenu` would fit) and 24 data symbols of overlay 13,
  `data_ov013_021cb750`, `021cb7b4`, `021cb920` to `021cb99c` and `021cb9c4` to `021cbb00`: the list
  of files, the menus of the room and the paths. The headers say what the first two are.
- `func_ov013_021c9ff8` frees a file that nothing in this overlay loads; what it was is not known.
- `data_ov014_021b4c08` has no name in the source: it is the start value of a local variable.
- Labels marked "ambiguous": `data_ov013_021cc01c`, two in the paths of overlay 14, and 30 inside
  the font memory of overlay 14.
- `__sinit_ov014_...`: compiler names.

## Notes

- `Ov014_InitPlayer.c` had the ending `.legacy_sp3.c` and was compiled with an older compiler. With
  the type of the character written out it matches with the normal one.
- In the script paths "PRE" is a present, "CL_TT" a finished tutorial and "CL_TU" a finished duel
  puzzle: the texts of these scripts say so ("Take my present", "You've read all the tutorials").
- `Ov013_LoadNewBackground` is right about the code, but never used here.
- `Ov014_PressMenuButton` gives overlay 5 the number 0 for the name and `Ov014_InitMenu` 3; what the
  keyboard does differently is not known.
- USA and JPN are unchanged.
