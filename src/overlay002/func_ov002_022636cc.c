/* func_ov002_022636cc: try Ov002_GetSlotEffectValue(arg0^i, 11, 0x16b9) for i=0,1;
 * on a non-negative result, fire Ov002_QueueRemoveSlotEffect and
 * func_ov002_021e30b4 with a packed payload and return 0. If neither i
 * works, return 1. */
extern int Ov002_GetSlotEffectValue(int a, int b, int c);
extern void Ov002_QueueRemoveSlotEffect(int a, int b, int c, int d);
extern int func_ov002_021e30b4(int a, int b, int c);

int func_ov002_022636cc(int arg0) {
    int i;
    for (i = 0; i < 2; i++) {
        int x = arg0 ^ i;
        int result = Ov002_GetSlotEffectValue(x, 11, 0x16b9);
        if (result >= 0) {
            unsigned int signbit = (x << 31) & 0x80000000u;
            Ov002_QueueRemoveSlotEffect(x, 11, 0x16b9, 0);
            func_ov002_021e30b4(signbit | 0xa4f16b9, (unsigned)(result << 13) >> 16, result);
            return 0;
        }
    }
    return 1;
}
