typedef unsigned short u16;

extern int func_ov002_0223de48(void *self, int i, int *out);
extern int func_ov002_02257564(void *self, int a, int b);
extern int func_ov002_021de55c(void *self, int a, int b, int c);

int func_ov002_0222a870(void *self) {
    int out;

    if (func_ov002_0223de48(self, 0, &out) != 0) {
        int lo = out & 0xff;
        int hi = ((u16)out >> 8) & 0xff;
        if (func_ov002_02257564(self, lo, hi) != 0) {
            func_ov002_021de55c(self, lo, hi, 0);
        }
    }
    return 0;
}
