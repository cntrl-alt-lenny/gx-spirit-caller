#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"

int Ov002_CanActivateFormationUnion(Ov002Effect *effect, Ov002Effect *previous) {
    effect->targets[2] = 1;
    if (Ov002_FindFreeSpellZone(effect->player) >= 0) {
        if (Ov002_CountFittingSlots(effect) != 0) {
            return 2;
        }
    }
    effect->targets[2] = 2;
    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous) != 0) {
        if (Ov002_CountFittingSlots(effect) != 0) {
            return 2;
        }
    }
    return 0;
}
