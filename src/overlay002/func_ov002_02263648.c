extern int Ov002_GetSlotEffectValue(int val, int kind, int c);
extern void Ov002_QueueRemoveSlotEffect(int a, int b, int c, int d);
extern int func_ov002_021e30b4(int packed, int a, int b);

int func_ov002_02263648(int arg0) {
    int i;
    for (i = 0; i < 2; i++) {
        int v = arg0 ^ i;
        int result = Ov002_GetSlotEffectValue(v, 11, 0x15b8);
        if (result >= 0) {
            Ov002_QueueRemoveSlotEffect(v, 11, 0x15b8, 0);
            int packed = 0x0a5015b8 | ((unsigned)(v << 31) & 0x80000000u);
            func_ov002_021e30b4(packed, 0, result);
            return 0;
        }
    }
    return 1;
}
