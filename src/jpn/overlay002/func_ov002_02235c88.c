#include "../game/ov002_duel.h"

typedef struct {
    u16 id;
    u16 flag : 1;
    u16 slot : 5;
    u16 rest2 : 10;
    u16 rest4 : 6;
    u16 value : 9;
    u16 top4 : 1;
} Obj;

/* This caller forwards r1, although the matched callee ignores it. */
extern int func_ov002_02212b74(Obj *self, int arg);
int func_ov002_02235c88(Obj *self, int unused) {
    int player=self->flag;
    int slot=self->slot;
    Ov002CardWord *key = &data_ov002_022cf08c.players[player&1].slots[slot].card;
    if (self->value != key->index*2+key->player) return 0;
    if (data_ov002_022cf08c.players[player&1].slots[slot].active==0) return 0;
    return func_ov002_02212b74(self, unused);
}
