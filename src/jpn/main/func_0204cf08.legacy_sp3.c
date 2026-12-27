#include "../game/match_record.h"

typedef struct {
    void *store;
    char pad4[0x9];
    unsigned char count;
    char pad0e[0x16 - 0xe];
    unsigned char f16;
    char pad17[0xf4 - 0x17];
    int ids[1];
    char pad_f8[0x19d - 0xf8];
    unsigned char cur;
    char pad19e[0x1b4 - 0x19e];
    int f1b4;
    char pad1b8[0x1c0 - 0x1b8];
    int f1c0;
    int f1c4;
    int f1c8;
    char pad1cc[0x2f4 - 0x1cc];
    char *table;
    int pad2f8;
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
extern int DwcLogin_GetUserData(void);
extern int DWC_GetGsProfileId(int context, void *entry);
extern int func_020530f0(void *p);
extern int Gp_GetBuddyIndex(void *a0, int a1, int *out);
extern int Gp_GetBuddyStatus(void *a0, int id, Entry *out);
extern int Dwc_ReadDelimitedValue(char *key, char *out, char *text, int sep);
extern long strtoul(char *s, char **end, int base);
extern long long OS_GetTick(void);
extern int func_0204d210(int a, int b);
extern char data_020ff8e8[], data_020ff8ec[], data_020ff8f0[];

int func_0204cf08(int a, int b, int c) {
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
    int ctx;
    int k;

    if (b != 0) {
        start = DwcMatch_GetWork()->unk19d;
    } else if (DwcMatch_GetWork()->unk19d >= DwcMatch_GetWork()->unk33c - 1) {
        start = 0;
    } else {
        start = DwcMatch_GetWork()->unk19d + 1;
    }
    looped = 0;
    first = (b == 0);
    for (;;) {
        if (first != 0 || looped != 0) {
            DwcMatch_GetWork()->unk19d++;
            if (DwcMatch_GetWork()->unk19d >= DwcMatch_GetWork()->unk33c) {
                DwcMatch_GetWork()->unk19d = 0;
            }
        }
        if (looped != 0 && start == DwcMatch_GetWork()->unk19d) {
            DwcMatch_GetWork()->unk1c0 = 0xbb8;
            s = (Single *)DwcMatch_GetWork();
            t = OS_GetTick();
            s->f1c4 = (int)t;
            s->f1c8 = (int)(t >> 32);
            DwcMatch_GetWork()->unk1b4 = 0;
            return 0;
        }
        looped = 1;
        ctx = DwcLogin_GetUserData();
        s1 = (Single *)DwcMatch_GetWork();
        s2 = (Single *)DwcMatch_GetWork();
        s3 = (Single *)DwcMatch_GetWork();
        id = DWC_GetGsProfileId(ctx, s1->table + s2->slots[s3->cur] * 12);
        if (id == 0 || id == -1) continue;
        if (func_020530f0(((Single *)DwcMatch_GetWork())->table + ((Single *)DwcMatch_GetWork())->slots[DwcMatch_GetWork()->unk19d] * 12) == 0) continue;
        for (i = 1; i <= DwcMatch_GetWork()->count; i++) {
            if (id == DwcMatch_GetWork()->unkf4[i]) break;
        }
        if (i <= DwcMatch_GetWork()->count) continue;
        r = Gp_GetBuddyIndex(DwcMatch_GetWork()->unk0, id, &idx);
        if ((r | Gp_GetBuddyStatus(DwcMatch_GetWork()->unk0, idx, &entry)) != 0) continue;
        if (entry.type != 4) continue;
        i = Dwc_ReadDelimitedValue(data_020ff8e8, n1, entry.text, 0x2f);
        r = Dwc_ReadDelimitedValue(data_020ff8ec, n2, entry.text, 0x2f);
        k = Dwc_ReadDelimitedValue(data_020ff8f0, n3, entry.text, 0x2f);
        if (i <= 0 || r <= 0 || k <= 0) continue;
        if (strtoul(n1, 0, 10) != 3) continue;
        if (strtoul(n2, 0, 10) != DwcMatch_GetWork()->unk16) continue;
        if (id == c) a = 1;
        return func_0204d210(id, a);
    }
}
