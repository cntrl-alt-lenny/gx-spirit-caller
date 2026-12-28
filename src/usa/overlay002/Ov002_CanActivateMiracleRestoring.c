#include "../game/ov002_effect.h"

/* Orig shape (68 B, 17 ARM insns):
 *
 *     push  {r4, r5, r6, lr}
 *     mov   r6, r0                    ; r6 = self (callee-saved)
 *     ldrh  r0, [r6, #2]
 *     mov   r5, r1                    ; r5 = arg1 (saved across all calls)
 *     lsl/lsr #31                      ; bit0
 *     bl    Ov002_CountSpellCountersOf       ; helper1(bit0)
 *     mov   r4, r0                    ; r4 = n (saved across helper2)
 *     mov   r0, r6                    ; helper2(self)
 *     bl    Ov002_GetSpellCounterCost
 *     cmp   r4, r0                    ; cmp n with helper2_ret
 *     movlt r0, #0
 *     poplt {r4, r5, r6, pc}          ; if n < helper2_ret: return 0
 *     mov   r0, r6                    ; r0 = self
 *     mov   r1, r5                    ; r1 = arg1
 *     bl    Ov002_CanActivateSpecialSummonFromList       ; helper3(self, arg1)
 *     pop   {r4, r5, r6, pc}
 */

extern int Ov002_CountSpellCountersOf(int bit);
extern int Ov002_GetSpellCounterCost(Ov002Effect *p);
extern int Ov002_CanActivateSpecialSummonFromList(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateMiracleRestoring(Ov002Effect *self, Ov002Effect *arg1) {
    int n = Ov002_CountSpellCountersOf(self->player);
    if (n < Ov002_GetSpellCounterCost(self)) return 0;
    return Ov002_CanActivateSpecialSummonFromList(self, arg1);
}
