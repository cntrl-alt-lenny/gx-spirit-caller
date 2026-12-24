# Readability: overlay 5 (EUR)

Names, types, constants, comments and layout, after [`docs/source-style.md`](../source-style.md) and
[`readability-ov015-016.md`](readability-ov015-016.md). Every changed object was compiled before and
after and compared: bytes and relocations by address are the same.

Overlay 5 is no scene but three parts that other screens use. The scene table names it as the second
overlay of mail, of the friend menu and of others.

| Part | Users |
|---|---|
| a scroll bar | overlays 6, 10, 15, 16, 17, 19, and the keyboard here |
| a tree of items, and a list that shows it | overlays 10 and 15 (mail) |
| a keyboard for names, with a dialog | overlays 6, 14, 23 |

| | functions | data |
|---|---:|---:|
| named here | 82 | 95 |
| had a name | 3 | 1 |
| left | 5 (`__sinit_...`) | 3 |

## Functions

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov005_021aa4a0` to `021aa4ac` | `Ov005_ConstructScrollBarBase`, `Ov005_ConstructScrollBar`, `Ov005_DestructScrollBar`, `Ov005_DestructScrollBarBase` | Empty; `__sinit_ov005_021b16e4` uses the two in the middle, overlays 10 and 15 call the others for bars of their own | sure |
| `021aaf00`, `021ab3e0`, `021ad058`, `021b0b28` and the one after each | `Ov005_Construct...`, `Ov005_Destruct...` for `Tree`, `TreeList`, `Keyboard`, `Dialog` | Empty; the static initialisers give them to `__register_global_object` with the object | sure |
| `021aaf08`, `021aaf40` | `Ov005_ClearTree`, `Ov005_FreeTree` | Zeros; frees the file and the states | sure |
| `021aaf6c`, `021aafac`, `021ab00c` | `Ov005_LoadTree`, `Ov005_SetTreeFile`, `Ov005_MakeFlatTree` | A path; the pointers into a file with the tag "ITTM"; makes such a file with one level | sure |
| `021ab0fc`, `021ab108`, `021ab260` | `Ov005_GetTreeItemCount`, `Ov005_CountShownItems`, `Ov005_GetChildCount` | Count of the header; walk over shown and open items; member `children` | sure |
| `021ab274`, `021ab2e0`, `021ab318` | `Ov005_GetFirstChild`, `Ov005_GetNextChild`, `Ov005_GetItemParent` | Follow `parent` and `next` | sure |
| `021ab32c`, `021ab354`, `021ab384` | `Ov005_SetItemState`, `Ov005_ClearItemState`, `Ov005_GetItemState` | Bits in `states` | sure |
| `021ab3a0`, `021ab3b4`, `021ab3c8` | `Ov005_GetItemValue`, `Ov005_GetItemGroup`, `Ov005_SetItemValue` | Overlay 15 keeps the message and its group there; in overlay 10 the group is a puzzle or a difficulty, or in the tutorial two numbers: a text above and a card below | likely |
| `021ab3e8`, `021ab6ac`, `021abbfc` | `Ov005_InitTreeList`, `Ov005_ReadTreeRows`, `Ov005_FreeTreeList` | Allocate, fill through the callback, free | sure |
| `021ab858`, `021abb00` | `Ov005_UpdateTreeList`, `Ov005_SendTreeListScroll` | Scroll, touch, sprites; writes one of four scroll registers | sure |
| `021abc68`, `021abc74` | `Ov005_SetTreeListPosition`, `Ov005_GetTreeListPosition` | Members `x` and `y` | sure |
| `021abc88`, `021abcc4`, `021abdb8`, `021abe04` | `Ov005_ClearTreeListPage`, `Ov005_ClearLines`, `Ov005_ClearLinesWrapped`, `Ov005_ForgetDrawnRows` | Clear tiles, over the end of the picture too; set `drawnY` to -1 | sure |
| `021abe5c`, `021ac91c` | `Ov005_DrawTreeList`, `Ov005_WriteTreeListMap` | Texts into tiles; numbers into the map | sure |
| `021ac984`, `021ac9c8`, `021ac9d0`, `021ac9dc` | `Ov005_GetVisibleRowCount`, `Ov005_GetRowHeight`, `Ov005_GetItemInRow`, `Ov005_FindItemRow` | Results as used by overlay 15 | sure |
| `021aca30`, `021aca64` | `Ov005_ScrollTreeListUp`, `Ov005_ScrollTreeListDown` | Start a move of one row | sure |
| `021acacc`, `021acad4`, `021acadc` | `Ov005_SetTouchCallback`, `Ov005_SetScrollCallback`, `Ov005_SetTreeListIcons` | Set the members that `Ov005_UpdateTreeList` reads | sure |
| `021acb50`, `021acf34`, `021acf78`, `021acfb0` | `Ov005_InitKeyboard`, `Ov005_UpdateKeyboard`, `Ov005_FinishKeyboard`, `Ov005_RunKeyboardScene` | The three steps in a table, and the function that walks through it | sure |
| `021ad018`, `021ad030`, `021ad048` | `Ov005_SetKeyboardText`, `Ov005_SetKeyboardFontMemory`, `Ov005_IsTextEntered` | The text to change; memory for `func_0200197c`; the result of the last step | sure |
| `021ad060`, `021ad20c`, `021ad284` | `Ov005_OpenKeyboard`, `Ov005_CloseKeyboard`, `Ov005_RunKeyboard` | Copies the text in and out; fades | sure |
| `021ad35c`, `021adf3c`, `021ae5a4` | `Ov005_AddKeyboardSprites`, `Ov005_LoadKeyboardGraphics`, `Ov005_ReadKeyboardInput` | Sprites; files of /Name; keys and touch | sure |
| `021aee84`, `021aeefc` | `Ov005_IsTouchInRect`, `Ov005_IsReleaseInRect` | As in overlay 16 | sure |
| `021aef74`, `021af090`, `021af2dc`, `021af704` | `Ov005_DrawKeyboardText`, `Ov005_EraseLetter`, `Ov005_TrimText`, `Ov005_GetWidthBefore` | What they do with `text` and `widths` | sure |
| `021af750`, `021af874`, `021af8ec`, `021afac8` | `Ov005_MakeKanjiPage`, `Ov005_GetPageLetters`, `Ov005_DrawKeys`, `Ov005_SetUpKeyScrollBar` | Shift-JIS ranges for a kana; the letters of a page, drawn as sprites | sure |
| `021afba0` | `Ov005_IsTextAllowed` | Searches /Bin/BW_Text and BW_Indx; text 0xfa "That name cannot be used in this game." | sure |
| `021b018c`, `021b0658` | `Ov005_PressButton`, `Ov005_PressKey` | Left, right, delete, OK; a letter | sure |
| `021b0a10` | `Ov005_PulseColours` | The same as `Ov016_PulseColours` | sure |
| `021b0b30`, `021b1000`, `021b103c`, `021b1388` | `Ov005_OpenDialog`, `Ov005_CloseDialog`, `Ov005_UpdateDialog`, `Ov005_AddDialogSprites` | The same dialog as in overlays 14 and 16; only overlay 5 calls this one | sure |

## Data

| Old | New | Evidence | How sure |
|---|---|---|---|
| `data_ov005_021b1568` | `gOv005_KeyboardColours` | Given to `Ov005_PulseColours`; the area of a key follows | sure |
| `021b157c`, `021b19f4` to `021b1a30` | `gOv005_ButtonFiles`, `gOv005_PathBottan...` | Four paths, spelt as in the game | sure |
| `021b158c`, `021b1a44`, `021b1aa8`, `021b1ab2` | `gOv005_KeyScrollBarAreas`, `gOv005_KeyboardButtons`, `gOv005_KanjiPageEdge`, `gOv005_KanjiPageBack` | Places, and the cells drawn there | sure |
| `021b15b4`, `021b1618`, `021b1abc` | `gOv005_KanjiRanges`, `gOv005_JapaneseLetters`, `gOv005_KanaOfKeys` | Shift-JIS, decoded | sure |
| 46 strings from `021b17fc` to `021b19e4`, `021b17f8` | `gOv005_Kana...`, `gOv005_KanaNone` | Named after the first letter; empty | sure |
| `021b17e0`, `021b17e4`, `021b1be0`, `021b1c8c` to `021b1c9c` | `gOv005_JapaneseEllipsis`, `gOv005_Ellipsis`, `gOv005_TextBack`, `gOv005_LetterSpace`, `...Dollar`, `...At`, `...Zero`, `...Z` | Their text | sure |
| 14 strings from `021b1b84` to `021b1cdc` | `gOv005_Path...` | Named after the file | sure |
| `021b1cf0`, `021b1d10` | `gOv005_DialogBaseFormat`, `gOv005_DialogUniteFormat` | Paths with a number | sure |
| `021b17e8`, `021b1e4c` | `gOv005_KeyboardSteps`, `gOv005_KeyboardState` | The steps and their number | sure |
| `021b1db4`, `021b1ddc`, `021b1e6c`, `021b224c` | `gOv005_Tree`, `gOv005_TreeList`, `gOv005_Keyboard`, `gOv005_Dialog` | The objects | sure |
| `021b1d40`, `021b1da8`, `021b1dd0`, `021b1e60`, `021b2240` | `gOv005_...Destructor` | Third argument of `__register_global_object` | sure |

Left: `data_ov005_021b1a76`, a place inside `gOv005_KeyboardButtons`, and `021b1888` and `021b1917`,
which are inside or behind kana strings and which nothing certainly uses.

## Headers

- `ov005_core.h`: no member has a new meaning. New types for the rows, their areas, the icons and
  the cursor of the tree (these were `void *`), and all functions that other overlays call.
- `ov005_local.h` is new, for overlay 5 only.
- `scene2d.h`: `TextState.unk24` also has the bit fields `marginRight` and `marginBottom`. The
  offsets are the same.
- `ov014_core.h` includes `ov005_core.h` instead of its own copy of the keyboard's functions.

## Notes

- Guesses: `value` and `group` of an item come from the use in overlay 15; overlay 10 uses
  the group in other ways, see the table. `gOv005_KeyboardColours` may have been two objects.
- `Ov005_AddDialogSprites` compares the touched x with the top edge of the OK button, not with the
  left one. The original does so too.
- Seven objects have another alignment and the same bytes: `gOv005_TreeList` 4 instead of 1, five
  letters and `gOv005_JapaneseEllipsis` 1 instead of 4. The addresses are the same.
