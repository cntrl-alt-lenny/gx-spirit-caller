#include "../game/ov006_core.h"

/* 0 when the points are in the range. */
int Ov006_ComparePointsToRange(const void *points, const void *range) {
    u32 both = *(const u32 *)range;             /* a PointsRange in one word */
    short last = (u16)(both >> 16);
    short value = (u16)*(const u32 *)points;
    short first = (u16)both;

    if (value > last) {
        return 1;
    }
    return -(value < first);
}
