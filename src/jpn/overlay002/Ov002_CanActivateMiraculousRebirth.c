extern char data_ov002_022ce1a8[];
extern int func_ov002_0220dc44(int a, int b);
extern int func_ov002_021ff310(int a, int b);

int Ov002_CanActivateMiraculousRebirth(int a, int b) {
    if (*(int *)(data_ov002_022ce1a8 + 0x484) + 1 < 4) return 0;
    if (func_ov002_0220dc44(a, b) == 0) return 0;
    return func_ov002_021ff310(a, b);
}
