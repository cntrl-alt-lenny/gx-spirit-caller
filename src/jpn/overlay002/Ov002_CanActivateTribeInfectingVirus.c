#include "../game/ov002_effect.h"
#include "../game/ov002_activation.h"

int Ov002_CanActivateTribeInfectingVirus(Ov002Effect *effect, Ov002Effect *previous) {
    return Ov002_CanActivateWithDiscardCost(effect, previous) ? 2 : 0;
}
