#include "../game/ov002_core.h"
#include "../game/ov002_slot_stats.h"

/* Ov002_GetSlotLevel: thunk — tail-call Ov002_ComputeSlotLevel with r2=0x0.
 *
 *     ldr ip, =
 *     mov r2, #0x0
 *     bx  ip
 */

int Ov002_GetSlotLevel(int player, int slot) {
    return Ov002_ComputeSlotLevel(player, slot, 0);
}
