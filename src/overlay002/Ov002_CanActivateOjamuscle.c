/* Ov002_CanActivateOjamuscle: C-42 — fn-ptr arg + bool >= 2.
 *
 *   ldr r1, [pc, #N]; bl helper(self, fn); cmp r0, #2; movge #1; movlt #0; pop
 */

extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern int func_ov002_021e9ac4(void *self, int player, int idx);

int Ov002_CanActivateOjamuscle(void *self) {
    return Ov002_CountSlotsWhere(self, func_ov002_021e9ac4) >= 2;
}
