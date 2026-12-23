#include "../game/ov002_duel.h"

struct Obj1074c {
    u16 id;
    u16 a:1;
    u16 index:5;
    u16 rest:10;
    u16 low:6;
    u16 value:9;
    u16 high:1;
};

extern int func_ov002_0221065c(struct Obj1074c *self, int unused1);
int func_ov002_02237d10(struct Obj1074c *self, int arg)
{
    Ov002CardWord *entry = &data_ov002_022cf08c.players[self->a & 1].slots[self->index].card;
    if (self->value != entry->index * 2 + entry->player) return 0;
    if (data_ov002_022cf08c.players[self->a & 1].slots[self->index].active == 0) return 0;
    return func_ov002_0221065c(self, arg);
}
