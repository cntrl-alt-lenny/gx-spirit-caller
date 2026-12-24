#include "../game/ov002_duel.h"

struct node { u16 id; u16 player:1; u16 slot:5; u16 unused:10; u16 a:2; u16 flag:1; u16 marked:1; u16 b:2; u16 value:9; u16 c:1; };

extern int func_ov002_0223de48(void *, int, int *);
extern u16 func_ov002_0223dda4(struct node *arg0, int arg1);
extern int func_ov002_02257564(int arg0, int arg1, int arg2);
extern void func_ov002_021d5c58();
int func_ov002_02223030(struct node *self) {
    int packed;
    Ov002Slot *e = data_ov002_022cf08c.players[self->player & 1].slots;
    if (self->value != e[self->slot].card.index * 2 + e[self->slot].card.player) return 0;
    if (self->flag) { self->marked = 1; return 0; }
    if (func_ov002_0223de48(self, 0, 0)) {
        packed = func_ov002_0223dda4(self, 0);
        int a = packed & 0xff;
        int b = ((u16)packed >> 8) & 0xff;
        if (func_ov002_02257564((int)self, a, b)) {
            func_ov002_021d5c58(self->player, (u16)((u8)self->player | ((u8)self->slot << 8)), packed & 0xffff);
            return 0;
        }
    }
    self->marked = 1;
    return 0;
}
