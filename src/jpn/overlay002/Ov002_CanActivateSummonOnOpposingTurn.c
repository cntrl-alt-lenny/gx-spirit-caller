#include "../game/ov002_turn.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_activation_summon.h"

int Ov002_CanActivateSummonOnOpposingTurn(Ov002Effect *effect, Ov002Effect *previous) {
    if (TURN.turnPlayer == effect->player) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous);
}
