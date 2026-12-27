#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"

extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);

int Ov002_FindLastTurnDefender(int player) {
    Ov002Slot *slots = DUEL.players[player & 1].slots;
    int slot;
    for (slot = 0; slot <= 4; slot++) {
        if (slots[slot].card.id != 0) {
            if (Ov002_GetSlotEffectValue(player, slot, LAST_TURN) == 0) {
                return slot;
            }
        }
    }
    return -1;
}
