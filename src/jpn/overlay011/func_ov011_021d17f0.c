#include "../game/ov011_core.h"

/* place: PLACE_ */
void Ov011_GetPlaceCentre(int place, int *x, int *y) {
    int area, index;
    const PlaceEntry *entry;

    place--;
    entry = &gOv011_PlaceList[place];
    area = entry->area - 1;
    index = entry->number - 1;
    *x = FX(PLACE_X(area, index));
    *y = FX(PLACE_Y(area, index));
}
