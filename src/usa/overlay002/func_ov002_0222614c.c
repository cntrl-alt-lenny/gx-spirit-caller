#include "../game/ov002_effect_steps.h"

extern void Ov002_AddPlayerEffect(unsigned int player, unsigned short, unsigned int k,
        unsigned int z);

int func_ov002_0222614c(Ov002Effect *effect) {
    Ov002_AddPlayerEffect(1 - effect->player, effect->id, 17, 0);
    return 0;
}
