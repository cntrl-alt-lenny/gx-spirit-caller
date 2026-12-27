#include "../game/ov002_chain.h"

extern int Ov002_CheckPackedEffectActivation(unsigned int packed, int value, int extra);

int Ov002_CanActivateAreaEffectById(int player, u32 cardId) {
    u32 packed = (((u32)player << 31) & 0x80000000u) | (0x400000u | (NO_EFFECT_SLOT << 16)) |
                 (cardId & 0xffffu);
    return Ov002_CheckPackedEffectActivation(packed, 0, 0);
}
