#include "../game/ov002_duel.h"

typedef struct { u16 f0; u16 b0 : 1; } Self022927d0;

int func_ov002_022926c0(Self022927d0 *self, int unused1) {
    Ov002Player *row = &data_ov002_022cf08c.players[self->b0 & 1];
    int flag = 0;
    if (row->slots[10].card.id != 0) {
        if (data_ov002_022cf08c.players[self->b0 & 1].slots[10].active != 0)
            flag = 1;
    }
    return flag == 0;
}
