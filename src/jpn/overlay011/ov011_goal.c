/* The walk to a goal by itself: to a duelist, a place or a point, also in another area. A
 * script asks for it (Ov000_CmdMoveToStructure), or another scene with SharedState.goalDuelist. */
#include "../game/ov011_core.h"

/* Four points, for GOAL_POINTS. In this overlay nothing asks for them; a script can. */
const GoalPoint gOv011_GoalPoints[4] = {
    { AREA_SOUTH, 3, 269, 190 },
    { AREA_CENTRE, 4, 135, 295 },
    { AREA_WEST, 7, 76, 317 },
    { AREA_EAST, 4, 210, 423 },
};

/* All places in the order of PLACE_, with the last entry empty. */
const PlaceEntry gOv011_PlaceList[] = {
    { AREA_CENTRE, 1 }, { AREA_CENTRE, 2 },
    { AREA_WEST, 1 }, { AREA_WEST, 2 }, { AREA_WEST, 3 },
    { AREA_SOUTH, 1 }, { AREA_SOUTH, 2 }, { AREA_SOUTH, 3 },
    { AREA_EAST, 1 }, { AREA_EAST, 2 }, { AREA_EAST, 3 },
    { AREA_NORTH, 1 }, { AREA_NORTH, 2 },
    { 0, 0 },
};

/* place: PLACE_ */
void Ov011_GetPlaceCentre(int place, int *x, int *y) {
    int area, index;
    const PlaceEntry *entry;

    place--;
    entry = &gOv011_PlaceList[place];
    area = entry->area - 1;
    index = entry->number - 1;
    *x = FX(gOv011_Areas[area].centres[index].x);
    *y = FX(gOv011_Areas[area].centres[index].y);
}

/* Duelist and place goals set a slot first. UpdateRadar can replace it. For a goal that is a point,
 * the spot is the one of the point's table entry, and newHighlight stays as it is. The European
 * version then reads the spot from the map and clears newHighlight. */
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
        map->spot = gOv011_Areas[entry->area - 1].colours[entry->number - 1];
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

/* Ends the walk when the player has arrived, and returns 0 then. */
int Ov011_FinishWalkIfArrived(void) {
    if (Ov011_HasArrived() == 0) {
        return 1;
    }
    Ov011_EndWalking();
    Ov011_SpendPathTime();
    Ov011_ClearPath();
    return 0;
}

/* Starts the way to a goal; Ov011_UpdateGoal goes on with it. */
void Ov011_GoToGoal(int goal) {
    MapWork *map = &gOv011_Map;
    int area;

    if (goal >= GOAL_POINTS) {
        area = gOv011_GoalPoints[goal - GOAL_POINTS].area;
    } else if (goal >= GOAL_PLACES) {
        area = gOv011_PlaceList[goal - GOAL_PLACES].area;
    } else {
        area = Duelist_GetRecordedArea(goal);
    }
    map->goal = goal;
    switch (map->view) {
    case VIEW_ISLAND:
        Ov011_EndWalking();
        Ov011_GoToGoalArea(area);
        map->goalArea = area;
        map->goalStep = GOAL_CHOOSE_AREA;
        break;
    case VIEW_AREA:
        if (area == map->area) {
            Ov011_WalkToGoal(goal);
            map->goalStep = GOAL_WALK;
            map->goalArea = area;
        } else {
            Ov011_LeaveAreaForGoal();
            map->goalStep = GOAL_WAIT_FOR_ISLAND;
            map->goalArea = area;
        }
        break;
    }
}

void Ov011_GoToGoalArea(int area) {
    gOv011_Map.goalArea = area;
    gOv011_Map.area = gOv011_Map.goalArea;
    gOv011_Map.updateChoice = 1;
    Ov011_UpdateChoice();
    Ov011_StartWalking();
    gOv011_Map.goalStep = GOAL_WALK_TO_AREA;
}

void Ov011_LeaveAreaForGoal(void) {
    MapWork *map = &gOv011_Map;

    if (map->view != VIEW_AREA) {
        return;
    }
    Ov011_LeaveArea();
    map->goalStep = GOAL_LEAVE_AREA;
}

/* GOAL_; 0: no goal, or it is reached. */
int Ov011_GetGoalStep(void) {
    return gOv011_Map.goalStep;
}

/* The change of the view is over, in one phase or the other. */
#define IS_VIEW_READY(map) \
    (((map)->phase == PHASE_ARRIVAL && (map)->step == STEP_SCRIPT) \
        || ((map)->phase == PHASE_CHOOSING && (map)->step == STEP_READY))

void Ov011_UpdateGoal(void) {
    MapWork *map = &gOv011_Map;

    switch (map->goalStep) {
    case GOAL_LEAVE_AREA:
        if (Ov011_HasNewHighlight() == 0) {
            map->goalStep = GOAL_NONE;
        }
        break;
    case GOAL_WALK_TO_AREA:
        if (Ov011_HasArrived() != 0) {
            map->goalStep = GOAL_NONE;
        }
        break;
    case GOAL_WAIT_FOR_ISLAND:
        if (IS_VIEW_READY(map)) {
            Ov011_EndWalking();
            map->area = map->goalArea;
            map->goalStep = GOAL_CHOOSE_AREA;
        }
        break;
    case GOAL_CHOOSE_AREA:
        if (Ov011_HasNewHighlight() == 0) {
            map->updateChoice = 1;
            Ov011_UpdateChoice();
            Ov011_StartWalking();
            map->goalStep = GOAL_CROSS_ISLAND;
        }
        break;
    case GOAL_CROSS_ISLAND:
        if (Ov011_HasArrived() != 0) {
            Ov011_EndWalking();
            Ov011_SpendPathTime();
            Ov011_ClearPath();
            Ov011_GoToArea();
            Ov011_ScrollToPlayer();
            map->goalStep = GOAL_WAIT_FOR_AREA;
        }
        break;
    case GOAL_WAIT_FOR_AREA:
        if (IS_VIEW_READY(map)) {
            Ov011_GoToGoal(map->goal);
            map->goalStep = GOAL_WALK;
        }
        break;
    case GOAL_WALK:
        if (Ov011_FinishWalkIfArrived() == 0) {
            Ov011_ScrollToTarget();
            map->freeScroll = 0;
            map->goalStep = GOAL_NONE;
            map->goalDuelist = 0;
        }
        break;
    }
}
