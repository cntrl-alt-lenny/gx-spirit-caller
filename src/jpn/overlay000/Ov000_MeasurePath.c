/* The length of a part of the path, in straight steps. It is right only when `start` and all z are
 * 0: the first step always begins at the start of the path, and the z of the point before is taken
 * as 0. */
#include "../game/ov000_story.h"

static inline int GetDistance(const Vec3 *a, const Vec3 *b) {
    int x = a->x - b->x;
    int y = a->y - b->y;
    int z = a->z - b->z;
    return FX_Sqrt(FX_MUL(x, x) + FX_MUL(y, y) + FX_MUL(z, z));
}

int Ov000_MeasurePath(const CurvePath *path, short start, short end, short step) {
    int length = 0;
    Vec3 first, point, last;
    Vec3 previous;

    Ov000_FindPathPoint(&first, path, 0);
    previous.x = first.x;
    previous.y = first.y;
    previous.z = 0;
    for (start += step; end > start; start += step) {
        Vec3 next;
        Ov000_FindPathPoint(&point, path, start);
        next.x = point.x;
        next.y = point.y;
        next.z = point.z;
        length += GetDistance(&previous, &next);
        previous.x = next.x;
        previous.y = next.y;
    }
    Ov000_FindPathPoint(&last, path, end);
    return length + GetDistance(&previous, &last);
}
