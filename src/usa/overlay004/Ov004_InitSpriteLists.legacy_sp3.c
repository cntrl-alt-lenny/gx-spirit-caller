#include "ov004_wifi.h"

/* Entries 64 to 127 of each display are for sprites; the first 64 are given out one by one. */
void Ov004_InitSpriteLists(void) {
    int i;

    gOv004_Sprites = Ov004_AllocCleared(2 * sizeof(UiSpriteScreen), 4);
    for (i = 0; i < 2; i++) {
        gOv004_Sprites[i].pool = Ov004_CreateFilledPool(32, gOv004_Sprites[i].sprites,
                                                        sizeof(UiSprite));
        gOv004_Sprites[i].list = Ov004_CreateList();
        gOv004_Sprites[i].first.oam = Ov004_GetOamEntry(i, 64);
        gOv004_Sprites[i].last.oam = Ov004_GetOamEntry(i, 127) + 1;
        Ov004_AddFirstNode(gOv004_Sprites[i].list, &gOv004_Sprites[i].first);
        Ov004_AddLastNode(gOv004_Sprites[i].list, &gOv004_Sprites[i].last);
    }
}
