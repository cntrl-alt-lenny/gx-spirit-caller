typedef struct {
    unsigned char unk_00[0xe7];
    unsigned char unk_e7;
    unsigned char unk_e8[0x18];
} Ov004Entry02293c30;

extern Ov004Entry02293c30 *data_ov004_02293c30;

int func_ov004_021f86a8(int index) {
    return data_ov004_02293c30[index].unk_e7;
}
