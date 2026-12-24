#include "ov004_wifi.h"

UiOam *Ov004_GetSpriteEntry(UiSprite *sprite, int index) {
    return &sprite->oam[index];
}
