/* Empties the path and gives it memory. The old memory is freed only when it was too small;
 * otherwise it is lost. */
#include "../game/ov000_story.h"

void Ov000_ReservePathPoints(CurvePath *path, int capacity) {
    path->count = 0;
    if (path->points && capacity > path->capacity) {
        Task_InvokeLocked(path->points);
    }
    path->points = Task_PostLocked(capacity * sizeof(PathPoint), 4, 0);
    path->capacity = capacity;
    path->hasTangents = 0;
}
