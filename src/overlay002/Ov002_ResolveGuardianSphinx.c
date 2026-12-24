/* Ov002_ResolveGuardianSphinx: C-39 bit-extract feeding a variable shift.
 * helper(self, 0x1f << ((1 - bit0) << 4)); return 0.
 *
 *     push  {r3, lr}
 *     ldrh  r1, [r0, #0x2]
 *     mov   r2, #0x1f
 *     lsl   r1, r1, #0x1f
 *     lsr   r1, r1, #0x1f        ; bit0
 *     rsb   r1, r1, #0x1         ; 1 - bit0
 *     lsl   r1, r1, #0x4         ; (1 - bit0) << 4
 *     lsl   r1, r2, r1           ; 0x1f << that
 *     bl    Ov002_ReturnSlotsToHand
 *     mov   r0, #0x0
 *     pop   {r3, pc}
 */

typedef unsigned short u16;

struct S02223e00 {
    u16 f0;
    u16 bit0 : 1;
    u16 rest : 15;
};

extern int Ov002_ReturnSlotsToHand(struct S02223e00 *self, int mask);

int Ov002_ResolveGuardianSphinx(struct S02223e00 *self) {
    Ov002_ReturnSlotsToHand(self, 0x1f << ((1 - self->bit0) << 4));
    return 0;
}
