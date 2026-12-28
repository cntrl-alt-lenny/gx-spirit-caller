#include "../game/ov002_chain.h"

extern u32 Ov002_MoveSlotsByEffect(Ov002Effect *arg, u32 mask, int kind, int flags);

/* Requests a move of one slot's card to the Graveyard. Returns 1 if the slot changed. */
int Ov002_SendSlotToGrave(Ov002Effect *effect, int player, int slot) {
    int bit = slot + (player << 4);
    u32 mask = 1u << bit;
    return (Ov002_MoveSlotsByEffect(effect, mask, GRAVE, 0) & mask) ? 1 : 0;
}
