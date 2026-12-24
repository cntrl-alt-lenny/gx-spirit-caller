#include "ov004_wifi.h"

extern u16 gOv004_AccessPointScroll;

void Ov004_CreateAccessPointScrollBar(void) {
    int type;
    int position = 0;

    gOv004_AccessPoints->maxScroll = (gOv004_AccessPoints->visibleCount - 4) * 0x1c;
    if (gOv004_AccessPoints->visibleCount <= 4) {
        type = 0;
        gOv004_AccessPoints->count = 0;
    } else if (gOv004_AccessPoints->visibleCount <= 8) {
        gOv004_AccessPoints->count = 0x1f;
        type = 1;
    } else {
        gOv004_AccessPoints->count = 0x37;
        type = 2;
    }
    if (type != 0) {
        position = FX_DivS32(gOv004_AccessPointScroll * gOv004_AccessPoints->count,
                             gOv004_AccessPoints->maxScroll);
    }
    Ov004_CreateScrollBar(type, 0x55, 0xec, 0x3f, position);
}
