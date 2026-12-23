extern char *data_ov004_02293c88;
extern void func_0207d458(char *o, int p);
extern unsigned int func_020905dc(unsigned int mask);
extern unsigned int func_02090624(unsigned int mask);

void func_ov004_021ff8e4(int p) {
    unsigned int old = func_020905dc(1);
    if (p == 0) {
        return;
    }
    func_0207d458(data_ov004_02293c88, p);
    func_02090624(old);
}
