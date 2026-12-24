extern void func_ov000_021ace4c(unsigned int v);
extern unsigned func_ov000_021ace6c(void);
extern void func_ov000_021acef8(int arg);
extern int func_ov000_021ad3e8(void);
extern unsigned func_ov000_021ad484(void);
extern void func_ov000_021af3f0(void);
extern void func_ov000_021af420(void);

int func_ov000_021b244c(unsigned *p) {
    if (p[0] == 0) {
        if (func_ov000_021ace6c()) {
            func_ov000_021ace4c(0);
            func_ov000_021acef8(0);
        }
        if (func_ov000_021ad484() == 0) {
            func_ov000_021ad3e8();
            func_ov000_021af3f0();
        }
    } else if (func_ov000_021ad484()) {
        func_ov000_021af420();
    }
    return 1;
}
