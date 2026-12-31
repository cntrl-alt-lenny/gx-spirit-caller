#include "../game/ov011_core.h"

void Ov011_LeaveAreaForGoal(void) {
    MapWork *map = &gOv011_Map;

    if (map->view != VIEW_AREA) {
        return;
    }
    Ov011_LeaveArea();
    map->goalStep = GOAL_LEAVE_AREA;
}
