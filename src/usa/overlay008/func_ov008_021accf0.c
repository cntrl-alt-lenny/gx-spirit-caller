#include "../game/ov008_core.h"

/* Puts the cursor on the pack that is touched, or on the last one to the right of all. */
void Ov008_ChooseTouchedColumn(int x) {
    int columns = gOv008_Shop.packCount;
    int half;
    int old;
    int i;
    int packX;

    if ((u32)columns > COLUMNS) {
        columns = COLUMNS;
    }
    half = 240 / (columns * 2);
    old = gOv008_PackList.column;
    packX = half;
    for (i = 0; i < columns; i++) {
        if (x < packX + 24) {
            break;
        }
        packX += half * 2;
    }
    if (i == columns) {
        gOv008_PackList.column = columns - 1;
    } else {
        gOv008_PackList.column = i;
    }
    if (old != gOv008_PackList.column) {
        PLAY_SOUND(SOUND_CURSOR);
    }
}
