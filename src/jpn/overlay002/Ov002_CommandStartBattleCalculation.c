#include "../game/ov002_command.h"

/* Enter calculation at step 6. A clear low bit selects substep 1. */
void Ov002_CommandStartBattleCalculation(void) {
    DUEL.battleStep = 6;
    DUEL.battleStepState = (COMMAND.a & 1) == 0;
    DUEL.flags |= 1;
    COMMAND_QUEUE.active = 0;
}
