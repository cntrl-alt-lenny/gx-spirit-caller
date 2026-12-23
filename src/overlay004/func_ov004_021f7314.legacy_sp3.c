typedef struct {
    void *unk_00;
    unsigned char pad_04[0xc];
    unsigned short unk_10;
    unsigned short unk_12;
    unsigned char pad_14[0x6];
    unsigned char unk_1a;
} Ov004Work;

extern Ov004Work *data_ov004_02293c28;
extern void func_ov004_021fe224(void *obj, int index, int x, int y);

void func_ov004_021f7314(int value) {
    func_ov004_021fe224(data_ov004_02293c28->unk_00, -1,
                        data_ov004_02293c28->unk_10,
                        value + data_ov004_02293c28->unk_12);
    data_ov004_02293c28->unk_1a = value;
}
