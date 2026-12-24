#include "../game/ov000_story.h"

void Ov000_AddPathPoint(CurvePath *path, Vec3 point, int duration) {
    Ov000_AppendPathPoint(path, &point, duration);
}
