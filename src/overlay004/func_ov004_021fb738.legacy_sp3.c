extern void func_ov004_021fae20(int state);
extern int func_020a3afc(void *arg);
extern int func_ov004_021fb664(void *arg);
extern void func_02093bfc(void);

void func_ov004_021fb738(void *a, void *b) {
    func_ov004_021fae20(2);
    if (func_020a3afc(b)) {
        func_ov004_021fae20(7);
        return;
    }
    if (func_ov004_021fb664(a)) {
        return;
    }
    func_02093bfc();
}
