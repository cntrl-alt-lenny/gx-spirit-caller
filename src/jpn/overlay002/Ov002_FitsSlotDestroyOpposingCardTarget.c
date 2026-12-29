#include "../game/ov002_effect_steps.h"
#include "../game/ov002_target_slot.h"

int Ov002_FitsSlotDestroyOpposingCardTarget(Ov002Effect *effect, int player, int targetSlot) {
    Ov002CardWord *slot = &SLOT(player, targetSlot).card;

    if (slot->id == 0) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, targetSlot) == 0) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, targetSlot) != 0) {
        return 0;
    }
    return (Ov002_CanEffectDestroySlot(effect, player, targetSlot, 1) != 0) ? 1 : 0;
}
