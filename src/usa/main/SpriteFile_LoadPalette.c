/* SpriteFile_LoadPalette: family 2 sibling (helper2 = NNS_G2dGetUnpackedPaletteData). */
extern int SpriteFile_Load(int arg1);
extern int NNS_G2dGetUnpackedPaletteData(int h, int arg0);
extern void Task_InvokeLocked(int h);

int SpriteFile_LoadPalette(int arg0, int arg1) {
    int h = SpriteFile_Load(arg1);
    if (h != 0) {
        if (NNS_G2dGetUnpackedPaletteData(h, arg0) != 0) return h;
        Task_InvokeLocked(h);
    }
    return 0;
}
