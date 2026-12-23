# Readability: overlays 9 and 23 (EUR)

The same work as in [`readability-ov018-021-022.md`](readability-ov018-021-022.md), on two more
overlays. Names, types, constants, comments and layout only: every object has the same bytes and
relocations as before.

## What they are

| Overlay | Row of the scene table (`data_020c4204`) | So |
|---|---|---|
| 9 | 23: 0x021ad7d4, パスワード (password); opens `/Password/...` | card passwords: a keypad on the touch screen, the digits or the card above, and a dialog |
| 23 | none; `func_ov004_021d6b88` starts it together with overlay 5 | asks for the player's name with the keyboard of overlay 5, then returns to row 34, Wi-Fi接続 (Wi-Fi connection) |

## Count

| | functions | data | left because of the baseline |
|---|---:|---:|---:|
| overlay 9 | 34 of 35 | 39 of 98 | 1 |
| overlay 23 | 3 of 3 | 3 of 3 | 0 |

New: `include/game/script_player.h`, the script player of main, which overlays 9 and 21 share; it was
part of `ov021_core.h`. `ov009_core.h` and `ov023_core.h` replace the old notes.

## Overlay 9

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov009_021aa4a0`, `021aa4a4` | `Ov009_ConstructDialog`, `Ov009_DestroyDialog` | Empty; given to `__register_global_object` with the object | sure |
| `func_ov009_021aa4a8` | `Ov009_OpenDialog` | Picks one of four messages and starts to slide in | sure |
| `func_ov009_021aa59c` | `Ov009_CloseDialog` | Turns the two layers of the dialog off and puts them back in place | sure |
| `func_ov009_021aa5d8` | `Ov009_UpdateDialog` | Slides in, waits for a button, pays, slides out | sure |
| `func_ov009_021aaaec` | `Ov009_DrawDialogCursor` | Sprites of /Common/dialog_unite01 around the buttons | sure |
| `func_ov009_021aacc4` | `Ov009_LayOutDialog` | Writes texts 442 to 452 and YES, NO, OK; puts a border around them | sure |
| `func_ov009_021ab1b4`, `021ab1b8` | `Ov009_ConstructDisplay`, `Ov009_DestroyDisplay` | As above | sure |
| `func_ov009_021ab1bc` | `Ov009_InitDisplay` | Clears the object, loads bg_ue, cursor_ue, pw_ue ("ue": upper) | sure |
| `func_ov009_021ab324` | `Ov009_EndDisplay` | Only returns 1. Called with the display right after `Ov009_EndKeypad` | likely |
| `func_ov009_021ab32c` | `Ov009_UpdateDisplay` | Called each frame before the drawing; the Y button turns the page | sure |
| `func_ov009_021ab374` | `Ov009_DrawDisplay` | Draws the digits, the cursor, L and R, or the card | sure |
| `func_ov009_021ab74c` | `Ov009_SetDisplayCard` | Keeps the card number, writes the path of its picture | sure |
| `func_ov009_021ab838` | `Ov009_GetDisplayCard` | Returns it | sure |
| `func_ov009_021ab840`, `021ab844` | `Ov009_ConstructKeypad`, `Ov009_DestroyKeypad` | As above | sure |
| `func_ov009_021ab848` | `Ov009_InitKeypad` | Clears the object, opens the script | sure |
| `func_ov009_021ab8c8` | `Ov009_EndKeypad` | Frees the sprites, closes the script | sure |
| `func_ov009_021ab910` | `Ov009_UpdateKeypad` | Three states: wait, run, leave | sure |
| `func_ov009_021ab9f8` | `Ov009_DrawKeypad` | Draws the cells of pw_sita at the places of the buttons, and the player's DP | sure |
| `func_ov009_021ac214` | `Ov009_LoadKeypadGraphics` | Loads bg_background, pw_sita ("sita": lower) and others | sure |
| `func_ov009_021ac458` | `Ov009_IsButtonTouched` | Compares the pen with a rectangle | sure |
| `func_ov009_021ac4d0` | `Ov009_RunKeypad` | Keys and pen, then the check and its result | sure |
| `func_ov009_021ace60` | `Ov009_FindTouchedKey` | Column and row under the pen | sure |
| `func_ov009_021acf1c` | `Ov009_GetKeyCode` | From column and row to the digit or a code | sure |
| `func_ov009_021acff8` | `Ov009_CheckPassword` | Eight digits to a number, looked up in /bin/CARD_Pass.bin | sure |
| `func_ov009_021ad1bc` | `Ov009_IsCardAvailable` | If it returns 0 the message is "The card is either not in the card list or is not available." | sure |
| `func_ov009_021ad204` | `Ov009_GetCardPrice` | Reads /bin/CARD_PwCost.bin | sure |
| `func_ov009_021ad214` | `Ov009_PulseColours` | Colours to white and back in 64 frames | sure |
| `func_ov009_021ad32c` | `Ov009_InitPassword` | First step | sure |
| `func_ov009_021ad6bc` | `Ov009_RunPassword` | Second step: updates and draws both parts | sure |
| `func_ov009_021ad73c` | `Ov009_FinishPassword` | Third step: frees everything, goes to the next scene | sure |
| `func_ov009_021ad7d4` | `Ov009_RunPasswordScene` | Row 23 of the scene table; walks through the steps | sure |
| `data_ov009_021ad82c` | `gOv009_CursorTiles` | Tile of the upper cursor by frame | sure |
| `data_ov009_021ad83c`, `021ad858` | `gOv009_DisplayFiles`, `gOv009_KeypadFiles` | The four paths of pw_ue and of pw_sita | sure |
| `data_ov009_021ad84c` | `gOv009_CursorColours` | Given to `Ov009_PulseColours` while the lower cursor is drawn | sure |
| 15 strings from `021ad900` to `021adb7c` | `gOv009_Path...` | Named after the file | sure |
| `data_ov009_021ad994` | `gOv009_CardPathFormat` | "/card128/%04d.5bg" | sure |
| `data_ov009_021ada18` | `gOv009_Buttons` | Records of x, y, width, height; they fit the drawn cells | sure |
| `data_ov009_021ada90`, `021ada9c` | `gOv009_LeftButton`, `gOv009_RightButton` | Records 10, 11: the arrows; they move the cursor | sure |
| `data_ov009_021adaa8`, `021adab4` | `gOv009_OkButton`, `gOv009_EraseAllButton` | Records 12, 13: the words on their cells | sure |
| `data_ov009_021adac0`, `021adacc` | `gOv009_BackButton`, `gOv009_PageButton` | Leaves the scene; turns the page of the card's text | sure |
| `data_ov009_021adad8`, `021adae4` | `gOv009_MoneyIcon`, `gOv009_MoneyBox` | Drawn next to and behind the number of DP | sure |
| `data_ov009_021adb9c` | `gOv009_PasswordSteps` | The step functions, 0 at the end | sure |
| `data_ov009_021adbcc`, `021adc00`, `021adc54` | `gOv009_Dialog`, `gOv009_Display`, `gOv009_Keypad` | The three objects | sure |
| `data_ov009_021adbc0`, `021adbf4`, `021adc48` | `gOv009_DialogDestructor`, `gOv009_DisplayDestructor`, `gOv009_KeypadDestructor` | Third argument of `__register_global_object` | sure |
| `data_ov009_021adc94` | `gOv009_Password` | The number of the step | sure |
| `data_ov009_021adc9c` | `gOv009_GameText` | Given to `func_0202adf8` | sure |
| `data_ov009_021adcd8` | `gOv009_FontBuffer` | Given to the font loader with the size 0x90000 | sure |

Left:

- `func_ov009_021ab7b4` shows the card on the upper screen or goes back to the digits. The comment of
  `src/main/data/data_020f8a40.c` mentions it, and that file has lines in
  `tools/reference_baseline.txt`.
- `data_ov009_021ada1c` and `data_ov009_021ada6c` are places inside `gOv009_Buttons`. The other 57
  labels are places inside the font buffer.

## Overlay 23

| Old | New | Evidence | How sure |
|---|---|---|---|
| `func_ov023_021b2280` | `Ov023_StartNameEntry` | Loads the texts, clears the player's name and gives it to the keyboard | sure |
| `func_ov023_021b22e4` | `Ov023_FinishNameEntry` | Frees the texts, goes to the Wi-Fi connection | sure |
| `func_ov023_021b2314` | `Ov023_RunNameEntryScene` | Walks through the steps; started by overlay 4 | sure |
| `data_ov023_021b2380` | `gOv023_NameEntrySteps` | Start, `func_ov005_021acfb0`, finish, 0 | sure |
| `data_ov023_021b23a0` | `gOv023_NameEntry` | The number of the step | sure |
| `data_ov023_021b23a8` | `gOv023_GameText` | Given to `func_0202adf8` | sure |

## Notes

- The password 44323104 starts the credits, if the member at 0x928 of the saved game is 45 or more.
  They come back here afterwards. That is the flag at 0x24 of `data_021040ac`.
- `Ov009_FinishPassword` passes 0x021aa4a0 on with the number 21, the pair of row 25 of the scene
  table: `Ov021_RunCreditsScene`. `relocs.txt` took the address for overlay 9. A commit of its own
  corrects that.
- Not known: when the price is lower by 4, 9 or 15 per cent (bits 20 to 24 of the word at 0xa64 of
  the saved game are 13), and what the number is that `Ov009_IsCardAvailable` compares.
- `Ov009_DrawKeypad` reads the two places of the money as numbers, not as `Button`, and
  `Ov009_UpdateDialog` counts with a macro: the compiler orders the code differently otherwise.
- USA and JPN are unchanged.
