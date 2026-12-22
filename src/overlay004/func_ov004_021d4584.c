extern void *func_0203268c(void);
extern void func_020332a4(void *o, const unsigned short *src);
extern int func_02033318(void *self, int flag);
extern int func_02033344(void);
extern int func_02033354(void *p);
extern int func_ov004_021c9d60(int a, int b);
extern int func_ov004_021d8798(void *ctx, int value, int flags);
extern int func_ov004_021db874(unsigned char *src, unsigned short *dst);
extern int func_ov004_021db994(unsigned char *src, unsigned short *dst);
typedef struct {
    char pad[0xa3c];
    unsigned char lang:3;
    unsigned char rest:5;
} Settings;
extern Settings data_02104f4c;
extern int data_ov004_022915e8[];
extern unsigned char data_02105989[];

static inline int take_flag(char *self) {
    if (*(int *)(self + 0x38) != 0) {
        *(int *)(self + 0x38) = 0;
        return 1;
    }
    return 0;
}

int func_ov004_021d4584(char *self) {
    unsigned short name[0x16];

    if (take_flag(self)) {
        func_ov004_021d8798(data_ov004_022915e8, func_ov004_021c9d60(0, 0x14), 0);
        if (data_02104f4c.lang == 0) {
            func_ov004_021db874(data_02105989, name);
        } else {
            func_ov004_021db994(data_02105989, name);
        }
        func_020332a4(func_0203268c(), name);
        if (func_02033318(func_0203268c(), 1) < 0) {
            *(int *)(self + 0x30) = 0x27;
            *(int *)(self + 0x38) = 1;
            *(int *)(self + 0x3c) = 0;
            return 0;
        }
    }
    func_0203268c();
    {
        int r = func_02033344();
        if (r == 0) return r;
    }
    if (func_02033354(func_0203268c()) < 0) {
        *(int *)(self + 0x30) = 0x27;
        *(int *)(self + 0x38) = 1;
        *(int *)(self + 0x3c) = 0;
        return 0;
    }
    *(int *)(self + 0x30) = 0xf;
    *(int *)(self + 0x38) = 1;
    *(int *)(self + 0x3c) = 0;
    return 0;
}
