#include "../game/ov002_effect_steps.h"

extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);

int func_ov002_021f84d4(Ov002Effect *effect) {
    Ov002_AddPlayerEffect(effect->player, 0x16be, 1, effect->copy);
    return 1;
}
