typedef struct { char p0[0xeb4]; unsigned int flags; } Ctx;

extern int data_ov004_022915e8[];
extern void *func_0203268c(void);
/* returns a value: the caller tests r0 */
extern int func_020334c0(void *p);
extern int func_ov004_021c9d60(int a, int b);
extern int func_ov004_021d3d2c(void *rec, int flags);
extern int func_ov004_021d8798(void *rec, int text, int flags);

void func_ov004_021d5638(void *selfv) {
    char *self = (char *)selfv;
    int flag;
    if (*(int *)(self + 0x38) != 0) {
        *(int *)(self + 0x38) = 0;
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag) {
        func_ov004_021d8798(data_ov004_022915e8, func_ov004_021c9d60(0, 0x17), 0);
    }
    if (func_020334c0(func_0203268c()) == 0) return;
    if (((Ctx *)func_0203268c())->flags & 0x100 ? 1 : 0) {
        func_ov004_021d3d2c(self, 2);
        ((Ctx *)func_0203268c())->flags &= ~0x100;
    }
    func_ov004_021d8798(data_ov004_022915e8, func_ov004_021c9d60(0, 0x18), 2);
    *(int *)(self + 0x30) = 0x29;
    *(int *)(self + 0x38) = 1;
    *(int *)(self + 0x3c) = 0;
}
