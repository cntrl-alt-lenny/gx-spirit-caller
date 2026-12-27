/* Ov002_StartJowgenTheSpiritualist: three-arg helper (bit0,0,1), return 1.
 *
 * Orig (0x24, 9 ARM insns):
 *
 *     push  {r3, lr}
 *     ldrh  r0, [r0, #2]
 *     mov   r1, #0                    ; const #0 BEFORE bitfield extract
 *     mov   r2, #1                    ; const #1 BEFORE bitfield extract
 *     lsl   r0, r0, #31
 *     lsr   r0, r0, #31              ; r0 = bit0
 *     bl    Ov002_RequestRandomDiscard       ; helper(bit0, 0, 1)
 *     mov   r0, #1
 *     pop   {r3, pc}
 *
 * Bitfield recipe + 3-arg helper with two literal args.
 */

struct F021f691c_F2 {
    unsigned short bit0 : 1;
    unsigned short pad  : 5;
    unsigned short tag6 : 6;
    unsigned short rest : 4;
};

struct F021f691c_Self {
    unsigned short f0;
    struct F021f691c_F2 f2;
};

extern void Ov002_RequestRandomDiscard(unsigned int player, unsigned int opposingEffect,
        unsigned int count);

int Ov002_StartJowgenTheSpiritualist(struct F021f691c_Self *self) {
    Ov002_RequestRandomDiscard(self->f2.bit0, 0, 1);
    return 1;
}
