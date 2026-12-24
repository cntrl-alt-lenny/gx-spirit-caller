/* Loads a file for the chosen picture that nothing uses. That it should be a palette is a guess:
 * one of the formats for it ends in .5pl, the others are pictures. */
#include "../game/ov000_story.h"

void Ov000_LoadBackgroundPalette(void) {
    char path[32];

    Ov000_WriteBackgroundPalettePath(gOv000_Story.background.variant,
        gOv000_Story.background.picture, gOv000_Story.background.partOfDay, 0, path);
    gOv000_Story.background.paletteFile = File_Load(path, 4, 0);
}
