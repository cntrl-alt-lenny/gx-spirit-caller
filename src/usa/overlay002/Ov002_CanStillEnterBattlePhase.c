#include "../game/ov002_turn.h"
#include "../game/ov002_attack.h"

int Ov002_CanStillEnterBattlePhase(int player) {
    if (DUEL.phase > BATTLE_PHASE) {
        return 0;
    }
    return Ov002_IsBattlePhaseAllowed(player);
}
