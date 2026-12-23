typedef struct {
    unsigned char pad_00[0x1a];
    unsigned char unk_1a;
} Ov004Work_021f7900;

extern Ov004Work_021f7900 *data_ov004_02293c28;

unsigned char func_ov004_021f7900(void) {
    return data_ov004_02293c28->unk_1a;
}
