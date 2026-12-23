typedef struct Entry {
    unsigned char items[0x20][0x10];
    unsigned char list200[8];
    int x208;
    unsigned char pad20c[4];
    unsigned char list210[8];
    int x218;
    unsigned char pad21c[4];
    void *x220;
    void *x224;
} Entry;

extern Entry *data_ov004_02293c74;

extern void *func_ov004_021ff97c(int size, int align);
extern void *func_ov004_021fe9f0(int count, void *start, int stride);
extern void *func_ov004_022002c4(void);
extern int func_ov004_022002f8(int a, int b);
extern void func_ov004_02200204(void *a, void *b);
extern void func_ov004_02200214(void *a, void *b);

void func_ov004_021fe6d4(void) {
    int i;

    data_ov004_02293c74 = func_ov004_021ff97c(0x450, 4);
    for (i = 0; i < 2; i++) {
        data_ov004_02293c74[i].x224 = func_ov004_021fe9f0(0x20, &data_ov004_02293c74[i], 0x10);
        data_ov004_02293c74[i].x220 = func_ov004_022002c4();
        data_ov004_02293c74[i].x208 = func_ov004_022002f8(i, 0x40);
        data_ov004_02293c74[i].x218 = func_ov004_022002f8(i, 0x7f) + 8;
        func_ov004_02200204(data_ov004_02293c74[i].x220, data_ov004_02293c74[i].list200);
        func_ov004_02200214(data_ov004_02293c74[i].x220, data_ov004_02293c74[i].list210);
    }
}
