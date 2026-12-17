/* a3 is int here: the original passes the x position without narrowing it to
 * u16 first (the callee narrows it when it stores it). */
extern void func_ov016_021b5154(int a0, int a1, int a2, int a3, int A, int B, int C);

void func_ov016_021b5188(int a0, int flag, unsigned long long value) {
    int color = flag ? 0x86 : 0x40;
    int i;

    for (i = 0; i < 12; i++) {
        int digit = value & 15;
        int group = i / 4;

        value >>= 4;
        if (digit < 10) {
            func_ov016_021b5154(a0, 0, digit * 2, 218 - i * 17 - group * 4, color, 1, 0);
        } else {
            func_ov016_021b5154(a0, 0, 22, 218 - i * 17 - group * 4, color, 1, 0);
        }
    }
}
