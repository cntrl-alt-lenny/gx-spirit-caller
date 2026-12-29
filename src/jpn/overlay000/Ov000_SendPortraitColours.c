/* In the vertical blank: sends the colours of a portrait that wait, and frees their file. */
#include <nnsys/g2d_load.h>

#include "../game/ov000_story.h"

void Ov000_SendPortraitColours(Portrait *portrait) {
    char image[36];
    SpritePaletteLocation palette;

    if (!portrait->coloursWaiting) {
        return;
    }
    NNS_G2dInitImageProxy(image);
    NNS_G2dInitImagePaletteProxy(&palette);
    SpriteFile_SendPalette(portrait->colours, portrait->paletteOffset, Layer_GetSpriteEngine(portrait->layer),
        &palette, portrait->paletteSize);
    Memory_FreeBlock(portrait->coloursFile);
    portrait->coloursFile = 0;
    portrait->coloursWaiting = 0;
}
