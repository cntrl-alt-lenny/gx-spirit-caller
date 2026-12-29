#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"

int Ov002_CanActivatePhotonGeneratorUnit(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CanActivateSummonFromDeckOrList(effect, previous)) {
        return Ov002_CountFittingSlots(effect) >= 2;
    }
    return 0;
}
