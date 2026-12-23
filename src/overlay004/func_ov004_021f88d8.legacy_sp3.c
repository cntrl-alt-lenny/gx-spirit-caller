typedef struct {
    unsigned char unk_000[0x4c0];
    unsigned char unk_4c0[4];
} Ov004Work02293c30;

extern Ov004Work02293c30 *data_ov004_02293c30;

extern void func_ov004_021f7fa4(unsigned char *src, unsigned char *dst);

void func_ov004_021f88d8(unsigned char *src) {
    func_ov004_021f7fa4(src, data_ov004_02293c30->unk_4c0);
}
