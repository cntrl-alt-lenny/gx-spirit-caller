typedef struct {
    char unk0[0x1e298];
    int unk1e298;
} Ov004_02293b54;

extern Ov004_02293b54 *data_ov004_02293b54;

void func_ov004_021e82e0(int value) {
    data_ov004_02293b54->unk1e298 = value;
}
