extern int Ov002_IsTargetStillThere(void *self, int flag, int *outPtr);
struct node;
extern unsigned short Ov002_GetTargetSlot(struct node *node, int idx);
extern int func_ov002_02257564(void *self, int a, int b);
extern void Ov002_QueueChangeCountersByEffect(int a, int b, int c, int d);

int func_ov002_022394f8(void *self) {
    unsigned int result;
    unsigned short half;
    int b0, b1;

    if (Ov002_IsTargetStillThere(self, 0, 0) == 0) {
        goto fail;
    }
    result = Ov002_GetTargetSlot(self, 0);
    b0 = result & 0xff;
    half = (unsigned short)result;
    b1 = (half >> 8) & 0xff;
    if (func_ov002_02257564(self, b0, b1) == 0) {
        goto fail;
    }
    Ov002_QueueChangeCountersByEffect(b0, b1, 1, 0x1a90);
fail:
    return 0;
}
