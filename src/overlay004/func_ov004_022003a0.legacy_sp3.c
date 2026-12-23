typedef struct {
    unsigned char unk_0[0x808];
    void *unk_808;
} Work;

extern Work *data_ov004_02293cb0;

extern void func_ov004_02200aa0(int index, void *entry);
extern void func_ov004_021ff92c(Work **work);

void func_ov004_022003a0(void) {
    func_ov004_02200aa0(1, data_ov004_02293cb0->unk_808);
    func_ov004_021ff92c(&data_ov004_02293cb0);
}
