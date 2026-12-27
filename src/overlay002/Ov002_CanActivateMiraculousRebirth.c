extern char data_ov002_022ce288[];
extern int Ov002_CanActivateWithDistinctChainIds(int a, int b);
extern int Ov002_CanActivateSpecialSummonFromList(int effect, int b);

int Ov002_CanActivateMiraculousRebirth(int a, int b) {
    if (*(int *)(data_ov002_022ce288 + 0x484) + 1 < 4) return 0;
    if (Ov002_CanActivateWithDistinctChainIds(a, b) == 0) return 0;
    return Ov002_CanActivateSpecialSummonFromList(a, b);
}
