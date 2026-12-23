typedef struct Entry {
    char unk_00[0x4];
    void *unk_04;
    char unk_08[0x38];
} Entry;

extern Entry *data_ov004_02293cec;
extern void func_ov004_021fe96c(void *queue, int value);

void func_ov004_02200aac(int idx, int value) {
    func_ov004_021fe96c(data_ov004_02293cec[idx].unk_04, value);
}
