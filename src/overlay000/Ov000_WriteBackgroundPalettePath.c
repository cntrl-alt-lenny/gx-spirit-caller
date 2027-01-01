/* The path of the file that Ov000_LoadBackgroundPalette loads. */
#include "game/ov000_story.h"

void Ov000_WriteBackgroundPalettePath(int variant, int picture, int partOfDay, int effect,
    char *path) {
    Ov000_WriteBackgroundFilePath(variant, picture, partOfDay, effect, path, 1);
}
