#include "../game/ov002_effect.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect,
        Ov002Effect *unusedContext);
extern int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_CanActivateWithListableOtherHandCard(Ov002Effect *effect,
        Ov002Effect *unusedContext);

int Ov002_CanActivateVampireGenesis(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous) == 0) {
        return 0;
    }
    if (Ov002_CanActivateOncePerTurn(effect, previous) == 0) {
        return 0;
    }
    return Ov002_CanActivateWithListableOtherHandCard(effect, previous) != 0;
}
