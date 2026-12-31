#include "../game/ov002_duel.h"
#include "../game/ov002_slot_stats.h"

#include "../game/ov002_effect.h"

int Ov002_IsOwnOccupiedMonsterSlot(Ov002Effect *self, int player, int idx) {
    if (self->player != player) {
        return 0;
    }
    if (idx > 4) {
        return 0;
    }
    Ov002Slot *slot = &gOv002_Duel.players[player & 1].slots[idx];
    return slot->card.id != 0;
}
