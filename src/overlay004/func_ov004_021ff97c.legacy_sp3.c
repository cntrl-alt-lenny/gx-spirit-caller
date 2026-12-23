extern void *func_ov004_021ff9a0(int size, int arg1);
extern void func_020945f4(void *dst, int val, int size);

void *func_ov004_021ff97c(int size, int arg1) {
    void *p = func_ov004_021ff9a0(size, arg1);
    func_020945f4(p, 0, size);
    return p;
}
