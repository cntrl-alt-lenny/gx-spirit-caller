#include "ov004_wifi.h"

extern u16 gOv004_AccessPointScroll;

void Ov004_PlaceAccessPointIcons(void) {
    int y = 0x36 - FX_ModS32(gOv004_AccessPointScroll, 0x1c);
    int count = gOv004_AccessPoints->visibleCount;
    int i;

    if (count > 5) {
        count = 5;
    }
    for (i = 0; i < count; i++) {
        UiOam_SetPosition(gOv004_AccessPoints->security[i], 0xb3, y - 2);
        UiOam_SetPosition(gOv004_AccessPoints->signal[i], 0xd2, y + 1);
        y += 0x1c;
    }
    gOv004_AccessPoints->scrolled = 1;
}
