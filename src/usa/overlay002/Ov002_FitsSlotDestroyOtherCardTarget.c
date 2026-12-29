#include "../game/ov002_effect_steps.h"
#include "../game/ov002_target_slot.h"

/* A card on the field, other than the effect's own copy, that the effect can target and destroy. */
int Ov002_FitsSlotDestroyOtherCardTarget(Ov002Effect *effect, int player, int slot) {
    if (DUEL.players[player & 1].slots[slot].card.id == 0) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    if (COPY(DUEL.players[player & 1].slots[slot].card) == effect->copy) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    return Ov002_CanEffectDestroySlot(effect, player, slot, 1) != 0;
}
