typedef struct {
    char pad0[0x4];
    unsigned long *unk4;
    char unk8[0x15 - 0x8];
    unsigned char unk15;
} Work;

typedef void (*Handler)(void *arg);

typedef struct {
    Handler fn[5];
} HandlerTable;

extern HandlerTable data_ov004_022095a4;
extern Work *data_ov004_02293bbc;

extern int func_ov004_021fa81c(void);
extern void func_ov004_021e78e0(int *a, int *b);
extern void func_ov004_021e7958(void (*fn)(void));
extern void func_ov004_021ef138(void);
extern void func_ov004_021ef714(void);

void func_ov004_021eeed8(void) {
    HandlerTable table = data_ov004_022095a4;
    int index;

    if (func_ov004_021fa81c() != 0) {
        return;
    }
    if (data_ov004_02293bbc->unk15 == 0) {
        *data_ov004_02293bbc->unk4 &= 0xc1fffcff;
        func_ov004_021e7958(func_ov004_021ef714);
        return;
    }
    func_ov004_021e78e0(&index, 0);
    table.fn[index](data_ov004_02293bbc->unk8);
    func_ov004_021e7958(func_ov004_021ef138);
}
