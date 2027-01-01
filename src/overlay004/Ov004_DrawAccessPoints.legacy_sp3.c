#include "ov004_wifi.h"

void Ov004_DrawAccessPoints(void) {
    int first = FX_DivS32(gOv004_AccessPointScroll, NETWORK_ROW_HEIGHT);
    int count = gOv004_AccessPoints->visibleCount;
    int index;
    int i;

    Ov004_ClearCanvas(gOv004_AccessPoints->canvas, 0);
    if (count > NETWORK_ROWS) {
        count = NETWORK_ROWS;
    }
    for (index = first, i = 0; i < count; i++, index++) {
        Ov004_DrawAccessPointName(index, i);
    }
    for (i = 0; i < count; i++) {
        Ov004_SetAccessPointIcons(first, i);
        first++;
    }
    Ov004_MarkCanvasDirty(gOv004_AccessPoints->canvas);
    Ov004_PlaceAccessPointIcons();
}
