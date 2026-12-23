extern int func_02088ffc(int idx);
extern int func_02089714(int e, int n, int b, int c, int d);
extern int func_02088f84(int a, int p, int n, int z);
extern void func_02092800(int p, int n);

int func_02089e78(int a0, int a1, int a2, int a3, int a4)
{
    int n;
    int p;
    n = func_02088ffc(a0);
    if (n == 0) {
        return 0;
    }
    if (a4 == 0) {
        return 0;
    }
    p = func_02089714(a4, n + 0x20, a1, a2, a3);
    if (p == 0) {
        return 0;
    }
    if (n != func_02088f84(a0, p, n, 0)) {
        return 0;
    }
    func_02092800(p, n);
    return p;
}
