typedef struct {
    char pad_000[0x648];
    unsigned short unk_648;
    char pad_64a[0xac8 - 0x64a];
    int unk_ac8;
} Ov004Work;

extern Ov004Work *data_ov004_02293c6c;

extern void func_ov004_021fb790(int a, int b);

void func_ov004_021fd440(void) {
    func_ov004_021fb790(data_ov004_02293c6c->unk_ac8, data_ov004_02293c6c->unk_648);
}
