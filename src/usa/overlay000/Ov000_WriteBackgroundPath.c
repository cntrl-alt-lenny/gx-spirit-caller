#include "../game/ov000_story.h"

void Ov000_WriteBackgroundPath(int variant, int picture, int partOfDay, int effect, char *path) {
    Ov000_WriteBackgroundFilePath(variant, picture, partOfDay, effect, path, 0);
}
