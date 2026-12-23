typedef struct {
    void *unk_00;
    void *unk_04;
    void *unk_08;
    unsigned char unk_0c[0x34];
} Entry;

extern Entry *data_ov004_02293cec;
extern void func_ov004_022002a0(void *p);
extern void func_ov004_021fe9cc(void *p);
extern void func_ov004_021ff92c(Entry **p);

void func_ov004_02200c44(void) {
    int i;

    for (i = 0; i < 2; i++) {
        func_ov004_022002a0(data_ov004_02293cec[i].unk_08);
        func_ov004_021fe9cc(data_ov004_02293cec[i].unk_00);
    }
    func_ov004_021ff92c(&data_ov004_02293cec);
}
