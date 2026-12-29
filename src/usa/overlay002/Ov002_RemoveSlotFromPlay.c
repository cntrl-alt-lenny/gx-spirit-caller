#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"

/* Requests removal of one slot's card from play. Returns 1 if the slot changed. */
int Ov002_RemoveSlotFromPlay(Ov002Effect *effect, int player, int slot, int flags) {
    int bit = slot + (player << 4);
    u32 mask = 1u << bit;
    return (Ov002_MoveSlotsByEffect(effect, mask, REMOVED, flags) & mask) ? 1 : 0;
}
