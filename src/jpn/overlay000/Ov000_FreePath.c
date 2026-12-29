#include "../game/ov000_story.h"

void Ov000_FreePath(CurvePath *path) {
    if (path == 0) {
        return;
    }
    if (path->points != 0) {
        Memory_FreeBlock(path->points);
    }
    Memory_FreeBlock(path);
}
