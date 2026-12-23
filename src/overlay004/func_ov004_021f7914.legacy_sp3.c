typedef struct {
    void *unk_00;
    unsigned char pad_04[0x8];
    void *unk_0c;
} Ov004Work;

extern Ov004Work *data_ov004_02293c28;
extern void func_ov004_02200aa0(int index, void *obj);
extern void func_ov004_021fe484(void *obj);
extern void func_ov004_021ff92c(Ov004Work **ptr);

void func_ov004_021f7914(void) {
    func_ov004_02200aa0(0, data_ov004_02293c28->unk_0c);
    func_ov004_021fe484(data_ov004_02293c28->unk_00);
    func_ov004_021ff92c(&data_ov004_02293c28);
}
