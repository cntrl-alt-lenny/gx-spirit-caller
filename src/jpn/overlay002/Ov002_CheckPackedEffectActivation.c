#include "../game/ov002_effect.h"

extern int Ov002_CheckEffectActivation(Ov002Effect *effect, Ov002Effect *other);
int Ov002_CheckPackedEffectActivation(u32 packed, u16 copy, int value)
{
    Ov002Effect effect = {0};
    effect.id = packed;
    effect.player = (packed & 0x80000000) >> 31;
    effect.swapPlayer = (u16)((packed & 0x1000000) >> 24);
    effect.category = (u16)((packed & 0xe00000) >> 21);
    effect.slot = (u16)((packed & 0x1f0000) >> 16);
    effect.event = (u16)((packed & 0x7e000000) >> 25);
    effect.copy = copy;
    effect.value = value;
    return Ov002_CheckEffectActivation(&effect, 0);
}

