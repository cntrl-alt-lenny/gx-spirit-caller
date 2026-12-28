#include "../game/ov002_chain.h"

extern u32 Ov002_MoveSlotsByEffect(Ov002Effect *arg, u32 mask, int kind, int flags);

/* Like Ov002_ReturnSlotToDeck, with flag 0x800000. */
int Ov002_ReturnSlotToDeckBottom(Ov002Effect *effect, int player, int slot) {
    int bit = slot + (player << 4);
    u32 mask = 1u << bit;
    return (Ov002_MoveSlotsByEffect(effect, mask, DECK, 0x800000) & mask) ? 1 : 0;
}
