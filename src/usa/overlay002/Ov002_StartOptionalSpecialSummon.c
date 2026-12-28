#include "../game/ov002_effect_steps.h"

extern int Ov002_StartOptionalActivation(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_StartOptionalSpecialSummon(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous) == 0) {
        return -1;
    }
    return Ov002_StartOptionalActivation(effect, previous);
}
