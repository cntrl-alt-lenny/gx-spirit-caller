#include "../game/ov002_effect.h"

extern int Ov002_CanActivateWithDiscardCost(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateTribeInfectingVirus(Ov002Effect *effect, Ov002Effect *previous) {
    return Ov002_CanActivateWithDiscardCost(effect, previous) ? 2 : 0;
}
