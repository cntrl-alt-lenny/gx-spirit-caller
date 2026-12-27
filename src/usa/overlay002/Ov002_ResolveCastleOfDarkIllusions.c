#include "../game/ov002_duel.h"

struct Self {
    u16 id;
    u16 side:1, slot:5, rest:10;
    u16 pad:2, blocked:1, pad2:3, value:9, pad3:1;
};

extern int Ov002_GetSlotType(int player, int slot);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
int Ov002_ResolveCastleOfDarkIllusions(struct Self *self) {
    int side, slot;
    Ov002CardWord *p;
    if (self->blocked) return 0;
    p = &data_ov002_022cf08c.players[self->side & 1].slots[self->slot].card;
    if (self->value != p->index * 2 + p->player) return 0;
    if (data_ov002_022cf08c.players[self->side & 1].slots[self->slot].active == 0) return 0;
    Ov002_QueueSetSlotFlag(self->side, self->slot, 5, 1);
    for (side = 0; side < 2; side++) {
        for (slot = 0; slot < 5; slot++) {
            if (data_ov002_022cf08c.players[side & 1].slots[slot].card.id && data_ov002_022cf08c.players[side & 1].slots[slot].active != 0 &&
                Ov002_GetSlotType(side, slot) == 2) {
                unsigned char a = self->side;
                unsigned char b = self->slot;
                Ov002_QueueAddSlotEffect(side, slot, (u16)(a | (b << 8)), 7, 0);
            }
        }
    }
    return 0;
}
