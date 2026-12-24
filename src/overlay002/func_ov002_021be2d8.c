extern int func_ov002_021be384(int a0, int a1, int a2);
extern int Ov002_CanAttackMonster(int a, int b, int c, int d, int mode);
extern int func_ov002_021c031c(int arg0, int unused1);
extern int func_ov002_021c034c(int a, int b, int c);

int func_ov002_021be2d8(int a, int b, int c) {
    int i;

    if (func_ov002_021be384(a, b, c) == 0) return 0;
    if (func_ov002_021c031c(a, b) != 0) return 1;
    if (func_ov002_021c034c(a, b, 1) != 0) return 1;
    for (i = 0; i <= 4; i++) {
        if (Ov002_CanAttackMonster(a, b, 1 - a, i, 1) != 0) return 1;
    }
    return 0;
}
