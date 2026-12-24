/* Ov002_ResolveLittleWinguard: self carries a bit0 player flag (b0) and a 5-bit
 * row index (bits 1-5). Look up the per-player slots table
 * of data_ov002_022cf08c, index by row,
 * and verify self's 9-bit field4 (self+4, bits 6-14) equals the slot's
 * packed card.index*2+card.player. Then verify the slot's active field
 * is nonzero. On success,
 * fire Ov002_TryChangePosition(self, b0, row, 0, 1) but always return 0. */
#include "../game/ov002_duel.h"

struct SelfRow {
    unsigned short f_0;
    unsigned short b0 : 1;
    unsigned short row : 5;
    unsigned short _pad2 : 10;
    unsigned short _pad3 : 6;
    unsigned short field4 : 9;
    unsigned short _pad4 : 1;
};

extern int Ov002_TryChangePosition(struct SelfRow *self, int player, int idx, int arg3, int arg4);

int Ov002_ResolveLittleWinguard(struct SelfRow *self) {
    int b0 = self->b0;
    int row = self->row;

    if (self->field4 != data_ov002_022cf08c.players[b0 & 1].slots[row].card.index * 2 + data_ov002_022cf08c.players[b0 & 1].slots[row].card.player) {
        return 0;
    }
    if (data_ov002_022cf08c.players[b0 & 1].slots[row].active == 0) {
        return 0;
    }
    Ov002_TryChangePosition(self, b0, row, 0, 1);
    return 0;
}
