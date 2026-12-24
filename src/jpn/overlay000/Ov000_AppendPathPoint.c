#include "../game/ov000_story.h"

void Ov000_AppendPathPoint(CurvePath *path, const Vec3 *point, int duration) {
    Vec3 *position;

    if (path->count == 0) {
        path->duration = 0;
    } else {
        path->points[path->count - 1].duration = duration;
        path->duration += path->points[path->count - 1].duration;
    }
    position = &path->points[path->count++].position;
    position->x = point->x;
    position->y = point->y;
    position->z = point->z;
}
