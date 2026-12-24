/* func_ov002_0220e75c: C-42 — helper1 + helper2(self, helper1_ret); return 0.
 *
 *   push {r4, lr}; mov r4, r0
 *   bl Ov002_GetFittingSlots(self)
 *   mov r1, r0; mov r0, r4
 *   bl Ov002_DestroySlots(self, helper1_ret)
 *   mov r0, #0; pop
 */

extern int Ov002_GetFittingSlots(void *self);
extern int Ov002_DestroySlots(void *self, int n);

int func_ov002_0220e75c(void *self, int unused1) {
    Ov002_DestroySlots(self, Ov002_GetFittingSlots(self));
    return 0;
}
