/* Ov002_CanActivateCombinationAttack: global-check + helper-tail.
 *
 *     push {r3, lr}
 *     ldr r2, [pool]; ldr r2, [r2, #0xcf8]
 *     cmp r2, #3; movne r0, #0; popne
 *     bl Ov002_CanActivateSpecialSummonWithFreeZone
 *     pop
 *
 * gotcha 7: 2-arg pass-through forces pool addr to r2 (not r1).
 */
#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect,
        Ov002Effect *unusedContext);

int Ov002_CanActivateCombinationAttack(Ov002Effect *self, Ov002Effect *arg) {
    if (gOv002_Duel.phase != 3) return 0;
    return Ov002_CanActivateSpecialSummonWithFreeZone(self, arg);
}
