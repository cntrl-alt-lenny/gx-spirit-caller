typedef struct {
    unsigned char pad_00[0x67];
    unsigned char unk_67;
} Struct_ov004_02293b20;

extern Struct_ov004_02293b20 *data_ov004_02293b20;

void func_ov004_021e7288(unsigned char value) {
    data_ov004_02293b20->unk_67 = value;
}
