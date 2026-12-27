extern int Ov002_IsTargetStillThere(void *self, int idx, int *out);
struct node;
extern unsigned short Ov002_GetTargetSlot(struct node *node, int idx);
extern int Ov002_TryChangePosition(void *self, int player, int idx, int c, int d);

int Ov002_ResolveChangeTargetPosition(void *self) {
    if (Ov002_IsTargetStillThere(self, 0, 0) != 0) {
        int v = Ov002_GetTargetSlot(self, 0);
        Ov002_TryChangePosition(self, v & 0xff, ((unsigned short)v >> 8) & 0xff, 0, 0);
    }
    return 0;
}
