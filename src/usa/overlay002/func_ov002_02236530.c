#include "../game/ov002_duel.h"

struct State { char pad[0x5a8]; int state; int count; };
struct Arg { unsigned short a; unsigned short side:1; unsigned short rest:15; };
extern struct State data_ov002_022ce1a8;

extern void func_ov002_021d7b2c(void *a, void *b, void *c);
extern int func_ov002_021ca4dc(int arg0);
extern int func_ov002_021df728(void *self, int side, int val);
int func_ov002_02236530(struct Arg *self) {
    unsigned int idx;
    Ov002CardWord *row;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        data_ov002_022ce1a8.count = 0;
    case 0x7f:
        idx = self->side;
        if (data_ov002_022cf08c.players[idx & 1].handCount != 0) {
            func_ov002_021d7b2c((void *)idx, data_ov002_022cf08c.players[idx & 1].hand, 0);
            row = data_ov002_022cf08c.players[self->side & 1].hand;
            if (func_ov002_021ca4dc(row->index * 2 + row->player) != 0) {
                data_ov002_022ce1a8.count++;
            }
            return 0x7f;
        }
        return 0x7e;
    case 0x7e:
        func_ov002_021df728(self, 1 - self->side, data_ov002_022ce1a8.count * 200);
        return 0;
    }
    return 0;
}
