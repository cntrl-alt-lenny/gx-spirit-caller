#include "game/sprite_palette.h"
#include "../game/ov010_core.h"

extern int gOv010_ImageProxy[9];
extern SpritePaletteLocation gOv010_PaletteProxy;

/* The two remember where the sprite library puts pictures and palettes. */
void Ov010_InitSpriteProxies(void) {
    NNS_G2dInitImageProxy(gOv010_ImageProxy);
    NNS_G2dInitImagePaletteProxy(&gOv010_PaletteProxy);
}
