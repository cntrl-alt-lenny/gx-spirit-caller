#include "../game/ov000_story.h"

void Ov000_FindPathPoint(Vec3 *point, const CurvePath *path, int time) {
    int pathTime = FX_MUL(time, path->duration);
    int start = 0;
    int i = 0;
    Vec3 startTangent, endTangent;

    while (start + path->points[i].duration < pathTime && i < 100) {
        start += path->points[i].duration;
        i++;
    }
    time = func_0208bec0(pathTime - start, path->points[i].duration);
    startTangent.x = FX_MUL(path->points[i].tangent.x, path->points[i].duration);
    startTangent.y = FX_MUL(path->points[i].tangent.y, path->points[i].duration);
    startTangent.z = FX_MUL(path->points[i].tangent.z, path->points[i].duration);
    endTangent.x = FX_MUL(path->points[i + 1].tangent.x, path->points[i].duration);
    endTangent.y = FX_MUL(path->points[i + 1].tangent.y, path->points[i].duration);
    endTangent.z = FX_MUL(path->points[i + 1].tangent.z, path->points[i].duration);
    Ov000_FindCurvePoint(point, &path->points[i].position, &startTangent,
        &path->points[i + 1].position, &endTangent, time);
}
