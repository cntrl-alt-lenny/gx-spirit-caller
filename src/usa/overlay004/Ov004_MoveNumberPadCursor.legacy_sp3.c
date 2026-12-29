#include "../game/ov004_cursor_moves.h"
#include "ov004_wifi.h"

void Ov004_MoveNumberPadCursor(int direction) {
    int old = gOv004_NumberPad->cursor;

    gOv004_NumberPad->cursor = gOv004_NumberPadCursorMoves[old][direction];
    if (gOv004_NumberPad->cursor == 0xd && (direction == UI_MOVE_UP || direction == UI_MOVE_DOWN)) {
        gOv004_NumberPad->previous = old;
    } else if (gOv004_NumberPad->cursor == PAD_ABOVE) {
        if (gOv004_NumberPad->previous == 1 || gOv004_NumberPad->previous == 0xa) {
            gOv004_NumberPad->cursor = 0xa;
        } else {
            gOv004_NumberPad->cursor = 0xb;
        }
    } else if (gOv004_NumberPad->cursor == PAD_BELOW) {
        if (gOv004_NumberPad->previous == 1 || gOv004_NumberPad->previous == 0xa) {
            gOv004_NumberPad->cursor = 1;
        } else {
            gOv004_NumberPad->cursor = 2;
        }
    }
    Ov004_ShowNumberPadCursor();
    Ov004_PlaySound(UI_SOUND_CURSOR);
}
