typedef struct {
    unsigned char pad_00[0x19];
    unsigned char unk_19;
} Ov004State_02293ac8;

extern Ov004State_02293ac8 *data_ov004_02293ac8;

int func_ov004_021e3650(void) {
    if (data_ov004_02293ac8 == 0) {
        return 1;
    }
    return data_ov004_02293ac8->unk_19 == 0;
}
