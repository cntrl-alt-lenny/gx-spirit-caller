/* Loads the four files of a portrait. With separateColours the colours wait for the vertical blank,
 * where Ov000_SendPortraitColours sends them. */
#include "../game/ov000_story.h"

void Ov000_LoadPortraitFiles(Portrait *portrait, char **paths, int paletteSize) {
    char *files[4];
    int i;
    int engine;

    if (portrait->loaded[0] != 0) {
        Ov000_FreePortrait(portrait);
    }
    for (i = 0; i < 4; i++) {
        files[i] = paths[i];
    }
    if (portrait->separateColours) {
        files[3] = 0;
    }
    portrait->paletteSize = paletteSize;
    Sprite_DoNothing();
    engine = Layer_GetSpriteEngine(portrait->layer);
    SpriteSet_Load(&portrait->animations, &portrait->cells, portrait->sprites,
        portrait->pictureOffset, portrait->paletteOffset, engine, (SpriteFiles *)files,
        portrait->extendedPalette, paletteSize, portrait->loaded);
    if (portrait->separateColours) {
        portrait->coloursFile = SpriteFile_LoadPalette((void **)&portrait->colours, paths[3]);
        portrait->colours->extended = portrait->extendedPalette;
        portrait->coloursWaiting = 1;
    }
}
