#include "../game/ov002_duel.h"

typedef struct {
    u16 id;
    u16 side:1;
    u16 slot:5;
    u16 kind:6;
    u16 rest:4;
    u16 pad4:6;
    u16 value:9;
    u16 rest4:1;
} Self;
struct Obj1074c;

extern int Ov002_DestroySlotByCardId(int arg0, int arg1, int arg2, int arg3);
extern int Ov002_ResolveDrawCards(struct Obj1074c *effect, int unused1);
int Ov002_ResolveDestroySelfOrDraw(Self *self, int arg) {
    Ov002Slot *entry;
    if (self->kind == 5) {
        entry = data_ov002_022cf08c.players[self->side & 1].slots;
        if (self->value != entry[self->slot].card.index * 2 + entry[self->slot].card.player)
            return 0;
        Ov002_DestroySlotByCardId(self->side, self->slot, 0, 0);
        return 0;
    }
    return Ov002_ResolveDrawCards((struct Obj1074c *)self, arg);
}
