/* As Ov000_FindStartTangent, for the curve that comes from the point before. */
#include "../game/ov000_story.h"

Vec3 Ov000_FindEndTangent(CurvePath *path, int point) {
    Vec3 v;

    VEC_Subtract(&path->points[point].position, &path->points[point - 1].position, &v);
    v.x = func_0208bec0(3 * v.x, path->points[point - 1].duration);
    v.y = func_0208bec0(3 * v.y, path->points[point - 1].duration);
    v.z = func_0208bec0(3 * v.z, path->points[point - 1].duration);
    VEC_Subtract(&v, &path->points[point - 1].tangent, &v);
    v.x = FX_MUL(v.x, FX(1) / 2);
    v.y = FX_MUL(v.y, FX(1) / 2);
    v.z = FX_MUL(v.z, FX(1) / 2);
    return v;
}
