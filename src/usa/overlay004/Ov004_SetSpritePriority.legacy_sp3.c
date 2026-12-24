#include "ov004_wifi.h"

void Ov004_SetSpritePriority(UiSprite *sprite, int index, int priority) {
    UiOam *entries = sprite->oam;
    int i;

    if (index >= 0) {
        UiOam_SetPriority(&entries[index], priority);
        return;
    }
    for (i = 0; i < sprite->count; i++) {
        UiOam_SetPriority(&entries[i], priority);
    }
}
