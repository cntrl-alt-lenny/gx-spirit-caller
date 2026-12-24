extern int data_ov002_022d008c[];
extern int func_ov002_02257564(void *self, int a, int b);
extern int Ov002_TryChangePosition(void *self, int player, int idx, int arg3, int arg4);

int Ov002_ResolveEarthquake(void *self) {
    int p;
    int j;
    int i;

    for (i = 0; i < 2; i++) {
        p = *(int *)((char *)data_ov002_022d008c + 0xcec) ^ i;
        for (j = 0; j <= 4; j++) {
            if (func_ov002_02257564(self, p, j) != 0) {
                Ov002_TryChangePosition(self, p, j, 0, 1);
            }
        }
    }
    return 0;
}
