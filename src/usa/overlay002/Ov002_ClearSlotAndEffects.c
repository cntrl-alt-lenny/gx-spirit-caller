#include "../game/ov002_duel.h"
/* Ov002_ClearSlotAndEffects: 2-call composition with constant arg
 * 0x14 to second call.
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r0
 *     bl    Ov002_ClearSlotEffectChain
 *     mov   r0, r4
 *     mov   r1, #0x14
 *     bl    Ov002_ClearDuelBytes
 *     ldmia sp!, {r4, pc}
 */

extern int Ov002_ClearSlotEffectChain(Ov002Slot *slot);
extern void Ov002_ClearDuelBytes(void *dst, int size);

void Ov002_ClearSlotAndEffects(void *p) {
    Ov002_ClearSlotEffectChain(p);
    Ov002_ClearDuelBytes(p, 0x14);
}
