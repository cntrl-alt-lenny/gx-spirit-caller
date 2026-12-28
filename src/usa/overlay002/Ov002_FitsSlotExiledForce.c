#include "../game/ov002_effect_steps.h"

/* A monster, other than the source copy, that the effect may target. */
int Ov002_FitsSlotExiledForce(Ov002Effect *effect, int player, int slot) {
    if (slot > LAST_MONSTER_SLOT) {
        return 0;
    }
    if (DUEL.players[player & 1].slots[slot].card.id == 0) {
        return 0;
    }
    if (COPY(DUEL.players[player & 1].slots[slot].card) == effect->copy) {
        return 0;
    }
    return Ov002_CanTargetSlot(effect, player, slot) != 0;
}
