#include "../game/ov002_command.h"

extern void Ov002_RefreshBattleStats(int apply);

void Ov002_CommandResumeBattleAtStepNine(void) {
    Ov002_RefreshBattleStats(0);
    DUEL.battleStep = 9;
    DUEL.battleStepState = 0;
    COMMAND_QUEUE.active = 0;
}
