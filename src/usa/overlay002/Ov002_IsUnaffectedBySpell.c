/* Ov002_IsUnaffectedBySpell: helper-call + masked-bool. Returns 1 iff
 * `(arg2 + 1) & helper(arg0, arg1)` is > 0 (signed).
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r2
 *     bl    Ov002_GetSpellImmunityMask
 *     add   r1, r4, #0x1
 *     and   r0, r1, r0
 *     cmp   r0, #0x0
 *     movgt r0, #0x1
 *     movle r0, #0x0
 *     ldmia sp!, {r4, pc}
 */

extern int Ov002_GetSpellImmunityMask(int player, int slot);

int Ov002_IsUnaffectedBySpell(int a, int b, int c) {
    return ((c + 1) & Ov002_GetSpellImmunityMask(a, b)) > 0;
}
