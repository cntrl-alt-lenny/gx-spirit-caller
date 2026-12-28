#include "../game/ov002_chain.h"

extern u32 Ov002_MoveSlotsByEffect(Ov002Effect *arg, u32 mask, int kind, int flags);

/* Requests removal of one slot's card from play. Returns 1 if the slot changed. */
int Ov002_RemoveSlotFromPlay(Ov002Effect *effect, int player, int slot, int flags) {
    int bit = slot + (player << 4);
    u32 mask = 1u << bit;
    return (Ov002_MoveSlotsByEffect(effect, mask, REMOVED, flags) & mask) ? 1 : 0;
}
