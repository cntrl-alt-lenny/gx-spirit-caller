#include "ov004_wifi.h"

/* Hides a sprite and gives its hardware entries back. */
void Ov004_FreeSprite(UiSprite *sprite) {
    int display = UI_BOTTOM;
    UiOam *oam;
    int i;

    for (i = 0, oam = sprite->oam; i < sprite->count; i++, oam++) {
        UiOam_Hide(oam);
    }
    Ov004_RemoveNode(sprite);
    if ((u8 *)sprite >= (u8 *)&gOv004_Sprites[1]) {
        display = UI_TOP;
    }
    Ov004_ReturnToPool(gOv004_Sprites[display].pool, sprite);
}
