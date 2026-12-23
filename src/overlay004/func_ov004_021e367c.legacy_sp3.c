typedef struct {
    unsigned char pad0[0x16];
    unsigned char unk16;
} Ov004Data02293ac8;

extern Ov004Data02293ac8 *data_ov004_02293ac8;

void func_ov004_021e367c(unsigned char value) {
    data_ov004_02293ac8->unk16 = value;
}
