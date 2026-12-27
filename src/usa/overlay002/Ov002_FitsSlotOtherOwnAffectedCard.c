#include "../game/ov002_duel.h"

typedef struct {
    unsigned short f0;
    unsigned short flag0 : 1;
    unsigned short field : 5;
    unsigned short : 10;
    unsigned short : 6;
    unsigned short value : 9;
    unsigned short : 1;
} Card021c1e44;

extern int func_ov002_021c1d64(Card021c1e44 *a0, int a1, int a2);
int Ov002_FitsSlotOtherOwnAffectedCard(Card021c1e44 *self, int player, int slot) {

    int side;
    int off;
    if (self->flag0 != player) return 0;
    side = (player & 1) * 0x868;
    off = slot * 0x14;

    if (data_ov002_022cf08c.players[player & 1].slots[slot].card.id == 0) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[slot].card.index * 2 + data_ov002_022cf08c.players[player & 1].slots[slot].card.player == self->value) return 0;
    return func_ov002_021c1d64(self, player, slot) == 0;
}
