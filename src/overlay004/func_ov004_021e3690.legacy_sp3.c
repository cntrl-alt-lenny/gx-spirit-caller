typedef struct {
    unsigned char pad0[0x16];
    signed char unk16;
} Ov004Data02293ac8;

extern Ov004Data02293ac8 *data_ov004_02293ac8;

void func_ov004_021e3690(signed char value) {
    if (data_ov004_02293ac8->unk16 == -1) {
        data_ov004_02293ac8->unk16 = value;
    }
}
