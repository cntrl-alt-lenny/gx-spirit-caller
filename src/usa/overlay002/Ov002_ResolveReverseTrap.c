#include "../game/ov002_effect.h"

/* Ov002_ResolveReverseTrap: 4-clone family. Reads halfword at arg0+0, calls
 * helper with (0, v, 1, 0), returns 0.
 *
 *     stmdb sp!, {r3, lr}
 *     ldrh r1, [r0, #0x0]
 *     mov  r0, #0x0
 *     mov  r3, r0
 *     mov  r2, #0x1
 *     bl   Ov002_AddPlayerEffect
 *     mov  r0, #0x0
 *     ldmia sp!, {r3, pc}
 */

extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov002_ResolveReverseTrap(Ov002Effect *p) {
    Ov002_AddPlayerEffect(0, p->id, 1, 0);
    return 0;
}
