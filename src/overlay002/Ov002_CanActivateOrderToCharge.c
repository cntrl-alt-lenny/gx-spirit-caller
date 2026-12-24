/* Ov002_CanActivateOrderToCharge: C-42 — single helper + fn-pointer arg + bool-from-cmp tail.
 *
 * Orig shape (32 B, 7 ARM insns + 1 pool word):
 *
 *     push  {r3, lr}
 *     ldr   r1, [pc, #16]             ; r1 = &func_ov002_021e96a0 (fn ptr)
 *     bl    Ov002_CountSlotsWhere       ; helper(x, fn)
 *     cmp   r0, #0
 *     movgt r0, #1                    ; bool: result > 0
 *     movle r0, #0
 *     pop   {r3, pc}
 *     .word func_ov002_021e96a0
 *
 * Pool-loaded function pointer passed as helper arg, plus
 * mwcc's standard `cmp + movgt/movle` bool-from-comparison tail (the same
 * pattern brief 227 wave 2 documented as "boolean-from-helper").
 *
 * Natural recipe: `return helper(x, (void *)fn_target) > 0;` — mwcc
 * pool-loads the function pointer + emits the bool tail.
 *
 * See `func_ov002_021b0c34.c` for the recipe rationale.
 */

extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern int func_ov002_021e96a0(void *self, int player, int idx);

int Ov002_CanActivateOrderToCharge(int x) {
    return Ov002_CountSlotsWhere(x, func_ov002_021e96a0) > 0;
}
