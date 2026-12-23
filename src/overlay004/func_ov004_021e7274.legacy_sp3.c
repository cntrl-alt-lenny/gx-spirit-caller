typedef struct {
    unsigned char unk_00[0x68];
    unsigned char unk_68;
} Ov004State;

extern Ov004State *data_ov004_02293b20;

void func_ov004_021e7274(unsigned char value) {
    data_ov004_02293b20->unk_68 = value;
}
