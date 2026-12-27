/* Ov002_CanActivatePotOfGenerosity: two-arg helper, ge-2 bool.
 *
 * Orig (0x24, 9 ARM insns):
 *
 *     push  {r3, lr}
 *     ldrh  r1, [r0, #2]              ; r1 = raw, r0 = self preserved
 *     lsl   r1, r1, #31
 *     lsr   r1, r1, #31              ; r1 = bit0
 *     bl    Ov002_CountHandExceptSource       ; helper(self, bit0)
 *     cmp   r0, #2
 *     movge r0, #1                   ; signed: result >= 2 → 1
 *     movlt r0, #0
 *     pop   {r3, pc}
 *
 * Bitfield recipe + ge-2 threshold bool (helper() >= 2).
 */

struct F0220b0d4_F2 {
    unsigned short bit0 : 1;
    unsigned short pad  : 5;
    unsigned short tag6 : 6;
    unsigned short rest : 4;
};

struct F0220b0d4_Self {
    unsigned short f0;
    struct F0220b0d4_F2 f2;
};

extern int Ov002_CountHandExceptSource(struct F0220b0d4_Self *self, unsigned int bit0);

int Ov002_CanActivatePotOfGenerosity(struct F0220b0d4_Self *self) {
    return Ov002_CountHandExceptSource(self, self->f2.bit0) >= 2;
}
