extern int func_ov002_02257790(void *self, int (*fn)());
extern int func_ov002_021ea2a0(void *self, int player, int idx);

int func_ov002_0220b068(void *self) {
    return func_ov002_02257790(self, func_ov002_021ea2a0) > 0;
}
