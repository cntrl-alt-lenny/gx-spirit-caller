#include "../game/ov002_effect.h"

extern int Ov002_GetEffectDamageSides(Ov002Effect *effect);

int Ov002_CanActivateSpellOfPain(Ov002Effect *effect, Ov002Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    return (Ov002_GetEffectDamageSides(previous) & 2) > 0;
}
