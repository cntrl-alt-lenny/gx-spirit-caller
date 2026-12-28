#include "ov004_wifi.h"

extern const signed char gOv004_NumberPadCursorMoves[][4];

void Ov004_MoveNumberPadCursor(int key) {
    int old = gOv004_NumberPad->cursor;

    gOv004_NumberPad->cursor = gOv004_NumberPadCursorMoves[old][key];
    if (gOv004_NumberPad->cursor == 0xd && (key == 1 || key == 3)) {
        gOv004_NumberPad->previous = old;
    } else if (gOv004_NumberPad->cursor == -1) {
        if (gOv004_NumberPad->previous == 1 || gOv004_NumberPad->previous == 0xa) {
            gOv004_NumberPad->cursor = 0xa;
        } else {
            gOv004_NumberPad->cursor = 0xb;
        }
    } else if (gOv004_NumberPad->cursor == -2) {
        if (gOv004_NumberPad->previous == 1 || gOv004_NumberPad->previous == 0xa) {
            gOv004_NumberPad->cursor = 1;
        } else {
            gOv004_NumberPad->cursor = 2;
        }
    }
    Ov004_ShowNumberPadCursor();
    Ov004_PlaySound(UI_SOUND_CURSOR);
}
