/* func_ov002_021f5058: C-39 bit-extract under a sign-check (gotcha 5 —
 * if-then, not early-return). Run pre(); if its result is negative,
 * call the bit-extract helper; return the pre() result.
 *
 *     push  {r3, r4, r5, lr}
 *     mov   r5, r0
 *     bl    func_ov002_021f4a84
 *     movs  r4, r0
 *     bpl   .L                   ; if (r >= 0) skip
 *     ldrh  r0, [r5, #0x2]
 *     ldrh  r1, [r5, #0x0]
 *     mov   r2, #0x1
 *     lsl   r0, r0, #0x1f
 *     lsr   r0, r0, #0x1f        ; bit0
 *     mov   r3, #0x0
 *     bl    Ov002_AddPlayerEffect
 *  .L:
 *     mov   r0, r4
 *     pop   {r3, r4, r5, pc}
 */

typedef unsigned short u16;

struct S021f5058 {
    u16 f0;
    u16 bit0 : 1;
    u16 rest : 15;
};

extern int func_ov002_021f4a84(struct S021f5058 *self, void *);
extern void Ov002_AddPlayerEffect(int a0, u16 a1, int a2, int a3);

int func_ov002_021f5058(struct S021f5058 *self, void *arg1) {
    int r = func_ov002_021f4a84(self, arg1);
    if (r < 0) {
        Ov002_AddPlayerEffect(self->bit0, self->f0, 1, 0);
    }
    return r;
}
