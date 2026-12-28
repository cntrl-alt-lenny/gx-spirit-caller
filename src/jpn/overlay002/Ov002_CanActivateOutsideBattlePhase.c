/* Ov002_CanActivateOutsideBattlePhase: returns 1 iff `gOv002_Duel.phase != 3`. */
#include "../game/ov002_duel.h"

int Ov002_CanActivateOutsideBattlePhase(void) {
    return gOv002_Duel.phase != 3;
}
