#include "../game/ov002_effect_steps.h"

/* A defence position monster of the other player that the effect can target and affect. */
int Ov002_FitsSlotStopDefense(Ov002Effect *effect, int player, int slot) {
    if (slot >= MONSTER_SLOTS) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    if (DUEL.players[player & 1].slots[slot].card.id == 0) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, slot) == 0) {
        return 0;
    }
    if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
        return 0;
    }
    return DUEL.players[player & 1].slots[slot].battlePosition != 0;
}
