#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"

extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);

int Ov002_FindLastTurnAttacker(int player) {
    int slot;
    Ov002Slot *cursor = DUEL.players[player & 1].slots;
    for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++, cursor++) {
        u32 cardId = cursor->card.id;
        if (cardId != 0) {
            if (Ov002_GetSlotEffectValue(player, slot, LAST_TURN) == 1) {
                return slot;
            }
        }
    }
    return -1;
}
