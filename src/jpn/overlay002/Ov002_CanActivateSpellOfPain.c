#include "../game/ov002_effect.h"
#include "../game/ov002_costs.h"

int Ov002_CanActivateSpellOfPain(Ov002Effect *effect, Ov002Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    return (Ov002_GetEffectDamageSides(previous) & 2) > 0;
}
