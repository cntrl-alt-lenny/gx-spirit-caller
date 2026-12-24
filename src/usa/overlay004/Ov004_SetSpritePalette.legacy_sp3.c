#include "ov004_wifi.h"

/* Sets how one entry or the whole sprite is mixed, and its palette. */
void Ov004_SetSpritePalette(UiSprite *sprite, int index, int mode, int palette) {
    UiOam *entries = sprite->oam;
    int i;

    if (index >= 0) {
        UiOam_SetPalette(&entries[index], mode, palette);
        return;
    }
    for (i = 0; i < sprite->count; i++) {
        UiOam_SetPalette(&entries[i], mode, palette);
    }
}
