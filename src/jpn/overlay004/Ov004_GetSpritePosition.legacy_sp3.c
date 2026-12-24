#include "ov004_wifi.h"

void Ov004_GetSpritePosition(UiSprite *sprite, int index, int *x, int *y) {
    UiOam *entries = sprite->oam;

    UiOam_GetPosition(&entries[index], (u32 *)x, (u32 *)y);
}
