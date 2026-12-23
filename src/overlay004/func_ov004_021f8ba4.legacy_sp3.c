typedef struct {
    unsigned char unk_00[0x90];
    void *unk_90;
} Ov004Work02293c34;

extern Ov004Work02293c34 *data_ov004_02293c34;

extern void func_02087dcc(void **pp, int mask, int value);

void func_ov004_021f8ba4(int mask, int value) {
    func_02087dcc(&data_ov004_02293c34->unk_90, mask, value);
}
