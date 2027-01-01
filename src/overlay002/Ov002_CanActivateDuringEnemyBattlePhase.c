#include "game/ov002_effect.h"
#include "game/ov002_field.h"

int Ov002_CanActivateDuringEnemyBattlePhase(Ov002Effect *effect) {
    if (effect->player == gOv002_Duel.turnPlayer) {
        return 0;
    }
    return gOv002_Duel.phase == BATTLE_PHASE;
}
