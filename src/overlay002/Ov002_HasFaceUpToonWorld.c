/* Ov002_HasFaceUpToonWorld: helper-call + signed-bool (return 1 iff ≥ 0).
 *
 *     stmdb sp!, {r3, lr}
 *     ldr   r1, .L_021bbea8           ; 0x12be
 *     bl    Ov002_FindFaceUpSpellOrTrap
 *     cmp   r0, #0x0
 *     movge r0, #0x1
 *     movlt r0, #0x0
 *     ldmia sp!, {r3, pc}
 */

extern int Ov002_FindFaceUpSpellOrTrap(int player, int cardId);

int Ov002_HasFaceUpToonWorld(int arg) {
    return Ov002_FindFaceUpSpellOrTrap(arg, 0x12be) >= 0;
}
