#include "../game/ov002_duel.h"

struct Self {
    u16 id;
    struct { u16 player:1; u16 index:5; u16 rest:10; } f2;
    struct { u16 a:2; u16 disabled:1; u16 b:3; u16 value:9; u16 c:1; } f4;
};

extern int func_ov002_021b4040(int arg0, int arg1, int arg2);
extern void func_ov002_021d58dc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
/* This caller supplies two arguments; the thunk overwrites r2. */
extern int func_ov002_021e0f5c();
extern void func_ov002_0226ae48(int arg0, int arg1, int arg2);
int func_ov002_0222418c(struct Self *self) {
    if (self->f4.disabled) return 0;
    if (self->f4.value != (data_ov002_022cf08c.players[self->f2.player & 1].slots[self->f2.index].card.index * 2 + data_ov002_022cf08c.players[self->f2.player & 1].slots[self->f2.index].card.player)) return 0;
    if (data_ov002_022cf08c.turnPlayer != self->f2.player) {
        int n = 4 - data_ov002_022cf08c.players[self->f2.player & 1].handCount;
        if (n != 0 && func_ov002_021e0f5c(self->f2.player, n) != 0)
            func_ov002_021d58dc(self->f2.player, self->f2.index, self->id, 0x11, (u16)n);
    } else {
        int n = func_ov002_021b4040(self->f2.player, self->f2.index, self->id);
        if (n > 0) func_ov002_0226ae48(self->f2.player, 0, n);
    }
    return 0;
}
