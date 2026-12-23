struct Work {
    int unk0;
    unsigned long *flags;
};

extern struct Work *data_ov004_02293bb8;

extern int func_ov004_021fa81c(void);
extern void func_ov004_021e7958(int value);
extern void func_ov004_021ee96c(void);

void func_ov004_021ee05c(void) {
    if (func_ov004_021fa81c()) {
        return;
    }
    *data_ov004_02293bb8->flags &= 0xc1fffcff;
    func_ov004_021e7958((int)func_ov004_021ee96c);
}
