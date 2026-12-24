#include "../game/ov002_duel.h"

struct Self {
    u16 id;
    u16 side:1, slot:5, rest:10;
    u16 pad:6, value:9, tail:1;
};

extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern int Ov002_DestroySlotByCardId(int arg0, int arg1, int arg2, int arg3);
extern void Ov002_QueueSetFieldSpell(int arg0);
int func_ov002_0220e898(struct Self *self, int unused1) {
    int side, slot;
    Ov002Player *base = &data_ov002_022cf08c.players[self->side & 1];
    int other = 1 - self->side;
    unsigned int id = data_ov002_022cf08c.players[other & 1].slots[10].card.id;
    Ov002CardWord *p = &base->slots[self->slot].card;
    if (self->value != p->index * 2 + p->player) return 0;
    if (id && data_ov002_022cf08c.players[other & 1].slots[10].active) {
        Ov002_DestroySlotByCardId(other, 10, 0, 0);
    }
    for (side = 0; side < 2; side++) {
        for (slot = 0; slot <= 4; slot++) {
            if (data_ov002_022cf08c.players[side & 1].slots[slot].card.id && data_ov002_022cf08c.players[side & 1].slots[slot].active) {
                unsigned char a = self->side;
                unsigned char c = self->slot;
                Ov002_QueueAddSlotEffect(side, slot, (u16)(a | (c << 8)), 9, 0);
            }
        }
    }
    if (self->id != id) Ov002_QueueSetFieldSpell(self->id);
    return 0;
}
