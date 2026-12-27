/* stmdb sp!, {r3, lr}
 *     cmp   r2, #0x5
 *     movge r0, #0x0
 *     ldmgeia sp!, {r3, pc}
 *     bl    Ov002_IsAlternateEffectTarget
 *     ldmia sp!, {r3, pc}
 */

extern int Ov002_IsAlternateEffectTarget(int a, int player, int idx);

int Ov002_FitsAlternateMonsterTarget(int a, int b, int c) {
    if (c >= 5) return 0;
    return Ov002_IsAlternateEffectTarget(a, b, c);
}
