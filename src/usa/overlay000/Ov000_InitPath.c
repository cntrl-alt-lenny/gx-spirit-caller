#include <nitro/mi.h>

#include "../game/ov000_story.h"

void Ov000_InitPath(CurvePath **path, int capacity) {
    CurvePath *newPath = *path;

    if (!newPath) {
        newPath = Memory_AllocForGroup(sizeof(CurvePath), 4, 0);
        Fill32(0, newPath, sizeof(CurvePath));
    }
    Ov000_ResetAndAllocatePathPoints(newPath, capacity);
    *path = newPath;
}
