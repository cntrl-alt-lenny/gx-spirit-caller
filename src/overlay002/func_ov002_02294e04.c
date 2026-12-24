/* func_ov002_02294e04: family 44c0a sibling of Ov002_AiUsesHarpiesHuntingGround — helpers
 * Ov002_CountMonsters / func_02291214.
 *
 *     push  {r3, r4, r5, lr}
 *     mov   r5, r0 ; ldrh r0, [r5, #0x2] ; mov r4, r1
 *     lsl r0, r0, #0x1f ; lsr r0, r0, #0x1f ; rsb r0, r0, #0x1
 *     bl    Ov002_CountMonsters
 *     cmp r0, #0x0 ; moveq r0, #0x0 ; popeq {r3, r4, r5, pc}
 *     mov r0, r5 ; mov r1, r4 ; bl func_ov002_02291214
 *     pop   {r3, r4, r5, pc}
 */

typedef unsigned short u16;

struct S02294e04 {
    u16 f0;
    u16 bit0 : 1;
    u16 rest : 15;
};

extern int Ov002_CountMonsters(int x);
extern int func_ov002_02291214(struct S02294e04 *self, int arg);

int func_ov002_02294e04(struct S02294e04 *self, int arg) {
    if (Ov002_CountMonsters(1 - self->bit0) == 0) return 0;
    return func_ov002_02291214(self, arg);
}
