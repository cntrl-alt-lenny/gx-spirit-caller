/* func_ov002_0220b720: C-42 — fn-ptr arg + bool >= 2.
 *
 *   ldr r1, [pc, #N]; bl helper(self, fn); cmp r0, #2; movge #1; movlt #0; pop
 */

extern int func_ov002_02257878(void *self, int (*fn)());
extern int func_ov002_021e9ac4(void *self, int player, int idx);

int func_ov002_0220b720(void *self) {
    return func_ov002_02257878(self, func_ov002_021e9ac4) >= 2;
}
