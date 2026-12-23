typedef struct {
    char unk_000[0x4cc];
    unsigned char unk_4cc[4];
} WorkData;

extern WorkData *data_ov004_02293c30;
extern void func_ov004_021f7fa4(const unsigned char *src, unsigned char *dst);

void func_ov004_021f8850(const unsigned char *src) {
    func_ov004_021f7fa4(src, data_ov004_02293c30->unk_4cc);
}
