#include "ov004_wifi.h"

UiOam *Ov004_GetOamEntry(int display, int index) {
    return &gOv004_Oam->oam[display][index];
}
