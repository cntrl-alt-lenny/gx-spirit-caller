#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateSummonFromDeckOrList(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_CanActivatePhotonGeneratorUnit(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CanActivateSummonFromDeckOrList(effect, previous)) {
        return Ov002_CountFittingSlots(effect) >= 2;
    }
    return 0;
}
