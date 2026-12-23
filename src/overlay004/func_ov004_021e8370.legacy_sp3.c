typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 buffer[0x1e298];
    void *arg;
    void *task;
    u8 flag0;
    u8 flag1;
} Work;

typedef struct {
    u32 unk0;
    void *text0;
    void *text1;
    u32 unkC;
    u32 unk10;
    u32 unk14;
    u8 language;
} Params;

extern const Params data_ov004_0220a87c;
extern Work *data_ov004_02293b54;
extern void *data_ov004_02293b5c;
extern void func_02093bfc(void);
extern u8 func_ov004_021e78d0(void);
extern void *func_ov004_021e7f04(void *table, int index);
extern void func_ov004_021e800c(void);
extern int func_ov004_021fd9d8(void);
extern void func_ov004_021fdbd8(void *work, Params *params);
extern void *func_ov004_021ff9a0(u32 size, int align);
extern void *func_ov004_02200b60(int a, void (*func)(void), int c, int d);

void func_ov004_021e8370(void *arg) {
    data_ov004_02293b54 = func_ov004_021ff9a0(0x1e2a4, 0x20);
    data_ov004_02293b54->arg = arg;
    data_ov004_02293b54->flag0 = 0;
    data_ov004_02293b54->flag1 = 0;
    {
        Params params = data_ov004_0220a87c;

        params.text0 = func_ov004_021e7f04(data_ov004_02293b5c, 0);
        params.text1 = func_ov004_021e7f04(data_ov004_02293b5c, 1);
        params.language = func_ov004_021e78d0() + 0x31;
        func_ov004_021fdbd8(data_ov004_02293b54, &params);
    }
    if (func_ov004_021fd9d8() == 0) {
        func_02093bfc();
    }
    data_ov004_02293b54->task = func_ov004_02200b60(0, func_ov004_021e800c, 0, 0x78);
}
