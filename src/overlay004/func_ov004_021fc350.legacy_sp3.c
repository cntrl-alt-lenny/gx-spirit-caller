extern int func_0209f030(int a0);
extern void func_ov004_021fc31c(void *arg);
extern void func_ov004_021fcc10(int code);
extern void func_ov004_021fcc30(int state);

int func_ov004_021fc350(void) {
    int result;

    func_ov004_021fcc30(3);
    result = func_0209f030((int)func_ov004_021fc31c);
    if (result == 2) {
        return 1;
    }
    func_ov004_021fcc10(result);
    return 0;
}
