/* Ov002_CanActivateOutsideBattlePhase: returns 1 iff `data_ov002_022cf08c.phase != 3`. */
#include "../game/ov002_duel.h"

int Ov002_CanActivateOutsideBattlePhase(void) {
    return data_ov002_022cf08c.phase != 3;
}
