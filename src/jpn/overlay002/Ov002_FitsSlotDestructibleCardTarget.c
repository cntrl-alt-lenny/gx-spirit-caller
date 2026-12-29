#include "../game/ov002_effect_steps.h"
#include "../game/ov002_target_slot.h"

/* A card that the effect can target, affect and destroy. */
int Ov002_FitsSlotDestructibleCardTarget(Ov002Effect *effect, int player, int slot) {
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    return Ov002_CanEffectDestroySlot(effect, player, slot, 1) != 0;
}
