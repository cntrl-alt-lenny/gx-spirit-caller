typedef struct {
    unsigned char unk_00[0x60];
    unsigned char unk_60;
} Ov004State;

extern Ov004State *data_ov004_02293b20;

unsigned char func_ov004_021e72b0(void) {
    return data_ov004_02293b20->unk_60;
}
