#include "../game/ov000_story.h"

void Ov000_GetPathPoint(Vec3 *point, const CurvePath *path, int time) {
    Ov000_FindPathPoint(point, path, time);
}
