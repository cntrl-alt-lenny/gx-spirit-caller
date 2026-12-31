#include "../game/ov011_core.h"

/* GOAL_; 0: no goal, or it is reached. */
int Ov011_GetGoalStep(void) {
    return gOv011_Map.goalStep;
}
