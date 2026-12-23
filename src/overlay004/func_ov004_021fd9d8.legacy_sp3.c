typedef struct {
    char pad_000[0xa90];
    unsigned char unk_a90;
} Ov004Work;

extern Ov004Work *data_ov004_02293c6c;

extern void func_ov004_021fda38(void);
extern void func_ov004_021fbe2c(void);

int func_ov004_021fd9d8(void) {
    if (data_ov004_02293c6c->unk_a90 == 1 || data_ov004_02293c6c->unk_a90 == 0x1a ||
        data_ov004_02293c6c->unk_a90 == 0x1d) {
        func_ov004_021fda38();
        func_ov004_021fbe2c();
        data_ov004_02293c6c->unk_a90 = 2;
        return 1;
    }
    return 0;
}
