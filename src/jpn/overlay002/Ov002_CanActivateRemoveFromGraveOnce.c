#include "../game/ov002_effect.h"

/* Ov002_CanActivateRemoveFromGraveOnce: null-check + bit-check + tail-call (E5 chain).
 *
 * Orig (0x4c):
 *   push {r3, r4, r5, lr}; mov r5, r0; mov r4, r1
 *   bl helper1(self); cmp #0; moveq #0; popeq    ; if (h1 == 0) return 0
 *   ldrh; lsl/lsr → bit0; mov r1, r0
 *   bl helper2(bit0, bit0); cmp #0; moveq #0; popeq
 *   mov r0, r5; mov r1, r4; bl helper3(self, arg1)  ; tail-call
 *   pop
 */

extern int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_CanRemoveFromGrave(int a, int b);
extern int Ov002_CanActivateWithListableCard(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateRemoveFromGraveOnce(Ov002Effect *self, Ov002Effect *arg1) {
    if (Ov002_CanActivateOncePerTurn(self, arg1) == 0) return 0;
    if (Ov002_CanRemoveFromGrave(self->player, self->player) == 0) return 0;
    return Ov002_CanActivateWithListableCard(self, arg1);
}
