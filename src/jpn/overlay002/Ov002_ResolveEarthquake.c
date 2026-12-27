extern int data_ov002_022d008c[];
extern int Ov002_EffectStillFitsSlot(void *effect, int player, int slot);
extern int Ov002_TryChangePosition(void *self, int player, int idx, int arg3, int arg4);

int Ov002_ResolveEarthquake(void *self) {
    int p;
    int j;
    int i;

    for (i = 0; i < 2; i++) {
        p = *(int *)((char *)data_ov002_022d008c + 0xcec) ^ i;
        for (j = 0; j <= 4; j++) {
            if (Ov002_EffectStillFitsSlot(self, p, j) != 0) {
                Ov002_TryChangePosition(self, p, j, 0, 1);
            }
        }
    }
    return 0;
}
