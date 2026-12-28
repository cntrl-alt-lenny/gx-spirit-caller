#include "../game/ov000_story.h"

int Ov000_CmdWaitMoveToStructure(int *args) {
    return Ov011_GetGoalStep() == 0;
}
