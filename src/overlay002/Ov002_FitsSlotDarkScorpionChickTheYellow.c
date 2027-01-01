#include "game/ov002_effect_steps.h"

/* Any card on the field that the effect may target and that is not immune to it. */
int Ov002_FitsSlotDarkScorpionChickTheYellow(Ov002Effect *effect, int player, int slot) {
    Ov002Slot *target = &gOv002_Duel.players[player & 1].slots[slot];
    if (target->card.id == 0) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    return Ov002_IsSlotUnaffectedByEffect(effect, player, slot) == 0;
}
