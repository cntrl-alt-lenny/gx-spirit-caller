#include "../game/ov002_effect_steps.h"

extern void Ov002_AddPlayerEffect(unsigned int player, unsigned short, unsigned int k,
        unsigned int z);

int func_ov002_02220a88(Ov002Effect *effect) {
    Ov002_AddPlayerEffect(effect->player, effect->id, 4, 0);
    return 0;
}
