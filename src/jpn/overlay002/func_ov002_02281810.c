extern int func_ov002_021ba5ec(int a, unsigned short b);
extern int func_ov002_021c3a04(int a, unsigned short b);
extern int func_ov002_021c2e44(int a, int b);
extern int func_ov002_021bbc34(int a, int b);

int func_ov002_02281810(int a, int b) {
    if (func_ov002_021ba5ec(a, (unsigned short)b)) return 1;
    if (func_ov002_021c3a04(a, (unsigned short)b)) return 1;
    if (func_ov002_021c2e44(a, b)) return 1;
    return func_ov002_021bbc34(a, b) != 0;
}
