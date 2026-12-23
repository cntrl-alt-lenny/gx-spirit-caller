#include "../game/ov002_duel.h"

struct Obj {
    u16 pad;
    u16 player:1;
    u16 index:5;
    u16 :10;
    u16 bit0:1;
    u16 bit1:1;
    u16 bit2:1;
    u16 bit3:1;
    u16 :2;
    u16 value:9;
    u16 :1;
};

extern void func_ov002_021d8814(int player, int idx, int value);
/* The original caller sets only r0 and r1; r2 is overwritten by this thunk. */
extern int func_ov002_021e0f5c();
/* The original does not supply the unused argument to either hub. */
extern void func_ov002_021e2a4c();
extern void func_ov002_021e2b6c();
int func_ov002_0223ae58(struct Obj *self, struct Obj *other) {
    int n;
    Ov002CardWord *w;
    other->bit1 = 1;
    other->bit2 = other->bit1;
    other->bit3 = other->bit2;
    w = &data_ov002_022cf08c.players[other->player & 1].slots[other->index].card;
    if (w->player + (w->index << 1) == other->value)
        func_ov002_021d8814(other->player, other->index, other->value);
    func_ov002_021e2a4c();
    for (n = 0; n < 2; n++)
        func_ov002_021e0f5c(data_ov002_022cf08c.turnPlayer ^ n, 1);
    func_ov002_021e2b6c();
    return 0;
}
