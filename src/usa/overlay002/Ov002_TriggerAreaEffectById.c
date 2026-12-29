#include "../game/ov002_chain.h"
#include "../game/ov002_events.h"

int Ov002_TriggerAreaEffectById(int player, u32 cardId) {
    u32 packed = (((u32)player << 31) & 0x80000000u) | (0x400000u | (NO_EFFECT_SLOT << 16)) |
                 (cardId & 0xffffu);
    return Ov002_TryTriggerEffect(packed, 0, 0);
}
