/* func_02073974: forward four arguments to func_020739d8 (plus two zeros),
 * then, if the handle in data_0219ee40 is set and func_020919f8 reports 0,
 * run func_020918f0 on it (the handle is re-read at each use). */
extern void *volatile data_0219ee40;
extern void func_020739d8(int a, int b, int c, int d, int e, int f);
extern int func_020919f8(void *h);
extern void func_020918f0(void *h);

void func_02073974(int a, int b, int c, int d) {
    func_020739d8(a, b, c, d, 0, 0);
    if (data_0219ee40 == 0) {
        return;
    }
    if (func_020919f8(data_0219ee40) == 0) {
        func_020918f0(data_0219ee40);
    }
}
