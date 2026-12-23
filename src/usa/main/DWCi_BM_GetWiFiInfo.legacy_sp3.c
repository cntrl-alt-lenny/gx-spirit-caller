extern char data_0219d99c[];
extern char data_0219d9a1[];
extern char data_0219d9a6[];
extern char data_0219d9a8[];
extern void func_02094688(const void *src, void *dst, int n);

typedef struct {
    unsigned long long a;
    unsigned long long b;
    unsigned short info;
    char tail[2];
} Record;

void DWCi_BM_GetWiFiInfo(Record *rec) {
    func_02094688(data_0219d99c, rec, 6);
    rec->a &= 0x7ffffffffffULL;
    func_02094688(data_0219d9a1, &rec->b, 6);
    rec->b >>= 3;
    rec->b &= 0x7ffffffffffULL;
    func_02094688(data_0219d9a6, &rec->info, 2);
    rec->info >>= 6;
    rec->info &= 0x3ff;
    func_02094688(data_0219d9a8, rec->tail, 2);
}
