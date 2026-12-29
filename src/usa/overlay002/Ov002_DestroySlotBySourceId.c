#include "../game/ov002_leave_field.h"

/* Destroys one slot through Ov002_DestroySlotsBySourceCardId and tells whether it went. The destroying
 * card is sourceCardId, on the slot's own side or, with opposing set, on the other one. */
int Ov002_DestroySlotBySourceId(int player, int slot, int opposing, int sourceCardId) {
    int bit = 1 << (slot + player * 16);
    return (Ov002_DestroySlotsBySourceCardId(player ^ opposing, sourceCardId, bit) & bit) != 0;
}
