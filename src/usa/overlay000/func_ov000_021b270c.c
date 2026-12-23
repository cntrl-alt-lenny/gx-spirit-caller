extern int func_ov000_021af390(void);
extern void func_ov000_021af4f4(int index, int side);

int func_ov000_021b270c(int *p) {
    if (func_ov000_021af390())
        return 0;
    func_ov000_021af4f4(p[0], p[1]);
    return 1;
}
