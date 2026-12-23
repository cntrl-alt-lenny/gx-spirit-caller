#include "../game/ov002_duel.h"

struct Arg {
    u16 pad0;
    u16 side : 1;
    u16 idx : 5;
    u16 rest : 10;
    u16 pad4 : 6;
    u16 key : 9;
    u16 pad4b : 1;
};

extern char data_ov002_022ce1a8[];
extern int func_ov002_021b3dec(int a, int b, int c);
extern void func_ov002_021e267c(int a, int b, int c, int d);
extern int func_ov002_02211208(struct Arg *a, int b);

int func_ov002_02221c5c(struct Arg *a, int b) {
    int side = a->side;
    int idx = a->idx;
    int key = a->key;
    Ov002CardWord *row = &data_ov002_022cf08c.players[side & 1].slots[idx].card;

    if (key != row->index * 2 + row->player) {
        return 0;
    }
    if (data_ov002_022cf08c.players[side & 1].slots[idx].active == 0) {
        return 0;
    }
    if (*(int *)(data_ov002_022ce1a8 + 0x5a8) == 0x80) {
        if (func_ov002_021b3dec(side, 0xb, 0x14c4) != 0) {
            return 0;
        }
        func_ov002_021e267c(a->side, 0x14c4, 1, 0);
    }
    return func_ov002_02211208(a, b);
}
