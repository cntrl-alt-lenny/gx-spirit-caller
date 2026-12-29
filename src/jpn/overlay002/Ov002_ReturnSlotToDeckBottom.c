#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"

/* Like Ov002_ReturnSlotToDeck, with flag 0x800000. */
int Ov002_ReturnSlotToDeckBottom(Ov002Effect *effect, int player, int slot) {
    int bit = slot + (player << 4);
    u32 mask = 1u << bit;
    return (Ov002_MoveSlotsByEffect(effect, mask, DECK, 0x800000) & mask) ? 1 : 0;
}
