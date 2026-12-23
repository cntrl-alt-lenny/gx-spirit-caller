extern void *data_ov004_02293c88;
/* The callee's C definition is void, but its tail call's r0 is used here. */
extern void *func_0207d494(void *p, int size, int align);
extern unsigned int func_020905dc(unsigned int mask);
extern unsigned int func_02090624(unsigned int mask);
extern void func_02093bfc(void);

void *func_ov004_021ff9a0(int size, int align) {
    void *ptr;
    unsigned int old;

    old = func_020905dc(1);
    ptr = func_0207d494(data_ov004_02293c88, size, align);
    if (ptr == 0) {
        func_02093bfc();
    }
    func_02090624(old);
    return ptr;
}
