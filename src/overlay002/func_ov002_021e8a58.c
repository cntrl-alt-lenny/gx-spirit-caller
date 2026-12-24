/* func_ov002_021e8a58: single-arg helper, bool-from-int.
 *
 * Orig (0x24, 9 ARM insns):
 *
 *     push  {r3, lr}
 *     ldrh  r0, [r0, #2]
 *     lsl   r0, r0, #31
 *     lsr   r0, r0, #31              ; bit0 extract
 *     bl    Ov002_CanTribute
 *     cmp   r0, #0
 *     movne r0, #1
 *     moveq r0, #0
 *     pop   {r3, pc}
 *
 * Bitfield recipe + bool-coercion of helper return.
 */

struct F021e8a58_F2 {
    unsigned short bit0 : 1;
    unsigned short pad  : 5;
    unsigned short tag6 : 6;
    unsigned short rest : 4;
};

struct F021e8a58_Self {
    unsigned short f0;
    struct F021e8a58_F2 f2;
};

extern int Ov002_CanTribute(unsigned int bit0, int, int);

int func_ov002_021e8a58(struct F021e8a58_Self *self, int arg1, int arg2) {
    return Ov002_CanTribute(self->f2.bit0, arg1, arg2) != 0;
}
