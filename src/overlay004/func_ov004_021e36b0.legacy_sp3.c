typedef struct {
    char unk_00[0x16];
    signed char unk_16;
} Ov004State_02293ac8;

extern Ov004State_02293ac8 *data_ov004_02293ac8;

int func_ov004_021e36b0(void) {
    return data_ov004_02293ac8->unk_16;
}
