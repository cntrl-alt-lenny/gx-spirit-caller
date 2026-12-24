#include "../game/ov015_core.h"

extern char gOv015_ImageProxy[], gOv015_PaletteProxy[];

/* The two remember where the sprite library puts pictures and palettes. */
void Ov015_InitSpriteProxies(void) {
    NNS_G2dInitImageProxy(gOv015_ImageProxy);
    NNS_G2dInitImagePaletteProxy(gOv015_PaletteProxy);
}
