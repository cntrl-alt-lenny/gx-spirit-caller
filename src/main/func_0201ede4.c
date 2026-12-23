/* func_0201ede4: family 2 sibling (helper2 = NNS_G2dGetUnpackedPaletteData). */
extern int func_0201ed28(int arg1);
extern int NNS_G2dGetUnpackedPaletteData(int h, int arg0);
extern void Task_InvokeLocked(int h);

int func_0201ede4(int arg0, int arg1) {
    int h = func_0201ed28(arg1);
    if (h != 0) {
        if (NNS_G2dGetUnpackedPaletteData(h, arg0) != 0) return h;
        Task_InvokeLocked(h);
    }
    return 0;
}
