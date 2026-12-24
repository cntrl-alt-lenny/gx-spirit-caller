#include "../game/ov010_core.h"

extern char gOv010_ImageProxy[], gOv010_PaletteProxy[];

/* Loads the pictures and colours of the sprites; engine is VRAM_2D_MAIN or VRAM_2D_SUB. */
void Ov010_LoadSpriteGraphics(int engine, int pictureOffset, int paletteOffset) {
    void *picture, *colours;
    void *file = SpriteFile_LoadPicture(&picture, gOv010_SpriteFiles[FILE_NCGR]);

    NNS_G2dLoadImage1DMapping(picture, pictureOffset, engine, gOv010_ImageProxy);
    Task_Invoke(file);
    file = SpriteFile_LoadPalette(&colours, gOv010_SpriteFiles[FILE_NCLR]);
    NNS_G2dLoadPalette(colours, paletteOffset, engine, gOv010_PaletteProxy);
    Task_Invoke(file);
}
