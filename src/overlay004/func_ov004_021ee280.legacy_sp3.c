typedef struct {
    char pad0[0x4];
    unsigned long *unk4;
    char unk8[0x2a - 0x8];
    unsigned char unk2a;
} Work;

typedef void (*Handler)(void *arg);

typedef struct {
    Handler fn[2];
} HandlerTable;

extern HandlerTable data_ov004_02209554;
extern Work *data_ov004_02293bb8;

extern int func_ov004_021fa81c(void);
extern void func_ov004_021e78e0(int *a, int *b);
extern void func_ov004_021e7958(void (*fn)(void));
extern void func_ov004_021ee524(void);
extern void func_ov004_021ee96c(void);

void func_ov004_021ee280(void) {
    HandlerTable table = data_ov004_02209554;
    int index;

    if (func_ov004_021fa81c() != 0) {
        return;
    }
    if (data_ov004_02293bb8->unk2a == 0) {
        *data_ov004_02293bb8->unk4 &= 0xc1fffcff;
        func_ov004_021e7958(func_ov004_021ee96c);
        return;
    }
    func_ov004_021e78e0(&index, 0);
    table.fn[index](data_ov004_02293bb8->unk8);
    func_ov004_021e7958(func_ov004_021ee524);
}
