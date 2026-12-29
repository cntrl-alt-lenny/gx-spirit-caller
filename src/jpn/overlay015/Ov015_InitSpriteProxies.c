#include "game/sprite_palette.h"
#include "../game/ov015_core.h"

extern int gOv015_ImageProxy[9];
extern SpritePaletteLocation gOv015_PaletteProxy;

/* The two remember where the sprite library puts pictures and palettes. */
void Ov015_InitSpriteProxies(void) {
    NNS_G2dInitImageProxy(gOv015_ImageProxy);
    NNS_G2dInitImagePaletteProxy(&gOv015_PaletteProxy);
}
