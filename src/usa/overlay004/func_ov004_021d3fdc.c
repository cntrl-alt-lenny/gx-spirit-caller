extern void func_02001d48(int arg);
extern void *func_02032638(void);
extern int func_020331b8(int *self);
extern int func_ov004_021d86ac(void *a, char *b, int c);
extern int data_02103fcc[];
typedef struct { unsigned int pad; unsigned int mode:3; unsigned int rest:29; } Settings;
extern Settings data_02104e6c;
extern int data_ov004_02291388[];
extern char data_ov004_02209d34[];

static inline int take_flag(char *self) {
    if (*(int *)(self + 0x38) != 0) {
        *(int *)(self + 0x38) = 0;
        return 1;
    }
    return 0;
}
static inline int busy(void) {
    if (data_ov004_02291388[0] != 0) return 1;
    return 0;
}
int func_ov004_021d3fdc(char *self) {
    if (take_flag(self) != 0 && data_02103fcc[13] == 1) {
        func_02001d48(1);
        func_ov004_021d86ac(data_ov004_02291388, data_ov004_02209d34, 0x12);
        func_02001d48(data_02104e6c.mode);
    }
    int flag;
    if (data_ov004_02291388[0] != 0) flag = 1;
    else flag = 0;
    if (flag) return flag;
    {
        if (func_020331b8(func_02032638()) == 1) {
            *(int *)(self + 0x30) = 3;
            *(int *)(self + 0x38) = 1;
            *(int *)(self + 0x3c) = 0;
            return 0;
        } else {
            *(int *)(self + 0x30) = 2;
            *(int *)(self + 0x38) = 1;
            *(int *)(self + 0x3c) = 0;
            return 0;
        }
    }
}



