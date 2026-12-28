/* Ov002_CanActivateFrontlineBase: C-42 — 2-arg, helper1 == 0 → return 0, else helper2.
 *
 *   push {r3, r4, r5, lr}; mov r5, r0; mov r4, r1
 *   bl Ov002_CanActivateOncePerTurn(self, arg)
 *   cmp r0, #0; moveq r0, #0; popeq
 *   mov r0, r5; mov r1, r4
 *   bl Ov002_CanActivateSummonFromHandList(self, arg)
 *   pop
 *
 * Note: use named-local + `return r` form (gotcha 1) since the moveq
 * is present — orig already has it.
 */

#include "game/ov002_effect.h"

extern int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_CanActivateSummonFromHandList(Ov002Effect *effect, Ov002Effect *context);

int Ov002_CanActivateFrontlineBase(Ov002Effect *self, Ov002Effect *arg) {
    int n = Ov002_CanActivateOncePerTurn(self, arg);
    if (n == 0) return 0;
    return Ov002_CanActivateSummonFromHandList(self, arg);
}
