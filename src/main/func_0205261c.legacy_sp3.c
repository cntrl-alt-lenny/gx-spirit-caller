/* func_0205261c -> src/main/func_0205261c.legacy_sp3.c (mwcc 1.2/sp4) */
extern void *data_0219e3ec;
extern void  func_02052160(int self, int, int);
extern void  func_02052218(int, int, int);

void func_0205261c(int a, int b, int c, int d) {
    (void)a;
    if (data_0219e3ec == 0) return;
    if (b == 0) return;
    if (c == 0) return;
    if (d != 0)
        func_02052218(a, b, c);
    else
        func_02052160(a, b, c);
}
