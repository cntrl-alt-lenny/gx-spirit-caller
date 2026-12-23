typedef struct {
    int unk0;
    short timer;
    unsigned short limit;
    unsigned char unk8;
    unsigned char active;
} Entry;

extern void func_ov004_02200aac(int index, int arg);

void func_ov004_021fea64(int arg, Entry *entry) {
    entry->timer++;
    if (entry->timer < entry->limit) {
        return;
    }
    entry->active = 0;
    func_ov004_02200aac(1, arg);
}
