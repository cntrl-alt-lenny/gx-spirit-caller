#include "../game/ov002_turn.h"

extern int Ov002_IsBattlePhaseAllowed(int player);

int Ov002_CanStillEnterBattlePhase(int player) {
    if (DUEL.phase > BATTLE_PHASE) {
        return 0;
    }
    return Ov002_IsBattlePhaseAllowed(player);
}
