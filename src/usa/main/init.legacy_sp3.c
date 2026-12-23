typedef struct {
    unsigned long long a;
    unsigned long long b;
    unsigned short info;
    unsigned short counter;
} Record;
extern int DWCi_AUTH_GetNewWiFiInfo(Record *rec);
extern void *DWCi_BACKUPlConvWifiInfo(Record *rec);
extern void MIi_CpuClear16(int unused0, int unused1, int unused2);
extern void func_02094688(const void *src, void *dst, int n);

typedef struct { unsigned char pad[0xe7]; unsigned char flag; unsigned char tail[0x18]; } Entry;
int init(Entry *base) {
    Record rec;
    void *source;
    int i;
    MIi_CpuClear16(0, (int)base, 0x400);
    for (i = 0; i < 3; i++) {
        base[i].flag = 0xff;
    }
    DWCi_AUTH_GetNewWiFiInfo(&rec);
    source = DWCi_BACKUPlConvWifiInfo(&rec);
    for (i = 0; i < 2; i++) {
        func_02094688(source, (unsigned char *)base + 0xf0, 0xe);
        base++;
    }
    return 0;
}

