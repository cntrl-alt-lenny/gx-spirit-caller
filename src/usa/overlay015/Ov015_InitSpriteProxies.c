#include "../game/ov015_palette.h"
#include "../game/ov015_values.h"
#include "game/sprite_palette.h"
#include "../game/ov015_core.h"

/* The two remember where the sprite library puts pictures and palettes. */
void Ov015_InitSpriteProxies(void) {
    NNS_G2dInitImageProxy(gOv015_ImageProxy);
    NNS_G2dInitImagePaletteProxy(&gOv015_PaletteProxy);
}
