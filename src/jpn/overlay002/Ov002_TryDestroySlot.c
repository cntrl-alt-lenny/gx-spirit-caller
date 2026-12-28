#include "../game/ov002_effect_steps.h"

extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);

int Ov002_TryDestroySlot(Ov002Effect *effect, int player, int slot) {
    int mask;

    if (Ov002_CanEffectDestroySlot(effect, player, slot, 1) != 0) {
        mask = 1 << (slot + player * 16);
        return (Ov002_DestroySlots(effect, mask) & mask) != 0;
    }
    return 0;
}
