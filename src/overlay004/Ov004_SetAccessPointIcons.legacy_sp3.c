#include "ov004_wifi.h"

void Ov004_SetAccessPointIcons(int index, int slot) {
    if (index >= gOv004_AccessPoints->visibleCount) {
        return;
    }
    gOv004_AccessPoints->security[slot]->attr2 =
        (gOv004_AccessPoints->security[slot]->attr2 & ~0x3ff) |
        gOv004_AccessPoints->securityChars[gOv004_AccessPoints->networks[index].security];
    gOv004_AccessPoints->signal[slot]->attr2 =
        (gOv004_AccessPoints->signal[slot]->attr2 & ~0x3ff) |
        gOv004_AccessPoints->signalChars[gOv004_AccessPoints->networks[index].linkLevel];
}
