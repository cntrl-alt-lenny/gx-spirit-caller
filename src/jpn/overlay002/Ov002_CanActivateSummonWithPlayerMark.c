#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect,
        Ov002Effect *unusedContext);

int Ov002_CanActivateSummonWithPlayerMark(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_SlotHasEffect(effect->player, PLAYER_EFFECTS, effect->id) == 0) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous);
}
