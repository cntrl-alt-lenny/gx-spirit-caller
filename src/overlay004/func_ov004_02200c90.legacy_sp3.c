typedef struct Entry {
    void *unk_00;
    void *unk_04;
    void *unk_08;
    char unk_0c[0x10];
    unsigned char unk_1c;
    char unk_1d[3];
    char unk_20[0x10];
    unsigned char unk_30;
    char unk_31[3];
    int unk_34;
    unsigned char unk_38;
    char unk_39[3];
    void *unk_3c;
} Entry;

extern Entry *data_ov004_02293cec;
extern unsigned char data_ov004_02209a58[];
extern void *func_ov004_021ff9a0(int size, int align);
extern void *func_ov004_021fe9f0(int count, void *base, int stride);
extern void *func_ov004_021fea30(int count);
extern void *func_ov004_022002c4(void);
extern void func_ov004_02200204(void *node, void *arg);
extern void func_ov004_02200214(void *node, void *arg);

void func_ov004_02200c90(void) {
    int i;

    data_ov004_02293cec = func_ov004_021ff9a0(0x80, 4);
    for (i = 0; i < 2; i++) {
        data_ov004_02293cec[i].unk_34 = data_ov004_02209a58[i];
        data_ov004_02293cec[i].unk_3c = func_ov004_021ff9a0(data_ov004_02209a58[i] * 0x14, 4);
        data_ov004_02293cec[i].unk_00 = func_ov004_021fe9f0(data_ov004_02209a58[i], data_ov004_02293cec[i].unk_3c, 0x14);
        data_ov004_02293cec[i].unk_04 = func_ov004_021fea30(data_ov004_02209a58[i]);
        data_ov004_02293cec[i].unk_08 = func_ov004_022002c4();
        data_ov004_02293cec[i].unk_1c = 0;
        data_ov004_02293cec[i].unk_30 = 0xff;
        func_ov004_02200204(data_ov004_02293cec[i].unk_08, data_ov004_02293cec[i].unk_0c);
        func_ov004_02200214(data_ov004_02293cec[i].unk_08, data_ov004_02293cec[i].unk_20);
        data_ov004_02293cec[i].unk_38 = 1;
    }
}
