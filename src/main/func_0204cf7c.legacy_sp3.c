#include <nitro/os_time.h>

typedef struct {
    void *store;
    char pad4[0x9];
    unsigned char count;
    char pad0e[0x16 - 0xe];
    unsigned char f16;
    char pad17[0xf4 - 0x17];
    int ids[1];
    char pad_f8[0x1a5 - 0xf8];
    unsigned char cur;
    char pad1a6[0x1bc - 0x1a6];
    int f1bc;
    char pad1c0[0x1c8 - 0x1c0];
    int f1c8;
    int f1cc;
    int f1d0;
    char pad1d4[0x2fc - 0x1d4];
    char *table;
    int pad300;
    unsigned char slots[0x40];
    int total;
} Single;
typedef struct {
    int id;
    int type;
    char text[0x100];
    char other[0x100];
    int x;
    int y;
} Entry;
extern Single *DwcMatch_GetWork(void);
extern void *DwcLogin_GetUserData(void);
extern int DWC_GetGsProfileId(void *self, void *entry);
extern int func_02053164(void *friendData);
extern int Gp_GetBuddyIndex(void *a0, int a1, int *out);
extern int Gp_GetBuddyStatus(void *self, int index, Entry *out);
extern int Dwc_ReadDelimitedValue(char *key, char *out, char *text, int sep);
extern long strtoul(char *str, char **endptr, int base);
extern int func_0204d284(int a, int b);
extern char data_020ff9c8[], data_020ff9cc[], data_020ff9d0[];

int func_0204cf7c(int a, int b, int c) {
    int id;
    int start;
    int first;
    int looped;
    int i;
    int r;
    char n3[2];
    char n2[6];
    int idx;
    char n1[12];
    Entry entry;
    long long t;
    Single *s;
    Single *s1;
    Single *s2;
    Single *s3;
    void *ctx;
    int k;

    if (b != 0) {
        start = DwcMatch_GetWork()->cur;
    } else if (DwcMatch_GetWork()->cur >= DwcMatch_GetWork()->total - 1) {
        start = 0;
    } else {
        start = DwcMatch_GetWork()->cur + 1;
    }
    looped = 0;
    first = (b == 0);
    for (;;) {
        if (first != 0 || looped != 0) {
            DwcMatch_GetWork()->cur++;
            if (DwcMatch_GetWork()->cur >= DwcMatch_GetWork()->total) {
                DwcMatch_GetWork()->cur = 0;
            }
        }
        if (looped != 0 && start == DwcMatch_GetWork()->cur) {
            DwcMatch_GetWork()->f1c8 = 0xbb8;
            s = DwcMatch_GetWork();
            t = OS_GetTick();
            s->f1cc = (int)t;
            s->f1d0 = (int)(t >> 32);
            DwcMatch_GetWork()->f1bc = 0;
            return 0;
        }
        looped = 1;
        ctx = DwcLogin_GetUserData();
        s1 = DwcMatch_GetWork();
        s2 = DwcMatch_GetWork();
        s3 = DwcMatch_GetWork();
        id = DWC_GetGsProfileId(ctx, s1->table + s2->slots[s3->cur] * 12);
        if (id == 0 || id == -1) continue;
        if (func_02053164(DwcMatch_GetWork()->table + DwcMatch_GetWork()->slots[DwcMatch_GetWork()->cur] * 12) == 0) continue;
        for (i = 1; i <= DwcMatch_GetWork()->count; i++) {
            if (id == DwcMatch_GetWork()->ids[i]) break;
        }
        if (i <= DwcMatch_GetWork()->count) continue;
        r = Gp_GetBuddyIndex(DwcMatch_GetWork()->store, id, &idx);
        if ((r | Gp_GetBuddyStatus(DwcMatch_GetWork()->store, idx, &entry)) != 0) continue;
        if (entry.type != 4) continue;
        i = Dwc_ReadDelimitedValue(data_020ff9c8, n1, entry.text, 0x2f);
        r = Dwc_ReadDelimitedValue(data_020ff9cc, n2, entry.text, 0x2f);
        k = Dwc_ReadDelimitedValue(data_020ff9d0, n3, entry.text, 0x2f);
        if (i <= 0 || r <= 0 || k <= 0) continue;
        if (strtoul(n1, 0, 10) != 3) continue;
        if (strtoul(n2, 0, 10) != DwcMatch_GetWork()->f16) continue;
        if (id == c) a = 1;
        return func_0204d284(id, a);
    }
}
