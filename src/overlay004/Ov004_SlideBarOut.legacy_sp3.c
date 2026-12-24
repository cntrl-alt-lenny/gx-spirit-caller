#include "ov004_wifi.h"

void Ov004_SlideBarOut(UiTask *task, void *arg) {
    int x;
    int y;

    Ov004_GetSpritePosition(gOv004_ButtonBar->frame, 0, &x, &y);
    y += BAR_STEP;
    Ov004_PlaceButtonBar(y);
    if (y >= UI_SCREEN_HEIGHT) {
        Ov004_SetTaskFunc(task, Ov004_FreeButtonBar);
    }
}
