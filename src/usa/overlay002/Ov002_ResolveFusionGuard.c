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

extern unsigned int Ov002_Random(unsigned int upperBound);
extern void func_ov002_021d8814(int player, int area, int copy);
extern void func_ov002_021e15b4(int player, int id, int all, int flag);
int Ov002_ResolveFusionGuard(struct Obj *self, struct Obj *other) {
    int n;
    Ov002CardWord *w;
    if (data_ov002_022cf08c.players[self->player & 1].extraCount == 0) return 0;
    other->bit1 = 1;
    other->bit2 = other->bit1;
    other->bit3 = other->bit2;
    w = &data_ov002_022cf08c.players[other->player & 1].slots[other->index].card;
    if (w->player + (w->index << 1) == other->value)
        func_ov002_021d8814(other->player, other->index, other->value);
    n = Ov002_Random(data_ov002_022cf08c.players[self->player & 1].extraCount);
    w = &data_ov002_022cf08c.players[self->player & 1].extra[n];
    func_ov002_021e15b4(self->player, w->id, 0, 0);
    return 0;
}
