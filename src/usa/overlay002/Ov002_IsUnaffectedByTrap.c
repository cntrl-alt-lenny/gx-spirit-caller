/* Ov002_IsUnaffectedByTrap: clone of Ov002_IsUnaffectedBySpell with helper
 * Ov002_GetTrapImmunityMask.
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r2
 *     bl    Ov002_GetTrapImmunityMask
 *     add   r1, r4, #0x1
 *     and   r0, r1, r0
 *     cmp   r0, #0x0
 *     movgt r0, #0x1
 *     movle r0, #0x0
 *     ldmia sp!, {r4, pc}
 */

extern int Ov002_GetTrapImmunityMask(int player, int slot);

int Ov002_IsUnaffectedByTrap(int a, int b, int c) {
    return ((c + 1) & Ov002_GetTrapImmunityMask(a, b)) > 0;
}
