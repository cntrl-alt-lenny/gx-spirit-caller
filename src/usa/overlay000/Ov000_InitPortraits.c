/* Prepares both portraits, each on its side out of sight. Returns 0 when colours still wait to be
 * sent. */
#include "../game/ov000_story.h"

int Ov000_InitPortraits(void) {
    Portrait *portrait = gOv000_Portraits;
    int i;

    for (i = 0; i < PORTRAITS; i++) {
        if (portrait[i].coloursFile != 0) {
            return 0;
        }
    }
    for (i = 0; i < PORTRAITS; portrait++, i++) {
        if (portrait->loaded[0] != 0) {
            Ov000_FreePortrait(portrait);
        }
        Ov000_InitPortrait(portrait);
        portrait->pictureOffset = 0x80 + i * 0xe000;
        portrait->paletteOffset = (i + 1) << 9;
        portrait->extendedPalette = 1;
        portrait->layer = LAYER_DB_OBJ;
        portrait->priority = 2;
        Ov000_SetPortraitPosition(portrait, FX(i ? -256 : 256), 0);
        portrait->separateColours = 1;
    }
    return 1;
}
