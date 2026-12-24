extern void func_ov000_021acd6c(unsigned int v);
extern unsigned func_ov000_021acd8c(void);
extern void func_ov000_021ace18(int arg);
extern int func_ov000_021ad308(void);
extern unsigned func_ov000_021ad3a4(void);
extern void func_ov000_021af304(void);
extern void func_ov000_021af334(void);

int func_ov000_021b2360(unsigned *p) {
    if (p[0] == 0) {
        if (func_ov000_021acd8c()) {
            func_ov000_021acd6c(0);
            func_ov000_021ace18(0);
        }
        if (func_ov000_021ad3a4() == 0) {
            func_ov000_021ad308();
            func_ov000_021af304();
        }
    } else if (func_ov000_021ad3a4()) {
        func_ov000_021af334();
    }
    return 1;
}
