#include "../game/ov002_effect_steps.h"
#include "../game/ov002_target_slot.h"

/* Any opposing card on the field that can be targeted and is not immune to the effect. */
int Ov002_FitsSlotOpposingCardTarget(Ov002Effect *effect, int player, int slot) {
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    return Ov002_IsSlotUnaffectedByEffect(effect, player, slot) == 0;
}
