#include "game/ov002_battle.h"
#include "game/ov002_turn.h"
#include "game/ov002_chain.h"

extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter,
        unsigned short value);

int Ov002_ResolveMucusYolk(Ov002Effect *self) {
    int side = self->player;
    int slot = self->slot;

    if (self->copy != SLOT(side, slot).card.player + (SLOT(side, slot).card.index << 1)) {
        return 0;
    }
    if (SLOT(side, slot).faceUp != 0) {
        Ov002_QueueAddSlotEffect(side, self->slot, self->id,
                (u16)(((unsigned char)((TURN.turnPlayer == side) + 1) << 4) | 2), 0);
    }
    return 0;
}
