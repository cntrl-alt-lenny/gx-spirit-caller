extern void func_02094688(const void *src, void *dst, int size);

typedef struct {
    char unk_000[0x440];
    char unk_440[0xa7];
    unsigned char unk_4e7;
} Ov004Work_02293c30;

extern Ov004Work_02293c30 *data_ov004_02293c30;

void func_ov004_021f8aa0(const void *src) {
    func_02094688(src, data_ov004_02293c30->unk_440, 0x20);
    data_ov004_02293c30->unk_4e7 = 0;
}
