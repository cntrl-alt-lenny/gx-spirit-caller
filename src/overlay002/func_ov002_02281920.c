extern int func_ov002_021ba6cc(int a, unsigned short b);
extern int func_ov002_021c3ae4(int a, unsigned short b);
extern int func_ov002_021c2f24(int a, int b);
extern int func_ov002_021bbd14(int a, int b);

int func_ov002_02281920(int a, int b) {
    if (func_ov002_021ba6cc(a, (unsigned short)b)) return 1;
    if (func_ov002_021c3ae4(a, (unsigned short)b)) return 1;
    if (func_ov002_021c2f24(a, b)) return 1;
    return func_ov002_021bbd14(a, b) != 0;
}
