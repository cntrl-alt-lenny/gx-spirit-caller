extern int Ov002_IsTargetStillThere(void *self, int flag, int *outPtr);
struct node;
extern unsigned short Ov002_GetTargetSlot(struct node *node, int idx);
extern int Ov002_TryChangePosition(void *self, int a, int b, int c, int d);

int func_ov002_02214b68(void *self) {
    if (Ov002_IsTargetStillThere(self, 0, 0) != 0) {
        int v = Ov002_GetTargetSlot(self, 0);
        Ov002_TryChangePosition(self, v & 0xff, ((unsigned short)v >> 8) & 0xff, 0, 0);
    }
    return 0;
}
