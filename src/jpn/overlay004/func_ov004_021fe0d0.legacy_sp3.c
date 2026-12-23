#include "ov004_wifi.h"

static inline void SetMode(UiOam *oam, int mode)
{
    oam->attr01 = (oam->attr01 & ~0xc00) | (mode << 10);
}

static inline void SetPalette(UiOam *oam, int palette)
{
    oam->attr2 = (oam->attr2 & ~0xf000) | (palette << 12);
}

void func_ov004_021fe0d0(UiSprite *obj, int index, int mode, int palette)
{
    UiOam *oam = obj->oam;
    int i;

    if (index >= 0) {
        SetMode(&oam[index], mode);
        SetPalette(&oam[index], palette);
        return;
    }
    for (i = 0; i < obj->count; i++) {
        SetMode(&oam[i], mode);
        SetPalette(&oam[i], palette);
    }
}
