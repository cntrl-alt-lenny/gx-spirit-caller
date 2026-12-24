#include "ov004_wifi.h"

/* Takes a hardware entry and copies `src` to it. */
UiOam *Ov004_AllocOamEntry(int display, const UiOam *src) {
    void *oam = Ov004_TakeFromPool(gOv004_Oam->pools[display]);

    Copy32(src, oam, sizeof(UiOam));
    return oam;
}
