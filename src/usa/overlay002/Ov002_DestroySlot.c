#include "../game/ov002_chain.h"

extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);

/* Tries to destroy the card in one slot. Returns 1 if the slot is in the mask of changed slots. */
int Ov002_DestroySlot(Ov002Effect *effect, int player, int slot) {
    int mask = 1 << (slot + player * 16);
    return (Ov002_DestroySlots(effect, mask) & mask) != 0;
}
