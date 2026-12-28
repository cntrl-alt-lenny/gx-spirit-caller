#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

/* A field slot as one word of the effect's targets. */
typedef struct { u16 side:1; u16 slot:4; u16 card:9; u16 kind:2; } Entry;

void Ov002_StoreFieldTargetCopy(Ov002Effect *effect, unsigned int side, unsigned int slot) {
    Entry entry;
    Ov002Player *table = &gOv002_Duel.players[side & 1];

    entry.side = (u16)side;
    entry.slot = (u16)slot;
    entry.card = (u16)(table->slots[slot].card.index * 2 + table->slots[slot].card.player);
    entry.kind = gOv002_Duel.records[entry.card].count;
    {
        unsigned int index = effect->unk7;
        effect->unk7 = (u16)(effect->unk7 + 1);
        ((Entry *)effect->targets)[index] = entry;
    }
}
