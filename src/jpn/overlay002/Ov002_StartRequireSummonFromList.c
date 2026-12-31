#include "../game/ov002_effect.h"
#include "../game/ov002_activation_summon.h"

int Ov002_StartRequireSummonFromList(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CanActivateSpecialSummonFromList(effect, previous) != 0) {
        return 1;
    }
    return -1;
}
