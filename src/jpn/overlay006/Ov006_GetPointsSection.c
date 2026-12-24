#include "../game/ov006_core.h"

/* The range of attack or defence points, or -1. */
int Ov006_GetPointsSection(CardStore *store, int points) {
    int key = points;
    int section = Array_FindSorted(&key, gOv006_PointsSections, POINTS_SECTIONS, sizeof(PointsRange),
        Ov006_ComparePointsToRange);

    if (section >= POINTS_SECTIONS) {
        section = -1;
    }
    return section;
}
