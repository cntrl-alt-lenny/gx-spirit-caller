#include "../game/ov011_core.h"

void Ov011_GoToGoalArea(int area) {
    gOv011_Map.goalArea = area;
    gOv011_Map.area = gOv011_Map.goalArea;
    gOv011_Map.updateChoice = 1;
    Ov011_UpdateChoice();
    Ov011_StartWalking();
    gOv011_Map.goalStep = GOAL_WALK_TO_AREA;
}
