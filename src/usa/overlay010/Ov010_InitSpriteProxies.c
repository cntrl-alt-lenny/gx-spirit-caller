#include "../game/ov010_core.h"

extern char gOv010_ImageProxy[], gOv010_PaletteProxy[];

/* The two remember where the sprite library puts pictures and palettes. */
void Ov010_InitSpriteProxies(void) {
    NNS_G2dInitImageProxy(gOv010_ImageProxy);
    NNS_G2dInitImagePaletteProxy(gOv010_PaletteProxy);
}
