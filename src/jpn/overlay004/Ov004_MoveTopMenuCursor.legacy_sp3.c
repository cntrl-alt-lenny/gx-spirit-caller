#include "ov004_wifi.h"

/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiRectColumn gOv004_TopMenuCursorLeft[];
extern const UiRectColumn gOv004_TopMenuCursorTop[];
extern const UiRectColumn gOv004_TopMenuCursorRight[];
extern const UiRectColumn gOv004_TopMenuCursorBottom[];
extern u8 gOv004_TopMenuChoice;

void Ov004_MoveTopMenuCursor(int mode) {
    if (mode == 1) {
        return;
    }
    if (mode == 3) {
        return;
    }
    gOv004_TopMenuChoice ^= 1;
    Ov004_PlaySound(UI_SOUND_CURSOR);
    Ov004_ShowCursor(gOv004_TopMenuCursorLeft[gOv004_TopMenuChoice][0],
                     gOv004_TopMenuCursorRight[gOv004_TopMenuChoice][0],
                     gOv004_TopMenuCursorTop[gOv004_TopMenuChoice][0],
                     gOv004_TopMenuCursorBottom[gOv004_TopMenuChoice][0]);
}
