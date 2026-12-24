#include "ov004_wifi.h"

extern u16 gOv004_AccessPointScroll;

void Ov004_DrawAccessPoints(void) {
    int first = FX_DivS32(gOv004_AccessPointScroll, 0x1c);
    int count = gOv004_AccessPoints->visibleCount;
    int index;
    int i;

    Ov004_ClearCanvas(gOv004_AccessPoints->canvas, 0);
    if (count > 5) {
        count = 5;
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
