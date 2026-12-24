/* Ov002_CanActivateSkullDescoveryKnight: helper-call + bool-inverse.
 *
 *     stmdb sp!, {r3, lr}
 *     ldr   r0, .L_022083b0           ; 0x13f2
 *     bl    Ov002_CountActiveCards
 *     cmp   r0, #0x0
 *     moveq r0, #0x1
 *     movne r0, #0x0
 *     ldmia sp!, {r3, pc}
 */

extern int Ov002_CountActiveCards(int magic);

int Ov002_CanActivateSkullDescoveryKnight(void) {
    return Ov002_CountActiveCards(0x13f2) == 0;
}
