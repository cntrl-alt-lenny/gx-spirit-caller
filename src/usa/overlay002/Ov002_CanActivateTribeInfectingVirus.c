#include "../game/ov002_effect.h"

extern int Ov002_CanActivateWithDiscardCost(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateTribeInfectingVirus(Ov002Effect *arg0, Ov002Effect *arg1) {
    return Ov002_CanActivateWithDiscardCost(arg0, arg1) ? 2 : 0;
}
