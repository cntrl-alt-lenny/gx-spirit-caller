/* Ov002_CanActivateAmazonessArchers: C-39 — guard on helper1(bit0, &Card_IsAmazoness);
 * else tail helper2(self, arg). The pool word is a function pointer.
 * (family 86235)
 *
 *     push  {r3, r4, r5, lr}
 *     mov   r5, r0 ; ldrh r0, [r5, #0x2] ; mov r4, r1
 *     ldr   r1, .L_02203df0      ; .word Card_IsAmazoness
 *     lsl   r0, r0, #0x1f ; lsr r0, r0, #0x1f   ; bit0
 *     bl    Ov002_CountFaceUpMonstersWhere
 *     cmp r0, #0x0 ; moveq r0, #0x0 ; popeq {r3, r4, r5, pc}
 *     mov r0, r5 ; mov r1, r4 ; bl Ov002_CanActivateOnOpposingAttack
 *     pop   {r3, r4, r5, pc}
 */

typedef unsigned short u16;

struct S02203db4 {
    u16 f0;
    u16 bit0 : 1;
    u16 rest : 15;
};

extern int Card_IsAmazoness(int id);
extern int Ov002_CountFaceUpMonstersWhere(int player, void *fn);
struct Ov002Effect;
extern int Ov002_CanActivateOnOpposingAttack(struct S02203db4 *effect, struct Ov002Effect *arg);

int Ov002_CanActivateAmazonessArchers(struct S02203db4 *self, struct Ov002Effect *arg) {
    if (Ov002_CountFaceUpMonstersWhere(self->bit0, (void *)Card_IsAmazoness) == 0) return 0;
    return Ov002_CanActivateOnOpposingAttack(self, arg);
}
