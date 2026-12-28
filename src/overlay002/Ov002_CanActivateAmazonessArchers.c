#include "game/ov002_effect.h"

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

extern int Card_IsAmazoness(int id);
extern int Ov002_CountFaceUpMonstersWhere(int player, int (*fn)(int cardId));
extern int Ov002_CanActivateOnOpposingAttack(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateAmazonessArchers(Ov002Effect *self, Ov002Effect *arg) {
    if (Ov002_CountFaceUpMonstersWhere(self->player, Card_IsAmazoness) == 0) return 0;
    return Ov002_CanActivateOnOpposingAttack(self, arg);
}
