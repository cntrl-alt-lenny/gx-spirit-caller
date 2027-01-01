#include "ov004_wifi.h"

void Ov004_PlaceAccessPointIcons(void) {
    int y = 0x36 - FX_ModS32(gOv004_AccessPointScroll, NETWORK_ROW_HEIGHT);
    int count = gOv004_AccessPoints->visibleCount;
    int i;

    if (count > NETWORK_ROWS) {
        count = NETWORK_ROWS;
    }
    for (i = 0; i < count; i++) {
        UiOam_SetPosition(gOv004_AccessPoints->security[i], 0xb3, y - 2);
        UiOam_SetPosition(gOv004_AccessPoints->signal[i], 0xd2, y + 1);
        y += NETWORK_ROW_HEIGHT;
    }
    gOv004_AccessPoints->scrolled = 1;
}
