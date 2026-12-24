#include "ov004_wifi.h"

void Ov004_SlideBarIn(UiTask *task, void *arg) {
    int x;
    int y;

    Ov004_GetSpritePosition(gOv004_ButtonBar->frame, 0, &x, &y);
    y -= BAR_STEP;
    Ov004_PlaceButtonBar(y);
    if (y > gOv004_BarCorner.y) {
        return;
    }
    Ov004_PlaceButtonBar(gOv004_BarCorner.y);
    Ov004_SetTaskFunc(task, Ov004_DelayBarButtons);
}
