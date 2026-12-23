extern void func_020037b0(int *a0, int a1, int a2, int a3, int a4, int a5);
extern int func_020038a0(int a, int b);
extern void func_02001ef8(int a, int b, int c, int d, int e, int f, int g);

void func_02003a2c(int *a0, int a1, int a2, int a3, int a4, int a5) {
    if (a1 < 0x80) {
        func_020037b0(a0, a1, a2, a3, a4, a5);
    } else {
        func_02001ef8(func_020038a0(a1, a5), a3, a4, a5, *a0, a2, a5 / 2);
    }
}
