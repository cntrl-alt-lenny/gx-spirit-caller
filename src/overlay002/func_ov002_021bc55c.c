#include "game/ov002_duel.h"

extern int data_ov002_022cd3f4[];

extern int func_ov002_021bc288(int a, int b);

int func_ov002_021bc55c(int side, int idx) {
    Ov002CardWord *s = &data_ov002_022cf16c.players[side & 1].slots[idx].card;
    if (s->id) return 0;
    if (data_ov002_022cf16c.flags & 1) {
        if (side == data_ov002_022cd3f4[0] && idx == data_ov002_022cd3f4[7]) {
            if (((Ov002CardWord *)((char *)data_ov002_022cd3f4 + 0xc4))->id) return 0;
        }
        if (side == data_ov002_022cd3f4[1] && idx == data_ov002_022cd3f4[8]) {
            if (((Ov002CardWord *)((char *)data_ov002_022cd3f4 + 0xd8))->id) return 0;
        }
    }
    return func_ov002_021bc288(side, idx) != 0;
}
