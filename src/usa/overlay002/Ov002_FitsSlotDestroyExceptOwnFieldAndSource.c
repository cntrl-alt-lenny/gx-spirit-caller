#include "../game/ov002_effect_steps.h"

extern int Ov002_IsOtherCardOutsideOwnFieldZone(Ov002Effect *self, int player, int idx);

int Ov002_FitsSlotDestroyExceptOwnFieldAndSource(Ov002Effect *effect, int player, int slot) {
    if (Ov002_IsOtherCardOutsideOwnFieldZone(effect, player, slot) == 0) {
        return 0;
    }
    return Ov002_CanEffectDestroySlot(effect, player, slot, 0) != 0;
}
