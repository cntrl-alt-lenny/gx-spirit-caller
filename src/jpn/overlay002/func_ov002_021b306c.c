extern unsigned short data_ov002_022cf0c6[];
extern int Ov002_GetSpellImmunityMask(int player, int kind);
extern int Ov002_GetTrapImmunityMask(int player, int kind);
extern int func_ov002_021b2ddc(int myPlayer, int idx, int target, int flag3, int mask4, int mask5);
int func_ov002_021b306c(int arg0, int arg1, int arg2) {
    int a = Ov002_GetSpellImmunityMask(arg0, arg1);
    int b = Ov002_GetTrapImmunityMask(arg0, arg1);
    return func_ov002_021b2ddc(arg0, *(unsigned short *)((char *)data_ov002_022cf0c6 + (arg0 & 1) * 0x868 + arg1 * 20), arg2, 1, a, b);
}
