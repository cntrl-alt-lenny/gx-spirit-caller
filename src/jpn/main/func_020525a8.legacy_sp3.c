/* func_020525a8 -> src/main/func_020525a8.legacy_sp3.c (mwcc 1.2/sp4) */
extern void *data_0219e30c;
extern void  func_020520ec(int self, int, int);
extern void  func_020521a4(int, int, int);

void func_020525a8(int a, int b, int c, int d) {
    (void)a;
    if (data_0219e30c == 0) return;
    if (b == 0) return;
    if (c == 0) return;
    if (d != 0)
        func_020521a4(a, b, c);
    else
        func_020520ec(a, b, c);
}
