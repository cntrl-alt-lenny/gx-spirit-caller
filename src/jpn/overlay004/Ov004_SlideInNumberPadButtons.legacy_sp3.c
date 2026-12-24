#include "ov004_wifi.h"

extern const UiPoint gOv004_NumberPadButtonCorners[];

void Ov004_SlideInNumberPadButtons(UiTask *task, void *arg) {
    int x;
    int y;

    Ov004_GetSpritePosition(gOv004_NumberPad->wideKeys[0], 0, &x, &y);
    y -= 0xc;
    if (y > gOv004_NumberPadButtonCorners[0].y) {
        Ov004_PlaceNumberPadRow(4, y);
        return;
    }
    Ov004_PlaceNumberPadRow(4, gOv004_NumberPadButtonCorners[0].y);
    Ov004_ShowNumberPadCursor();
    Ov004_SetTaskFunc(task, Ov004_UpdateNumberPad);
}
