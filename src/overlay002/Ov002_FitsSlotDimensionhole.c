#include "game/ov002_duel.h"
#include "game/ov002_effect.h"

/* A monster of the player that the effect may target and that is not immune to it. */
int Ov002_FitsSlotDimensionhole(Ov002Effect *effect, int player, int slot) {
    Ov002Slot *target = &gOv002_Duel.players[player & 1].slots[slot];
    int id = target->card.id;
    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    if (player != effect->player) {
        return 0;
    }
    if (slot >= 5) {
        return 0;
    }
    return id != 0;
}
