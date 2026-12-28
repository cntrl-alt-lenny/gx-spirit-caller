#include "../game/ov002_effect.h"
void Ov002_StoreListTargetCopy(Ov002Effect *self, unsigned int side, unsigned int slot, unsigned int card) {
    Ov002PackedTarget entry;
    entry.player = (u16)side;
    entry.slot = (u16)slot;
    entry.copy = (u16)card;
    entry.state = 0;
    {
        unsigned int index = self->unk7;
        self->unk7 = (u16)(self->unk7 + 1);
        self->packedTargets[index] = entry;
    }
}
