#include "../game/ov002_duel.h"

extern int data_ov002_022cd314[];

extern int func_ov002_021bc1a8(int a, int b);

int func_ov002_021bc47c(int side, int idx) {
    Ov002CardWord *s = &data_ov002_022cf08c.players[side & 1].slots[idx].card;
    if (s->id) return 0;
    if (data_ov002_022cf08c.flags & 1) {
        if (side == data_ov002_022cd314[0] && idx == data_ov002_022cd314[7]) {
            if (((Ov002CardWord *)((char *)data_ov002_022cd314 + 0xc4))->id) return 0;
        }
        if (side == data_ov002_022cd314[1] && idx == data_ov002_022cd314[8]) {
            if (((Ov002CardWord *)((char *)data_ov002_022cd314 + 0xd8))->id) return 0;
        }
    }
    return func_ov002_021bc1a8(side, idx) != 0;
}
