typedef unsigned short u16;

extern int Ov002_IsTargetStillThere(void *self, int i, int *out);
extern int func_ov002_0225764c(void *self, int a, int b);
extern int Ov002_RemoveSlotFromPlay(void *self, int a, int b, int c);

int func_ov002_0222a960(void *self) {
    int out;

    if (Ov002_IsTargetStillThere(self, 0, &out) != 0) {
        int lo = out & 0xff;
        int hi = ((u16)out >> 8) & 0xff;
        if (func_ov002_0225764c(self, lo, hi) != 0) {
            Ov002_RemoveSlotFromPlay(self, lo, hi, 0);
        }
    }
    return 0;
}
