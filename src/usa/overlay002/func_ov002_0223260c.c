#include "../game/ov002_duel.h"

struct Self {
    u16 id;
    u16 side:1;
    u16 slot:5;
    u16 pad2:10;
    u16 pad4:6;
    u16 number:9;
    u16 pad5:1;
    u16 f6;
};

extern int func_ov002_0220e4a4(struct Self *self);
extern void func_ov002_021d92f0(int a, int b, int c);
int func_ov002_0223260c(struct Self *self) {
    if (func_ov002_0220e4a4(self) != 0) {
        int side = self->side;
        int slot = self->slot;
        Ov002Slot *e = &data_ov002_022cf08c.players[side & 1].slots[slot];
        if (self->number != e->card.index * 2 + e->card.player) return 0;
        if (data_ov002_022cf08c.players[side & 1].slots[slot].active == 0) return 0;
        func_ov002_021d92f0(side, slot, -data_ov002_022cf08c.players[side & 1].slots[slot].counter);
    }
    return 0;
}
