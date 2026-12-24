extern int Ov002_IsTargetStillThere(void *self, int a, int b);
struct node;
extern unsigned short Ov002_GetTargetSlot(struct node *self, int idx);
extern int func_ov002_02257564(void *self, int a, int b);
extern int Ov002_TryChangePosition(void *self, int player, int idx, int arg3, int arg4);
extern unsigned short data_ov002_022cf0c2[];
extern unsigned short data_ov002_022cf0c4[];

int func_ov002_02233e88(void *self, int unused1) {
    if (Ov002_IsTargetStillThere(self, 0, 0) != 0) {
        int r = Ov002_GetTargetSlot(self, 0);
        int p = r & 0xff;
        int i = ((unsigned short)r >> 8) & 0xff;
        if (func_ov002_02257564(self, p, i) != 0) {
            int off = (p & 1) * 0x868;
            if (*(unsigned short *)((char *)data_ov002_022cf0c4 + off + i * 0x14) == 0
                && *(unsigned short *)((char *)data_ov002_022cf0c2 + off + i * 0x14) != 0) {
                Ov002_TryChangePosition(self, p, i, 1, 2);
            } else {
                Ov002_TryChangePosition(self, p, i, 0, 0);
            }
        }
    }
    return 0;
}
