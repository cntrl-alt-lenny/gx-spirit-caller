/* func_ov002_0220b158: C-42 — sibling of 0220886c (different fn-ptr). */

extern int func_ov002_02257878(void *self, int (*fn)());
extern int func_ov002_021ea390(void *self, int player, int idx);

int func_ov002_0220b158(void *self) {
    return func_ov002_02257878(self, func_ov002_021ea390) > 0;
}
