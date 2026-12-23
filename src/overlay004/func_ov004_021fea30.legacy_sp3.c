typedef struct {
    unsigned short id;
    unsigned char unk2;
    unsigned char unk3;
} Entry;

extern void *func_ov004_021ff9a0(int size, int align);

void func_ov004_021fea30(int index) {
    Entry *entry = (Entry *)func_ov004_021ff9a0(((index + 1) << 2) + 8, 4);
    entry->id = index + 1;
    entry->unk2 = 0;
    entry->unk3 = 0;
}
