/* Ov002_CanActivateAbyssSoldier: sibling of Ov002_CanActivateFrontlineBase (different helper2).
 *
 *   push {r3, r4, r5, lr}; mov r5, r0; mov r4, r1
 *   bl Ov002_CanActivateOncePerTurn(self, arg)
 *   cmp r0, #0; moveq r0, #0; popeq
 *   mov r0, r5; mov r1, r4
 *   bl Ov002_CanActivateWithListableOtherHandCard(self, arg)
 *   pop
 */

#include "../game/ov002_effect.h"

extern int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_CanActivateWithListableOtherHandCard(Ov002Effect *effect,
        Ov002Effect *unusedContext);

int Ov002_CanActivateAbyssSoldier(Ov002Effect *self, Ov002Effect *arg) {
    int n = Ov002_CanActivateOncePerTurn(self, arg);
    if (n == 0) return 0;
    return Ov002_CanActivateWithListableOtherHandCard(self, arg);
}
