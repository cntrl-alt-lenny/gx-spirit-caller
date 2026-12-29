#include "game/sprite_palette.h"
#include "../game/ov015_core.h"

extern int gOv015_ImageProxy[9];
extern SpritePaletteLocation gOv015_PaletteProxy;

/* Loads the pictures and colours of the sprites; engine is VRAM_2D_MAIN or VRAM_2D_SUB. */
void Ov015_LoadSpriteGraphics(int engine, int pictureOffset, int paletteOffset) {
    void *picture, *colours;
    void *file = SpriteFile_LoadPicture(&picture, gOv015_SpriteFiles[FILE_NCGR]);

    NNS_G2dLoadImage1DMapping(picture, pictureOffset, engine, gOv015_ImageProxy);
    Memory_Free(file);
    file = SpriteFile_LoadPalette(&colours, gOv015_SpriteFiles[FILE_NCLR]);
    NNS_G2dLoadPalette(colours, paletteOffset, engine, &gOv015_PaletteProxy);
    Memory_Free(file);
}
