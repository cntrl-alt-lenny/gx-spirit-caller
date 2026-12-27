#include "../game/ov002_turn.h"

extern int Ov002_TryTriggerEffect(unsigned int trigger, unsigned int copy, int value);

int Ov002_TriggerGraveEffectByCopy(int player, u32 cardId, u32 copy) {
    u32 packed =
            (((u32)player << 31) & 0x80000000u) | (0x400000u | (GRAVE << 16)) | (cardId & 0xffffu);
    return Ov002_TryTriggerEffect(packed, copy & 0xffffu, 0);
}
