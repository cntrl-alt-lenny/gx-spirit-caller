#include "../game/ov002_duel.h"

typedef struct { u16 f0; u16 side:1; u16 index:5; u16 rest:10; u16 pad:6; u16 value:9; u16 end:1; char gap[14]; u32 flags; } Self;

typedef struct { char pad[0x5a8]; int state; int counter; } State;
extern State data_ov002_022ce1a8;

extern void Ov002_RequestSendHandToGrave(int player, int count, int monstersOnly, int spellsOnly);
int Ov002_ResolveSendHandCardsBySideFlags(Self *self) {
    int side = data_ov002_022cf08c.turnPlayer ^ data_ov002_022ce1a8.counter;
    int active = (unsigned char)(self->flags >> (side * 8)) != 0;
    Ov002CardWord *slot = &data_ov002_022cf08c.players[self->side & 1].slots[self->index].card;
    if (self->value != slot->index * 2 + slot->player) return 0;
    if (data_ov002_022cf08c.players[self->side & 1].slots[self->index].active == 0) return 0;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        data_ov002_022ce1a8.counter = 0;
    case 0x7f:
        if (active && data_ov002_022cf08c.players[side & 1].handCount)
            Ov002_RequestSendHandToGrave(side, active, 0, 0);
        return 0x7e;
    case 0x7e:
        ++data_ov002_022ce1a8.counter;
        return data_ov002_022ce1a8.counter < 2 ? 0x7f : 0;
    default: return 0;
    }
}
