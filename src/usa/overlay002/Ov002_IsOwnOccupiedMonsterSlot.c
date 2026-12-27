#include "../game/ov002_duel.h"

struct Ov002Self { u16 f0; u16 b0 : 1; };

int Ov002_IsOwnOccupiedMonsterSlot(struct Ov002Self *self, int player, int idx) {
    if (self->b0 != player)
        return 0;
    if (idx > 4)
        return 0;
    Ov002Slot *slot = &data_ov002_022cf08c.players[player & 1].slots[idx];
    return slot->card.id != 0;
}
