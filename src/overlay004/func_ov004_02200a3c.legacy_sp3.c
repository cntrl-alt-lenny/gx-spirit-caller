typedef struct Entry {
    char unk_00[0x38];
    unsigned char unk_38;
    char unk_39[7];
} Entry;

extern Entry *data_ov004_02293cec;

void func_ov004_02200a3c(int idx, unsigned char value) {
    data_ov004_02293cec[idx].unk_38 = value;
}
