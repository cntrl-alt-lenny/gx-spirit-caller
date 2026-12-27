#include "../game/ov002_command.h"

extern void Ov002_EnterPhase(int phase);

void Ov002_CommandEnterBattlePhase(void) {
    Ov002_EnterPhase(BATTLE_PHASE);
}
