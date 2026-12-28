#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

/* A monster of the other player that can be targeted, except the attacking one. */
int Ov002_FitsSlotAncientLamp(Ov002Effect *effect, int player, int slot) {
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
    if (BATTLE.player == player && BATTLE.slot == slot) {
        return 0;
    }
    return 1;
}
