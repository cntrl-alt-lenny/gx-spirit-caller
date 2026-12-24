/* Ov002_AiUsesHarpiesHuntingGround: (family 44c0a)
 *
 *     push  {r3, r4, r5, lr}
 *     mov   r5, r0 ; ldrh r0, [r5, #0x2] ; mov r4, r1
 *     lsl   r0, r0, #0x1f ; lsr r0, r0, #0x1f ; rsb r0, r0, #0x1   ; 1 - bit0
 *     bl    Ov002_CountSpellsAndTraps
 *     cmp   r0, #0x0 ; moveq r0, #0x0 ; popeq {r3, r4, r5, pc}
 *     mov   r0, r5 ; mov r1, r4 ; bl func_ov002_02292644
 *     pop   {r3, r4, r5, pc}
 */

typedef unsigned short u16;

struct S022928d8 {
    u16 f0;
    u16 bit0 : 1;
    u16 rest : 15;
};

extern int Ov002_CountSpellsAndTraps(int x);
extern int func_ov002_02292644(struct S022928d8 *self, int arg);

int Ov002_AiUsesHarpiesHuntingGround(struct S022928d8 *self, int arg) {
    if (Ov002_CountSpellsAndTraps(1 - self->bit0) == 0) return 0;
    return func_ov002_02292644(self, arg);
}
