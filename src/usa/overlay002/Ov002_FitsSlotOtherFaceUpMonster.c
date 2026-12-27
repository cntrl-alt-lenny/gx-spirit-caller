#include "../game/ov002_duel.h"

struct Self { u16 f0; u16 f2; u16 low:6; u16 value:9; u16 high:1; };

int Ov002_FitsSlotOtherFaceUpMonster(struct Self *self, int player, int idx) {
    if (idx > 4) return 0;
    player &= 1;
    if (data_ov002_022cf08c.players[player].slots[idx].card.id == 0) return 0;
    if (data_ov002_022cf08c.players[player].slots[idx].active == 0) return 0;
    {
        return self->value != data_ov002_022cf08c.players[player].slots[idx].card.index * 2 + data_ov002_022cf08c.players[player].slots[idx].card.player;
    }
}
