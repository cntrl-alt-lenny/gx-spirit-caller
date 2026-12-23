typedef unsigned char u8;
typedef unsigned short u16;

typedef struct CharBlock {
    struct CharBlock *prev;
    struct CharBlock *next;
    u16 pos;
    u16 count;
} CharBlock;

typedef struct {
    u8 unused[0x180];
    CharBlock head;
    CharBlock tail;
    void *list;
    void *pool;
} CharScreen;

extern CharScreen *data_ov004_02293cb4;

extern void *func_ov004_021ff97c(int size, int align);
extern void *func_ov004_021fe9f0(int count, void *items, int size);
extern void *func_ov004_022002c4(void);
extern void func_ov004_02200204(void *list, CharBlock *block);
extern void func_ov004_02200214(void *list, CharBlock *block);

void func_ov004_02200680(void) {
    int i;

    data_ov004_02293cb4 = func_ov004_021ff97c(0x340, 4);
    for (i = 0; i < 2; i++) {
        data_ov004_02293cb4[i].pool = func_ov004_021fe9f0(0x20, &data_ov004_02293cb4[i], 0xc);
        data_ov004_02293cb4[i].list = func_ov004_022002c4();
        data_ov004_02293cb4[i].head.pos = 0x300;
        data_ov004_02293cb4[i].tail.pos = 0x400;
        func_ov004_02200204(data_ov004_02293cb4[i].list, &data_ov004_02293cb4[i].head);
        func_ov004_02200214(data_ov004_02293cb4[i].list, &data_ov004_02293cb4[i].tail);
    }
}
