/* For a goal that is a point, the spot is the one of the point's table entry, and newHighlight stays
 * as it is. The European version then reads the spot from the map and clears newHighlight. */
#include "../game/ov011_core.h"

extern void Ov011_GetPlaceCentre(int place, int *x, int *y);

/* Duelist and place goals set a slot first. UpdateRadar can replace it. */
void Ov011_WalkToGoal(int goal) {
    MapWork *map = &gOv011_Map;
    int position[2];
    int x, y;

    if (goal >= GOAL_POINTS) {
        const GoalPoint *point = &gOv011_GoalPoints[goal - GOAL_POINTS];

        Ov011_SetTarget(FX(point->x), FX(point->y));
        map->spot = point->spot;
        map->updateChoice = 1;
        map->signal = SIGNAL_FOUND;
        Ov011_UpdateRadar();
        Ov011_UpdateChoice();
        position[0] = FX(point->x);
        position[1] = FX(point->y);
        Ov011_FindPathToPoint(position);
        Ov011_StartWalking();
        Ov011_ScrollToPlayer();
        return;
    }
    if (goal >= GOAL_PLACES) {
        int place = goal - (GOAL_PLACES - 1);
        const PlaceEntry *entry = &gOv011_PlaceList[place - 1];

        map->targetSlot = entry->number + PLACE_SLOT - 2;       /* one less than it should be */
        Ov011_GetPlaceCentre(place, &x, &y);
        Ov011_SetTarget(x, y);
        map->touchedPlace = Ov011_GetHitMapColour(x >> 12, y >> 12);
        map->spot = PLACE_COLOUR(entry->area - 1, entry->number - 1);
    } else {
        map->targetSlot = Ov011_FindDuelist(goal);
        Ov011_GetSlotPosition(map->targetSlot, &x, &y);
        Ov011_SetTarget(x, y);
        map->spot = Ov011_GetHitMapColour(x >> 12, y >> 12);
    }
    map->updateChoice = 1;
    map->signal = SIGNAL_FOUND;
    Ov011_UpdateRadar();
    map->newHighlight = 0;
    Ov011_UpdateChoice();
    Ov011_StartWalking();
    Ov011_ScrollToPlayer();
}
