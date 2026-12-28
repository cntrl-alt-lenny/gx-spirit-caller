#include "ov004_wifi.h"

void Ov004_PlaceButtonBar(int top) {
    u8 count = gOv004_BarButtonCounts.values[gOv004_ButtonBar->layout];
    int y = top + gOv004_BarButtonCorners[0].y - gOv004_BarCorner.y;
    int i;

    Ov004_SetSpritePosition(gOv004_ButtonBar->frame, UI_WHOLE_SPRITE, gOv004_BarCorner.x, top);
    for (i = 0; i < count; i++) {
        Ov004_SetSpritePosition(
            gOv004_ButtonBar->buttons[i], UI_WHOLE_SPRITE,
            gOv004_BarButtonCorners[gOv004_BarButtonPlaces[gOv004_ButtonBar->layout][i]].x, y);
    }
}
