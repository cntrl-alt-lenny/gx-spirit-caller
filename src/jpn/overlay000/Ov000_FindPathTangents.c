/* The first tangents: in a point between two others the direction in the middle of both. */
#include "../game/ov000_story.h"

void Ov000_FindPathTangents(CurvePath *path) {
    int i;
    Vec3 next, previous;

    for (i = 1; i < path->count - 1; i++) {
        VEC_Subtract(&path->points[i + 1].position, &path->points[i].position, &next);
        VEC_Subtract(&path->points[i - 1].position, &path->points[i].position, &previous);
        VEC_Normalize(&next, &next);
        VEC_Normalize(&previous, &previous);
        VEC_Subtract(&next, &previous, &path->points[i].tangent);
        VEC_Normalize(&path->points[i].tangent, &path->points[i].tangent);
    }
    {
        Vec3 first;
        Ov000_FindStartTangent(&first, path, 0);
        SetTangent(&path->points[0], &first);
    }
    {
        Vec3 last;
        last = Ov000_FindEndTangent(path, path->count - 1);
        SetTangent(&path->points[path->count - 1], &last);
    }
    path->hasTangents = 1;
}
