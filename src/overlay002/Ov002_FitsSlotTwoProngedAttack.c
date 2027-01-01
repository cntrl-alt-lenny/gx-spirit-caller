#include "game/ov002_effect_steps.h"

/* A monster of either side that the effect may target and can destroy. */
int Ov002_FitsSlotTwoProngedAttack(Ov002Effect *effect, int player, int slot) {
    Ov002Slot *target;
    if (slot >= 5) {
        return 0;
    }
    target = &gOv002_Duel.players[player & 1].slots[slot];
    if (target->card.id == 0) {
        return 0;
    }
    if (Ov002_CanEffectDestroySlot(effect, player, slot, 1) == 0) {
        return 0;
    }
    return Ov002_CanTargetSlot(effect, player, slot) != 0;
}
