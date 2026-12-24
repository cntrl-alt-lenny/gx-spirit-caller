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

struct Ov002Self;
extern int Ov002_TryChangePosition(struct Ov002Self *self, int player, int idx, int arg3, int arg4);

int func_ov002_02214bc8(struct SelfRow *self) {
    int b0 = self->b0;
    int row = self->row;

    if (self->field4 != data_ov002_022cf08c.players[b0 & 1].slots[row].card.index * 2 + data_ov002_022cf08c.players[b0 & 1].slots[row].card.player) {
        return 0;
    }
    if (data_ov002_022cf08c.players[b0 & 1].slots[row].active == 0) {
        return 0;
    }
    if (data_ov002_022cf08c.players[b0 & 1].slots[row].value == 0) {
        Ov002_TryChangePosition((struct Ov002Self *)self, b0, row, 0, 1);
    }
    return 0;
}
