#include "game/ov004_cursor_moves.h"
#include "ov004_wifi.h"

/* Moves the cursor of the menu of connections; `direction` is a UI_MOVE_ value. */
void Ov004_MoveConnectionMenuCursor(int direction) {
    BOOL moved = TRUE;
    u8 column;
    int below;

    switch (gOv004_ConnectionMenuItem) {
    case 0:
        gOv004_ConnectionMenu->column = 0;
        if (direction == UI_MOVE_LEFT) {
            gOv004_ConnectionMenuItem = 2;
        } else if (direction == UI_MOVE_RIGHT) {
            gOv004_ConnectionMenuItem = 1;
        } else if (direction == UI_MOVE_UP) {
            gOv004_ConnectionMenuItem = SLOT_CURSOR_BOTTOM;
        } else {
            gOv004_ConnectionMenuItem = SLOT_CURSOR_ERASE;
        }
        break;
    case 1:
        gOv004_ConnectionMenu->column = 1;
        if (direction == UI_MOVE_LEFT) {
            gOv004_ConnectionMenuItem = 0;
        } else if (direction == UI_MOVE_RIGHT) {
            gOv004_ConnectionMenuItem = 2;
        } else if (direction == UI_MOVE_UP) {
            gOv004_ConnectionMenuItem = SLOT_CURSOR_BOTTOM;
        } else {
            gOv004_ConnectionMenuItem = SLOT_CURSOR_ERASE + 1;
        }
        break;
    case 2:
        gOv004_ConnectionMenu->column = 2;
        if (direction == UI_MOVE_LEFT) {
            gOv004_ConnectionMenuItem = 1;
        } else if (direction == UI_MOVE_RIGHT) {
            gOv004_ConnectionMenuItem = 0;
        } else if (direction == UI_MOVE_UP) {
            gOv004_ConnectionMenuItem = SLOT_CURSOR_BOTTOM;
        } else {
            gOv004_ConnectionMenuItem = SLOT_CURSOR_ERASE + 2;
        }
        break;
    case SLOT_CURSOR_BOTTOM:
        column = gOv004_ConnectionMenu->column;
        below = column + SLOT_CURSOR_ERASE;
        if (direction == UI_MOVE_UP) {
            gOv004_ConnectionMenuItem = below;
        } else if (direction == UI_MOVE_DOWN) {
            gOv004_ConnectionMenuItem = column;
        } else {
            moved = FALSE;
        }
        break;
    case SLOT_CURSOR_ERASE:
        gOv004_ConnectionMenu->column = 0;
        if (direction == UI_MOVE_LEFT) {
            gOv004_ConnectionMenuItem = SLOT_CURSOR_ERASE + 2;
        } else if (direction == UI_MOVE_RIGHT) {
            gOv004_ConnectionMenuItem = SLOT_CURSOR_ERASE + 1;
        } else if (direction == UI_MOVE_UP) {
            gOv004_ConnectionMenuItem = 0;
        } else {
            gOv004_ConnectionMenuItem = SLOT_CURSOR_BOTTOM;
        }
        break;
    case SLOT_CURSOR_ERASE + 1:
        gOv004_ConnectionMenu->column = 1;
        if (direction == UI_MOVE_LEFT) {
            gOv004_ConnectionMenuItem = SLOT_CURSOR_ERASE;
        } else if (direction == UI_MOVE_RIGHT) {
            gOv004_ConnectionMenuItem = SLOT_CURSOR_ERASE + 2;
        } else if (direction == UI_MOVE_UP) {
            gOv004_ConnectionMenuItem = 1;
        } else {
            gOv004_ConnectionMenuItem = SLOT_CURSOR_BOTTOM;
        }
        break;
    case SLOT_CURSOR_ERASE + 2:
        gOv004_ConnectionMenu->column = 2;
        if (direction == UI_MOVE_LEFT) {
            gOv004_ConnectionMenuItem = SLOT_CURSOR_ERASE + 1;
        } else if (direction == UI_MOVE_RIGHT) {
            gOv004_ConnectionMenuItem = SLOT_CURSOR_ERASE;
        } else if (direction == UI_MOVE_UP) {
            gOv004_ConnectionMenuItem = 2;
        } else {
            gOv004_ConnectionMenuItem = SLOT_CURSOR_BOTTOM;
        }
        break;
    }
    if (moved) {
        Ov004_PlaySound(UI_SOUND_CURSOR);
        Ov004_ShowConnectionMenuCursor();
    }
}
