typedef struct {
    unsigned short total;
    unsigned char unk2;
    unsigned char count;
    char *items[1];
} List;

typedef struct {
    char entries[8][0xc];
    List *list;
} Data02293b50;

extern Data02293b50 *data_ov004_02293b50;
extern void *func_ov004_021ff9a0(int size, int align);
extern List *func_ov004_021fe9f0(int count, char *base, int stride);

void func_ov004_021e7fc8(void) {
    data_ov004_02293b50 = func_ov004_021ff9a0(0x64, 4);
    data_ov004_02293b50->list =
        func_ov004_021fe9f0(8, data_ov004_02293b50->entries[0], 0xc);
}
