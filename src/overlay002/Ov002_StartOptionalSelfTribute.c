/* Ov002_StartOptionalSelfTribute: C-42 — 2-arg, helper1(self,arg) ≠ 1 → return n, else helper2.
 *
 *   push {r3, r4, r5, lr}; mov r5, r0; mov r4, r1
 *   bl Ov002_StartOptionalActivation(self, arg)
 *   cmp r0, #1; popne
 *   mov r0, r5; mov r1, r4
 *   bl Ov002_StartTributeSelf(self, arg)
 *   pop
 */

#include "game/ov002_effect.h"

extern int Ov002_StartOptionalActivation(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_StartTributeSelf(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_StartOptionalSelfTribute(Ov002Effect *effect, Ov002Effect *previous) {
    int n = Ov002_StartOptionalActivation(effect, previous);
    if (n != 1) return n;
    return Ov002_StartTributeSelf(effect, previous);
}
