/* func_ov015_021b2ddc: twin of `func_ov010_021b2ddc` with the
 * ov015 callee variant.
 */

extern int Ov015_SelectVramBankSub(int x);
extern int MIi_CpuClear16(int a, int b, int c);

int func_ov015_021b2ddc(int x) {
    return MIi_CpuClear16(0, Ov015_SelectVramBankSub(x), 0x800);
}
