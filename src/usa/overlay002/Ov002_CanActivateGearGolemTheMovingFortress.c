/* Ov002_CanActivateGearGolemTheMovingFortress: global-check + helper-tail.
 *
 *     push {r3, lr}
 *     ldr r2, [pool]; ldr r2, [r2, #0xcf8]
 *     cmp r2, #2; movne r0, #0; popne
 *     bl Ov002_CanActivateOncePerTurn
 *     pop
 *
 * gotcha 7: 2-arg pass-through forces pool addr to r2.
 */
#include "../game/ov002_duel.h"

extern int Ov002_CanActivateOncePerTurn(void *effect, int arg);

int Ov002_CanActivateGearGolemTheMovingFortress(void *self, int arg) {
    if (data_ov002_022cf08c.phase != 2) return 0;
    return Ov002_CanActivateOncePerTurn(self, arg);
}
