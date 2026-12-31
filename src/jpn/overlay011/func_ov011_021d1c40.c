/* The walk to a goal by itself: to a duelist, a place or a point, also in another area. A
 * script asks for it (Ov000_CmdMoveToStructure), or another scene with SharedState.goalDuelist. */
#include "../game/ov011_core.h"

extern int Ov011_FinishWalkIfArrived(void);
extern void Ov011_GoToGoal(int goal);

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
