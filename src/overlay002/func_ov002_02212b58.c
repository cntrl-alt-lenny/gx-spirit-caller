extern int Ov002_IsTargetStillThere(void *self, int i, int *out);
extern int func_ov002_0225764c(void *self, int a, int b);
extern int Ov002_ReturnSlotToHand(void *self, int a, int b);

int func_ov002_02212b58(void *self, int unused1) {
    int v;
    int a;
    int b;
    if (Ov002_IsTargetStillThere(self, 0, &v)) {
        a = v & 0xff;
        b = ((unsigned short)v >> 8) & 0xff;
        if (func_ov002_0225764c(self, a, b)) {
            Ov002_ReturnSlotToHand(self, a, b);
        }
    }
    return 0;
}
