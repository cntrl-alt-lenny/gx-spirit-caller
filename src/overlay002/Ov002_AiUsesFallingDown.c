/* Ov002_AiUsesFallingDown: family 86235 sibling of Ov002_CanActivateAmazonessArchers — fnptr
 * Card_IsArchfiend, tail helper func_022930ec.
 *
 *     push  {r3, r4, r5, lr}
 *     mov   r5, r0 ; ldrh r0, [r5, #0x2] ; mov r4, r1
 *     ldr   r1, .L      ; .word Card_IsArchfiend
 *     lsl   r0, r0, #0x1f ; lsr r0, r0, #0x1f
 *     bl    Ov002_CountFaceUpMonstersWhere
 *     cmp r0, #0x0 ; moveq r0, #0x0 ; popeq {r3, r4, r5, pc}
 *     mov r0, r5 ; mov r1, r4 ; bl func_ov002_022930ec
 *     pop   {r3, r4, r5, pc}
 */

typedef unsigned short u16;

struct S022931f4 {
    u16 f0;
    u16 bit0 : 1;
    u16 rest : 15;
};

extern int Card_IsArchfiend(int x);
extern int Ov002_CountFaceUpMonstersWhere(int bit, void *fn);
extern int func_ov002_022930ec(struct S022931f4 *self, int arg);

int Ov002_AiUsesFallingDown(struct S022931f4 *self, int arg) {
    if (Ov002_CountFaceUpMonstersWhere(self->bit0, (void *)Card_IsArchfiend) == 0) return 0;
    return func_ov002_022930ec(self, arg);
}
