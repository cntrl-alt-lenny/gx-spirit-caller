typedef struct {
    unsigned char pad_000[0x4f6];
    unsigned char field_4f6;
} Work_02293c30;

extern Work_02293c30 *data_ov004_02293c30;

void func_ov004_021f8ad8(unsigned char value) {
    data_ov004_02293c30->field_4f6 = value;
}
