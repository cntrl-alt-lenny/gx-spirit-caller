#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateSuperConductorTyranno(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_SlotHasEffect(effect->player, effect->slot, effect->id) != 0) {
        return 0;
    }
    return Ov002_CanActivateOncePerTurn(effect, previous);
}
