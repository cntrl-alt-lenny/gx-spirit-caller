/* stmdb sp!, {r3, lr}
 *     cmp   r2, #0x5
 *     movge r0, #0x0
 *     ldmgeia sp!, {r3, pc}
 *     bl    Ov002_IsAlternateEffectTarget
 *     ldmia sp!, {r3, pc}
 */

#include "../game/ov002_effect.h"

extern int Ov002_IsAlternateEffectTarget(Ov002Effect *effect, int player, int slot);

int Ov002_FitsAlternateMonsterTarget(Ov002Effect *effect, int b, int c) {
    if (c >= 5) return 0;
    return Ov002_IsAlternateEffectTarget(effect, b, c);
}
