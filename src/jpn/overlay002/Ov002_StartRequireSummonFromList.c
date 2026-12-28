#include "../game/ov002_effect.h"

extern int Ov002_CanActivateSpecialSummonFromList(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_StartRequireSummonFromList(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CanActivateSpecialSummonFromList(effect, previous) != 0) return 1;
    return -1;
}
