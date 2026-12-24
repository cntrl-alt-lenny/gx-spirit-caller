/* The tangent of a point that fits the curve to the next point: half of
 * 3 * way / time - the tangent there. */
#include "../game/ov000_story.h"

void Ov000_FindStartTangent(Vec3 *tangent, CurvePath *path, int point) {
    Vec3 v;

    VEC_Subtract(&path->points[point + 1].position, &path->points[point].position, &v);
    v.x = func_0208bec0(3 * v.x, path->points[point].duration);
    v.y = func_0208bec0(3 * v.y, path->points[point].duration);
    v.z = func_0208bec0(3 * v.z, path->points[point].duration);
    VEC_Subtract(&v, &path->points[point + 1].tangent, &v);
    v.x = FX_MUL(v.x, FX(1) / 2);
    v.y = FX_MUL(v.y, FX(1) / 2);
    v.z = FX_MUL(v.z, FX(1) / 2);
    *tangent = v;
}
