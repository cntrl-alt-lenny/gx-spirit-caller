/* Makes the tangents shorter where the speeds before and after a point differ:
 * by 4 * a * b / (a + b)^2. */
#include "../game/ov000_story.h"

static inline int Multiply(int a, int b) {
    return FX_MUL(a, b);
}

void Ov000_ScalePathTangents(CurvePath *path) {
    int i;

    for (i = 1; i < path->count - 1; i++) {
        Vec3 previous, next;
        int before, after, scale;
        VEC_Subtract(&path->points[i].position, &path->points[i - 1].position, &previous);
        before = func_0208bec0(VEC_Mag(&previous), path->points[i - 1].duration);
        VEC_Subtract(&path->points[i + 1].position, &path->points[i].position, &next);
        after = func_0208bec0(VEC_Mag(&next), path->points[i].duration);
        scale = func_0208bec0(Multiply(Multiply(before, after), FX(4)),
            Multiply(before + after, before + after));
        path->points[i].tangent.x = Multiply(path->points[i].tangent.x, scale);
        path->points[i].tangent.y = Multiply(path->points[i].tangent.y, scale);
        path->points[i].tangent.z = Multiply(path->points[i].tangent.z, scale);
    }
}
