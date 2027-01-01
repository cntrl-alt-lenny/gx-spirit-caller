#include "game/ov004_cursor_moves.h"
#include "ov004_wifi.h"

/* Moves the cursor to the key next to it, UI_MOVE_...: 0 left, 1 up, 2 right, 3 down. The two wide
 * buttons span several columns, so the table has KEY_ABOVE_... and KEY_BELOW_... there, and
 * previousKey, the key that the cursor came from, gives the column. Keys 0 to 11 are the first row;
 * KEY_SPACE and 0x24 to 0x2e are the last one. */
void Ov004_MoveKeyboardCursor(int direction) {
    s8 last = gOv004_Keyboard->selectedKey;

    gOv004_Keyboard->selectedKey = gOv004_KeyboardCursorMoves[last][direction];
    if (gOv004_Keyboard->selectedKey == 0x2e && direction == UI_MOVE_DOWN) {
        gOv004_Keyboard->previousKey = last;
    } else if (gOv004_Keyboard->selectedKey == KEY_BUTTONS &&
               (direction == UI_MOVE_UP || direction == UI_MOVE_DOWN)) {
        gOv004_Keyboard->previousKey = last;
    } else if (gOv004_Keyboard->selectedKey == KEY_BUTTONS + 1 &&
               (direction == UI_MOVE_UP || direction == UI_MOVE_DOWN)) {
        if (last != 0x2e) {
            gOv004_Keyboard->previousKey = last;
        }
    } else if (gOv004_Keyboard->selectedKey == KEY_ABOVE_LAST) {
        if (gOv004_Keyboard->previousKey == 0x23 || gOv004_Keyboard->previousKey == KEY_DELETE) {
            gOv004_Keyboard->selectedKey = 0x23;
        } else {
            gOv004_Keyboard->selectedKey = 0x22;
        }
    } else if (gOv004_Keyboard->selectedKey == KEY_ABOVE_FIRST_BUTTON) {
        switch (gOv004_Keyboard->previousKey) {
        case 0:
        case KEY_SPACE:
            gOv004_Keyboard->selectedKey = KEY_SPACE;
            break;
        case 1:
        case 0x24:
            gOv004_Keyboard->selectedKey = 0x24;
            break;
        case 3:
        case 0x26:
            gOv004_Keyboard->selectedKey = 0x26;
            break;
        case 4:
        case 0x27:
            gOv004_Keyboard->selectedKey = 0x27;
            break;
        case 5:
        case 0x28:
            gOv004_Keyboard->selectedKey = 0x28;
            break;
        default:
            gOv004_Keyboard->selectedKey = 0x25;
            break;
        }
    } else if (gOv004_Keyboard->selectedKey == KEY_ABOVE_SECOND_BUTTON) {
        switch (gOv004_Keyboard->previousKey) {
        case 6:
        case 0x29:
            gOv004_Keyboard->selectedKey = 0x29;
            break;
        case 7:
        case 0x2a:
            gOv004_Keyboard->selectedKey = 0x2a;
            break;
        case 9:
        case 0x2c:
            gOv004_Keyboard->selectedKey = 0x2c;
            break;
        case 10:
        case 0x2d:
            gOv004_Keyboard->selectedKey = 0x2d;
            break;
        case 11:
        case 0x22:
        case 0x23:
        case KEY_DELETE:
            gOv004_Keyboard->selectedKey = 0x2e;
            break;
        default:
            gOv004_Keyboard->selectedKey = 0x2b;
            break;
        }
    } else if (gOv004_Keyboard->selectedKey == KEY_BELOW_FIRST_BUTTON) {
        switch (gOv004_Keyboard->previousKey) {
        case 0:
        case KEY_SPACE:
            gOv004_Keyboard->selectedKey = 0;
            break;
        case 1:
        case 0x24:
            gOv004_Keyboard->selectedKey = 1;
            break;
        case 3:
        case 0x26:
            gOv004_Keyboard->selectedKey = 3;
            break;
        case 4:
        case 0x27:
            gOv004_Keyboard->selectedKey = 4;
            break;
        case 5:
        case 0x28:
            gOv004_Keyboard->selectedKey = 5;
            break;
        default:
            gOv004_Keyboard->selectedKey = 2;
            break;
        }
    } else if (gOv004_Keyboard->selectedKey == KEY_BELOW_SECOND_BUTTON) {
        switch (gOv004_Keyboard->previousKey) {
        case 6:
        case 0x29:
            gOv004_Keyboard->selectedKey = 6;
            break;
        case 7:
        case 0x2a:
            gOv004_Keyboard->selectedKey = 7;
            break;
        case 9:
        case 0x2c:
            gOv004_Keyboard->selectedKey = 9;
            break;
        case 10:
        case 0x2d:
            gOv004_Keyboard->selectedKey = 10;
            break;
        case 11:
        case 0x22:
            gOv004_Keyboard->selectedKey = 11;
            break;
        case 0x23:
        case KEY_DELETE:
            gOv004_Keyboard->selectedKey = KEY_DELETE;
            break;
        default:
            gOv004_Keyboard->selectedKey = 8;
            break;
        }
    }
    Ov004_ShowKeyboardCursor();
    Ov004_PlaySound(UI_SOUND_CURSOR);
}
