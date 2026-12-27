#include "../game/ov002_duel.h"

typedef struct { u16 side:1; u16 slot:4; u16 card:9; u16 kind:2; } Entry;
struct Self { char pad[6]; u16 low:8; u16 count:8; Entry entries[1]; };

void Ov002_StoreFieldTargetCopy(struct Self *self, unsigned int side, unsigned int slot) {
    Entry entry;
    Ov002Player *table = &data_ov002_022cf08c.players[side & 1];

    entry.side = (u16)side;
    entry.slot = (u16)slot;
    entry.card = (u16)(table->slots[slot].card.index * 2 + table->slots[slot].card.player);
    entry.kind = data_ov002_022cf08c.records[entry.card].count;
    {
        unsigned int index = self->count;
        self->count = (u16)(self->count + 1);
        self->entries[index] = entry;
    }
}
