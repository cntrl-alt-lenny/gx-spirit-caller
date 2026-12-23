extern void MIi_CpuClear16(int unused0, int unused1, int unused2);

typedef struct {
    unsigned char padding[0xe7];
    unsigned char flag;
    unsigned char tail[0x18];
} Entry;

void initPage(Entry *base, int index) {
    MIi_CpuClear16(0, (int)&base[index], 0x100);
    base[index].flag = 0xff;
}
