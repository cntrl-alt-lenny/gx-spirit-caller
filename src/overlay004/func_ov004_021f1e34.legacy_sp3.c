typedef struct {
    unsigned char pad_00[0xf6];
    unsigned char field_f6;
} Sub_021f8b00;

typedef struct {
    unsigned char pad_00[0x43];
    unsigned char field_43;
} Work_02293bd4;

extern Work_02293bd4 *data_ov004_02293bd4;

extern Sub_021f8b00 *func_ov004_021f8b00(void);
extern void func_ov004_021f8ad8(unsigned char value);
extern void func_ov004_021f1728(void);

void func_ov004_021f1e34(unsigned char value) {
    int current = func_ov004_021f8b00()->field_f6;
    if (current == value) {
        return;
    }
    data_ov004_02293bd4->field_43 = value;
    func_ov004_021f8ad8(value);
    func_ov004_021f1728();
}
