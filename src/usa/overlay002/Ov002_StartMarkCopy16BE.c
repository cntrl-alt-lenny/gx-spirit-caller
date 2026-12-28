#include "../game/ov002_effect_steps.h"

extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov002_StartMarkCopy16BE(Ov002Effect *effect) {
    Ov002_AddPlayerEffect(effect->player, 0x16be, 1, effect->copy);
    return 1;
}
