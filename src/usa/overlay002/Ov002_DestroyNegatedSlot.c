#include "../game/ov002_chain.h"

extern u32 Ov002_MoveSlotsByEffect(Ov002Effect *arg, u32 mask, int kind, int flags);

/* Requests destruction of the card in a slot, with flag 8 besides. Returns 1 if the slot changed,
 * 0 at once for a slot above 10. */
int Ov002_DestroyNegatedSlot(Ov002Effect *effect, int player, int slot) {
    int mask = 1 << (slot + player * 16);
    if (slot > FIELD_SLOT) return 0;
    return (Ov002_MoveSlotsByEffect(effect, mask, GRAVE, 10) & mask) != 0;
}
