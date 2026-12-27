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

extern int Ov002_CanActivateEffect(void *effect, void *context);
/* The original passes q as a second argument; the current C definition ignores it. */
extern int Ov002_ResolveDrawCards(struct Obj1074c *effect, void *q);
int Ov002_ResolveDrawAfterActivationRecheck(struct Obj1074c *self, void *q)
{
    Ov002CardWord *entry = &data_ov002_022cf08c.players[self->a & 1].slots[self->index].card;
    if (self->value != entry->index * 2 + entry->player) return 0;
    if (data_ov002_022cf08c.players[self->a & 1].slots[self->index].active == 0) return 0;
    if (Ov002_CanActivateEffect(self, q) == 0) return 0;
    return Ov002_ResolveDrawCards(self, q);
}
