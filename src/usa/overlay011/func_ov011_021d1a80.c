#include "../game/ov011_core.h"

extern void Ov011_WalkToGoal(int goal);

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
