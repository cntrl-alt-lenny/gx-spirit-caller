/* func_0207f4e8: thunk — pass `(a, b + 0x7000000)` to MIi_CpuCopy16. */

extern int MIi_CpuCopy16(int a, int b);

int func_0207f4e8(int a, int b) {
    return MIi_CpuCopy16(a, b + 0x7000000);
}
