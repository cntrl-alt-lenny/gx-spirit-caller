#include "../game/ov002_duel.h"

struct Self {
    u16 id;
    u16 side:1, slot:5, rest:10;
    u16 pad:2, blocked:1, pad2:3, value:9, pad3:1;
};

extern int func_ov002_021c8860(int player, int slot);
extern void func_ov002_021d58dc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void func_ov002_021e2ca4(int arg0, int arg1, int arg2, int arg3);
int func_ov002_0221137c(struct Self *self) {
    int side, slot;
    Ov002CardWord *p;
    if (self->blocked) return 0;
    p = &data_ov002_022cf08c.players[self->side & 1].slots[self->slot].card;
    if (self->value != p->index * 2 + p->player) return 0;
    if (data_ov002_022cf08c.players[self->side & 1].slots[self->slot].active == 0) return 0;
    func_ov002_021e2ca4(self->side, self->slot, 5, 1);
    for (side = 0; side < 2; side++) {
        for (slot = 0; slot < 5; slot++) {
            if (data_ov002_022cf08c.players[side & 1].slots[slot].card.id && data_ov002_022cf08c.players[side & 1].slots[slot].active != 0 &&
                func_ov002_021c8860(side, slot) == 2) {
                unsigned char a = self->side;
                unsigned char b = self->slot;
                func_ov002_021d58dc(side, slot, (u16)(a | (b << 8)), 7, 0);
            }
        }
    }
    return 0;
}
