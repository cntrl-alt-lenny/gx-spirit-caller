#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"

/* Requests a tribute of one slot's card. Returns 1 if the slot changed. */
int Ov002_TributeSlot(Ov002Effect *effect, int player, int slot) {
    int bit = slot + (player << 4);
    u32 mask = 1u << bit;
    return (Ov002_MoveSlotsByEffect(effect, mask, GRAVE, 0x1000) & mask) ? 1 : 0;
}
