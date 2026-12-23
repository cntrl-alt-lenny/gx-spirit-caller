extern void func_02094398(int unused0, int unused1, int unused2);

typedef struct {
    unsigned char padding[0xe7];
    unsigned char flag;
    unsigned char tail[0x18];
} Entry;

void func_020446d4(Entry *base, int index) {
    func_02094398(0, (int)&base[index], 0x100);
    base[index].flag = 0xff;
}
