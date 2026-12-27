#include "../game/ov002_effect_steps.h"

extern int Ov002_StartOptionalActivation(Ov002Effect *effect, int previous);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, int);

int Ov002_StartOptionalSpecialSummon(Ov002Effect *effect, int previous) {
    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous) == 0) {
        return -1;
    }
    return Ov002_StartOptionalActivation(effect, previous);
}
