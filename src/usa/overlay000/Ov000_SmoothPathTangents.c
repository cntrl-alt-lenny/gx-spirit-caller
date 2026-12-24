/* Moves each tangent to the mean of the two that fit the curves on its sides. */
#include "../game/ov000_story.h"

void Ov000_SmoothPathTangents(CurvePath *path) {
    Vec3 mean, previous, before, after, first, endTangent, startTangent, last;
    int i;

    Ov000_FindStartTangent(&first, path, 0);
    previous = first;
    for (i = 1; i < path->count - 1; i++) {
        int timeBefore, timeAfter;
        endTangent = Ov000_FindEndTangent(path, i);
        before.x = endTangent.x;
        before.y = endTangent.y;
        before.z = endTangent.z;
        Ov000_FindStartTangent(&startTangent, path, i);
        after.x = startTangent.x;
        after.y = startTangent.y;
        after.z = startTangent.z;
        before.x = FX_MUL(before.x, path->points[i].duration);
        before.y = FX_MUL(before.y, path->points[i].duration);
        before.z = FX_MUL(before.z, path->points[i].duration);
        after.x = FX_MUL(after.x, path->points[i - 1].duration);
        after.y = FX_MUL(after.y, path->points[i - 1].duration);
        after.z = FX_MUL(after.z, path->points[i - 1].duration);
        VEC_Add(&before, &after, &mean);
        timeBefore = path->points[i - 1].duration;
        timeAfter = path->points[i].duration;
        mean.x = func_0208bec0(mean.x, timeBefore + timeAfter);
        mean.y = func_0208bec0(mean.y, timeBefore + timeAfter);
        mean.z = func_0208bec0(mean.z, timeBefore + timeAfter);
        SetTangent(&path->points[i - 1], &previous);
        previous.x = mean.x;
        previous.y = mean.y;
        previous.z = mean.z;
    }
    last = Ov000_FindEndTangent(path, path->count - 1);
    SetTangent(&path->points[path->count - 1], &last);
    SetTangent(&path->points[path->count - 2], &previous);
}
