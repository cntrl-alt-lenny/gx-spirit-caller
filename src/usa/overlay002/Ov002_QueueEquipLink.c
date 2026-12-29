#include "../game/ov002_queue.h"

/* Ov002_QueueEquipLink: thunk — tail-call Ov002_QueueLinkSlots with r3=0xa.
 *
 *     ldr ip, =
 *     mov r3, #0xa
 *     bx  ip
 */

/* The u16 parameters in the definition add narrowing instructions here. */
extern void Ov002_QueueLinkSlots(int player, int packedSource, int packedTarget, int kind);

void Ov002_QueueEquipLink(int player, int packedSource, int packedTarget) {
    Ov002_QueueLinkSlots(player, packedSource, packedTarget, 0xa);
}
