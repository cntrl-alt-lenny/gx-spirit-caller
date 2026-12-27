#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(void *effect, int);

int Ov002_StartRequireSpecialSummon(Ov002Effect *effect, int previous) {
    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous) != 0) {
        return 1;
    }
    return -1;
}
