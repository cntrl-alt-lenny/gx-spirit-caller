/* Empties the path and gives it memory. The old memory is freed only when it was too small;
 * otherwise it is lost. */
#include "../game/ov000_story.h"

void Ov000_ResetAndAllocatePathPoints(CurvePath *path, int capacity) {
    path->count = 0;
    if (path->points && capacity > path->capacity) {
        Memory_FreeBlock(path->points);
    }
    path->points = Memory_AllocForGroup(capacity * sizeof(PathPoint), 4, 0);
    path->capacity = capacity;
    path->hasTangents = 0;
}
