struct Arg;

extern void func_ov004_021fcc30(int a);
extern void func_ov004_021fcc10(int a);
extern void func_ov004_021fbaa4(void);
extern void func_ov004_021fc38c(struct Arg *arg);
extern int func_0209e91c(int arg, unsigned int index);

int func_ov004_021fc3bc(void) {
    int result;

    func_ov004_021fcc30(3);
    result = func_0209e91c((int)func_ov004_021fc38c, 0);
    if (result == 2) {
        return 1;
    }
    func_ov004_021fcc10(result);
    func_ov004_021fbaa4();
    return 0;
}
