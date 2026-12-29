#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_start_effect.h"

int Ov002_StartOptionalSpecialSummon(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous) == 0) {
        return -1;
    }
    return Ov002_StartOptionalActivation(effect, previous);
}
