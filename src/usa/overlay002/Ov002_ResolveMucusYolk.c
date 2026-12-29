#include "../game/ov002_battle.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"

extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter,
        unsigned short value);

int Ov002_ResolveMucusYolk(Ov002Effect *self) {
    int side = self->player;
    int offset = PLAYER_OFFSET(side);
    int slotOffset = SLOT_OFFSET(self->slot);
    Ov002Player *row = (Ov002Player *)((char *)&DUEL + offset);
    Ov002CardWord *card = (Ov002CardWord *)((char *)row->slots + slotOffset);

    if (self->copy != card->player + (card->index << 1)) {
        return 0;
    }
    /* Keep the byte offset for faceUp to match the indexed load. */
    if (*(u16 *)(gOv002_Duel_SlotActive + offset + slotOffset) != 0) {
        Ov002_QueueAddSlotEffect(side, self->slot, self->id,
                (u16)(((unsigned char)((TURN.turnPlayer == side) + 1) << 4) | 2), 0);
    }
    return 0;
}
