/* ldr r1, [pc, #N]; bl helper(self, fn); cmp r0, #2; movge #1; movlt #0; pop */

extern int func_ov002_02257790(void *self, int (*fn)());
extern int func_ov002_021e99d4(void *self, int player, int idx);

int func_ov002_0220b630(void *self) {
    return func_ov002_02257790(self, func_ov002_021e99d4) >= 2;
}
