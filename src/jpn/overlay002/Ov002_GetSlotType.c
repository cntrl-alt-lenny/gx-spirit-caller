#include "../game/ov002_slot_stats.h"

/* Ov002_GetSlotType: thunk — tail-call Ov002_GetSlotTypeExceptSerial with r2=~0x0.
 *
 *     ldr ip, =
 *     mvn r2, #0x0
 *     bx  ip
 */

int Ov002_GetSlotType(int player, int slot) {
    return Ov002_GetSlotTypeExceptSerial(player, slot, ~0x0);
}
