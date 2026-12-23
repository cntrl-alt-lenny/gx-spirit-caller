#include "../game/ov002_duel.h"

typedef struct { u16 f0; u16 side:1; u16 index:5; u16 rest:10; u16 pad:6; u16 value:9; u16 tail:1; } Unit;

extern void func_ov002_021d90f0(int a, int b, int c);
int func_ov002_02227b5c(Unit *self) {
    int a = self->side;
    int b = self->index;
    Ov002CardWord *p = &data_ov002_022cf08c.players[a & 1].slots[b].card;
    if (self->value != p->index * 2 + p->player) return 0;
    if (data_ov002_022cf08c.players[a & 1].slots[b].active == 0) return 0;
    func_ov002_021d90f0(a, b, 1);
    return 0;
}
