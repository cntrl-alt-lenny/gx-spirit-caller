#include "../game/ov002_effect_steps.h"

extern void Ov002_AddPlayerEffect(unsigned int player, unsigned int, unsigned int,
        unsigned short field9);

int Ov002_ResolveApplyPlayerEffect(Ov002Effect *effect) {
    unsigned int copy = 0;

    if (effect->id == SUPER_REJUVENATION) {
        copy = effect->copy;
    }
    Ov002_AddPlayerEffect(effect->player, effect->id, 1, copy);
    return 0;
}
