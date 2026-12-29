#include "../game/ov002_effect.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_activation_summon.h"

int Ov002_CanActivateVampireGenesis(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous) == 0) {
        return 0;
    }
    if (Ov002_CanActivateOncePerTurn(effect, previous) == 0) {
        return 0;
    }
    return Ov002_CanActivateWithListableOtherHandCard(effect, previous) != 0;
}
