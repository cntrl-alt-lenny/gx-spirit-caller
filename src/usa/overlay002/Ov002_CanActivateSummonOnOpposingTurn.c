#include "../game/ov002_turn.h"
#include "../game/ov002_effect.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect,
        Ov002Effect *unusedContext);

int Ov002_CanActivateSummonOnOpposingTurn(Ov002Effect *effect, Ov002Effect *previous) {
    if (TURN.turnPlayer == effect->player) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous);
}
