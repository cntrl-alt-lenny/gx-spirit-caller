#include "../game/ov015_core.h"

extern char gOv015_ImageProxy[], gOv015_PaletteProxy[];

/* Loads the pictures and colours of the sprites; engine is VRAM_2D_MAIN or VRAM_2D_SUB. */
void Ov015_LoadSpriteGraphics(int engine, int pictureOffset, int paletteOffset) {
    void *picture, *colours;
    void *file = func_0201ed58(&picture, gOv015_SpriteFiles[FILE_NCGR]);

    NNS_G2dLoadImage1DMapping(picture, pictureOffset, engine, gOv015_ImageProxy);
    Task_Invoke(file);
    file = func_0201ed90(&colours, gOv015_SpriteFiles[FILE_NCLR]);
    NNS_G2dLoadPalette(colours, paletteOffset, engine, gOv015_PaletteProxy);
    Task_Invoke(file);
}
