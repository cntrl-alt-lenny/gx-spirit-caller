#include "../game/ov002_duel.h"

struct Func021ff320F2 {
    unsigned short bit0 : 1;
    unsigned short field5 : 5;
    unsigned short rest : 10;
};
struct Func021ff320Self {
    unsigned short pad0;
    struct Func021ff320F2 f2;
    unsigned short pad4 : 6;
    unsigned short value : 9;
    unsigned short rest4 : 1;
};

extern int func_ov002_021b3f74(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_021ff230(struct Func021ff320Self *self, int unused1);
int func_ov002_0220727c(struct Func021ff320Self *self, int arg) {
    Ov002CardWord *entry = &data_ov002_022cf08c.players[self->f2.bit0 & 1].slots[self->f2.field5].card;
    if (self->value != entry->index * 2 + entry->player) return 0;
    if (func_ov002_021b3f74(self->f2.bit0, self->f2.field5, 0x16cb, 2) != 0) return 0;
    if (((data_ov002_022cf08c.players[self->f2.bit0 & 1].slots[self->f2.field5].flags >> 23) & 1)) return 0;
    return func_ov002_021ff230(self, arg);
}
