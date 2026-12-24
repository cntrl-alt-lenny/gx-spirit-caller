/* Ov002_AiRepliesWithDDTrapHole: single-arg helper, gt-2 threshold bool.
 *
 * Orig (0x24, 9 ARM insns):
 *
 *     push  {r3, lr}
 *     ldrh  r0, [r0, #2]
 *     lsl   r0, r0, #31
 *     lsr   r0, r0, #31              ; bit0 extract
 *     bl    Ov002_CountMonsters
 *     cmp   r0, #2
 *     movgt r0, #1                   ; signed: result > 2 → 1
 *     movle r0, #0
 *     pop   {r3, pc}
 *
 * Bitfield recipe + gt-2 threshold bool (helper() > 2).
 */

struct F0228ac50_F2 {
    unsigned short bit0 : 1;
    unsigned short pad  : 5;
    unsigned short tag6 : 6;
    unsigned short rest : 4;
};

struct F0228ac50_Self {
    unsigned short f0;
    struct F0228ac50_F2 f2;
};

extern int Ov002_CountMonsters(int bit0);

int Ov002_AiRepliesWithDDTrapHole(struct F0228ac50_Self *self) {
    return Ov002_CountMonsters(self->f2.bit0) > 2;
}
