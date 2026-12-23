typedef struct {
    char unk_00[0x18];
    unsigned char unk_18;
} Ov004State_02293ac8;

extern Ov004State_02293ac8 *data_ov004_02293ac8;

void func_ov004_021e3620(void) {
    data_ov004_02293ac8->unk_18 = 1;
}
