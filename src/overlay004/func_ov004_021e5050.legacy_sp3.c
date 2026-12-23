typedef struct {
    char pad_000[0x11f];
    signed char unk_11f;
} Data_ov004_02293b1c;

extern Data_ov004_02293b1c *data_ov004_02293b1c;
extern void func_ov004_021e4a10(int a, int b);

void func_ov004_021e5050(int a) {
    if (a == data_ov004_02293b1c->unk_11f) {
        return;
    }
    func_ov004_021e4a10(a, 1);
    func_ov004_021e4a10(data_ov004_02293b1c->unk_11f, 0);
    data_ov004_02293b1c->unk_11f = a;
}
