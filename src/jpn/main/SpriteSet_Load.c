#include "../game/sprite_list.h"
#include <nnsys/g2d_load.h>

/* The banks point into the two files the caller keeps. The picture and palette
 * files can be freed as soon as their contents reach video memory. */
void SpriteSet_Load(AnimationBank **animations, CellBank **cells, CellAnimation **sprites,
    int pictureOffset, int paletteOffset, int engine, const SpriteFiles *files, int extendedPalette,
    int paletteSize, void **loaded) {
    void *picture;
    void *colours;
    int imageLocation[9];
    SpritePaletteLocation paletteLocation;
    void *file;

    NNS_G2dInitImageProxy(imageLocation);
    NNS_G2dInitImagePaletteProxy(&paletteLocation);
    if (files->ncer != 0 && files->nanr != 0) {
        loaded[0] = SpriteFile_LoadCells(cells, files->ncer);
        loaded[1] = SpriteFile_LoadAnimations(animations, files->nanr);
        CellAnimation_CreateAll(*animations, *cells, sprites);
    }
    if (files->ncgr != 0) {
        file = SpriteFile_LoadPicture(&picture, files->ncgr);
        NNS_G2dLoadImage1DMapping(picture, pictureOffset, engine, imageLocation);
        Task_InvokeLocked(file);
    }
    if (files->nclr != 0) {
        file = SpriteFile_LoadPalette(&colours, files->nclr);
        ((SpritePalette *)colours)->extended = extendedPalette;
        if (paletteSize > 0) {
            SpriteFile_SendPalette(colours, paletteOffset, engine, &paletteLocation, paletteSize);
        }
        Task_InvokeLocked(file);
    }
}
