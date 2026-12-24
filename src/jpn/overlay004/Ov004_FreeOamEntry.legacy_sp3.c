#include "ov004_wifi.h"

void Ov004_FreeOamEntry(UiOam *oam) {
    int display = UI_BOTTOM;

    UiOam_Hide(oam);
    if (oam >= gOv004_Oam->oam[1]) {
        display = UI_TOP;
    }
    Ov004_ReturnToPool(gOv004_Oam->pools[display], oam);
}
