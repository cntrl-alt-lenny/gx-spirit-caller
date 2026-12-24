/* Ov002_CanActivateDestinyBoard: single-arg helper, signed-ge bool.
 *
 * Orig (0x24, 9 ARM insns):
 *
 *     push  {r3, lr}
 *     ldrh  r0, [r0, #2]
 *     lsl   r0, r0, #31
 *     lsr   r0, r0, #31              ; bit0 extract
 *     bl    Ov002_FindFreeSpellZone
 *     cmp   r0, #0
 *     movge r0, #1                   ; signed: result >= 0 → 1
 *     movlt r0, #0
 *     pop   {r3, pc}
 *
 * Bitfield recipe + signed-ge bool (helper() >= 0).
 */

struct F02203840_F2 {
    unsigned short bit0 : 1;
    unsigned short pad  : 5;
    unsigned short tag6 : 6;
    unsigned short rest : 4;
};

struct F02203840_Self {
    unsigned short f0;
    struct F02203840_F2 f2;
};

extern int Ov002_FindFreeSpellZone(unsigned int bit0);

int Ov002_CanActivateDestinyBoard(struct F02203840_Self *self) {
    return Ov002_FindFreeSpellZone(self->f2.bit0) >= 0;
}
