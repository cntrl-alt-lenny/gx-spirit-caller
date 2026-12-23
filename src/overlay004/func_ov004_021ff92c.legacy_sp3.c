extern unsigned int func_020905dc(unsigned int mask);
extern unsigned int func_02090624(unsigned int mask);
extern void func_0207d458(char *o, int p);
extern char *data_ov004_02293c88;

void func_ov004_021ff92c(int *p) {
    unsigned int old = func_020905dc(1);
    int v = *p;

    if (v == 0) {
        return;
    }
    func_0207d458(data_ov004_02293c88, v);
    func_02090624(old);
    *p = 0;
}
