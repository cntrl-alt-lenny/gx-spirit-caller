#include "ov004_wifi.h"

void Ov004_SlideSetupDialogOut(UiTask *task, void *arg) {
    int x;
    int y;

    Ov004_GetSpritePosition(gOv004_SetupDialog->panel, 0, &x, &y);
    y += 0xc;
    Ov004_PlaceSetupDialog(y);
    if (y < 0xc0) {
        return;
    }
    if (gOv004_SetupDialog->dims) {
        Ov004_SetTaskFunc(task, Ov004_BrightenBehindSetupDialog);
    } else {
        Ov004_SetTaskFunc(task, Ov004_FreeSetupDialog);
    }
}
