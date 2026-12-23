typedef struct {
    void *unk0[2];
    void *unk8;
    unsigned char padC[0x4];
    int unk10;
} Ov004Data02293ac8;

extern Ov004Data02293ac8 *data_ov004_02293ac8;

extern void func_ov004_02200aac(int idx, int value);
extern void func_ov004_021fe484(void *obj);
extern void func_ov004_021ff92c(Ov004Data02293ac8 **ptr);

void func_ov004_021e3234(int value) {
    int i;

    func_ov004_02200aac(0, value);
    if (data_ov004_02293ac8->unk10 != 0) {
        func_ov004_02200aac(0, data_ov004_02293ac8->unk10);
    }
    for (i = 0; i < 2; i++) {
        if (data_ov004_02293ac8->unk0[i] != 0) {
            func_ov004_021fe484(data_ov004_02293ac8->unk0[i]);
        }
    }
    func_ov004_021fe484(data_ov004_02293ac8->unk8);
    func_ov004_021ff92c(&data_ov004_02293ac8);
}
