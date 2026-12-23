extern int func_0202e1e0(int a);
extern int func_ov002_021babc8(int a, int b, int c);
extern void func_ov002_021d900c(int a, int b, int c);
void func_ov002_022537d4(int a, int b, int c) {
    int i, end;
    if (func_0202e1e0(b) != 0) {
        i = 0;
        end = 4;
    } else {
        i = 5;
        end = 9;
    }
    for (; i <= end; i++) {
        if (func_ov002_021babc8(a, i, b) != 0)
            func_ov002_021d900c(a, i, c);
    }
}
