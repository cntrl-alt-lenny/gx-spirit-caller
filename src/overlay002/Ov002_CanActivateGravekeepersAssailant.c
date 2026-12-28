/* Ov002_CanActivateGravekeepersAssailant: helper-call + bool.
 *
 *     stmdb sp!, {r3, lr}
 *     ldr   r0, .L_022055f8           ; 0x159d
 *     bl    Ov002_CountFaceUpCards
 *     cmp   r0, #0x0
 *     movne r0, #0x1
 *     moveq r0, #0x0
 *     ldmia sp!, {r3, pc}
 */

extern int Ov002_CountFaceUpCards(int cardId);

int Ov002_CanActivateGravekeepersAssailant(void) {
    return Ov002_CountFaceUpCards(0x159d) != 0;
}
