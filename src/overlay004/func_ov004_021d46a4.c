extern int func_ov004_021c9d60(int a, int b);
extern int func_ov004_021d8798(void *ctx, int value, int flags);
extern void *func_0203268c(void);
extern void func_020332a4(void *obj, const unsigned short *src);
extern int func_02033318(void *self, int flag);
extern int func_02033344(void);
extern int func_02033354(void *p);
extern int func_ov004_021db874(unsigned char *src, unsigned short *dst);
extern int func_ov004_021db994(unsigned char *src, unsigned short *dst);
extern int data_ov004_022915e8[];
extern unsigned char data_02105989[];

struct Lang02104f4c {
    char pad[0xa3c];
    unsigned char lang : 3;
};
extern struct Lang02104f4c data_02104f4c;

void func_ov004_021d46a4(void *rec) {
    char *p = rec;
    int flag;
    unsigned short name[22];
    if (*(int *)(p + 0x38) != 0) {
        *(int *)(p + 0x38) = 0;
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag) {
        func_ov004_021d8798(data_ov004_022915e8, func_ov004_021c9d60(0, 20), 0);
        if (data_02104f4c.lang == 0) {
            func_ov004_021db874(data_02105989, name);
        } else {
            func_ov004_021db994(data_02105989, name);
        }
        func_020332a4(func_0203268c(), name);
        if (func_02033318(func_0203268c(), 1) < 0) {
            *(int *)(p + 0x30) = 39;
            *(int *)(p + 0x38) = 1;
            *(int *)(p + 0x3c) = 0;
        }
    }
    func_0203268c();
    if (func_02033344() != 0) {
        if (func_02033354(func_0203268c()) < 0) {
            *(int *)(p + 0x30) = 39;
            *(int *)(p + 0x38) = 1;
            *(int *)(p + 0x3c) = 0;
            return;
        }
        *(int *)(p + 0x30) = 15;
        *(int *)(p + 0x38) = 1;
        *(int *)(p + 0x3c) = 0;
    }
}
