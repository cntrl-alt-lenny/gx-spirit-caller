#include "../game/ov002_chain.h"

extern u32 Ov002_MoveSlotsByEffect(Ov002Effect *arg, u32 mask, int kind, int flags);

/* Requests a move of one slot's card to the area `kind`, with flag 0x40000 if player and
 * otherPlayer differ. Returns 1 if the slot changed. */
int Ov002_MoveSlotByEffect(Ov002Effect *effect, int player, int slot, int otherPlayer, int kind) {
    int mask = 1 << (slot + player * 16);
    return (Ov002_MoveSlotsByEffect(effect, mask, kind, player != otherPlayer ? 0x40000 : 0)
            & mask) != 0;
}
