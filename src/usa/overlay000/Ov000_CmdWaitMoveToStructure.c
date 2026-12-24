#include "../game/ov000_story.h"

int Ov000_CmdWaitMoveToStructure(void) {
    return Ov011_GetGoalStep() == 0;
}
