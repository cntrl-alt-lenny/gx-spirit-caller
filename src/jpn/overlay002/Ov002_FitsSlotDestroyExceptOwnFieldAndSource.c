#include "../game/ov002_effect_steps.h"

int Ov002_FitsSlotDestroyExceptOwnFieldAndSource(Ov002Effect *effect, int player, int slot) {
    if (Ov002_IsOtherCardOutsideOwnFieldZone(effect, player, slot) == 0) {
        return 0;
    }
    return Ov002_CanEffectDestroySlot(effect, player, slot, 0) != 0;
}
