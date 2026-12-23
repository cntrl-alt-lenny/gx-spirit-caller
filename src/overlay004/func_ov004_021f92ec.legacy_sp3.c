typedef struct {
    char unk_00[0x14];
    int unk_14;
} Ov004_02293c3c;

extern void func_ov004_02200aac(int a, int b);
extern Ov004_02293c3c *data_ov004_02293c3c;

void func_ov004_021f92ec(int a) {
    func_ov004_02200aac(0, a);
    data_ov004_02293c3c->unk_14 = 0;
}
