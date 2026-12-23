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
extern int func_02048094(void);
extern int DWC_GetGsProfileId(int context, void *entry);
extern int func_020530f0(void *p);
extern int func_020556c4(void *a0, int a1, int *out);
extern int func_02055744(void *a0, int id, Entry *out);
extern int func_02045a74(char *key, char *out, char *text, int sep);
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
        start = func_0204987c()->unk19d;
    } else if (func_0204987c()->unk19d >= func_0204987c()->unk33c - 1) {
        start = 0;
    } else {
        start = func_0204987c()->unk19d + 1;
    }
    looped = 0;
    first = (b == 0);
    for (;;) {
        if (first != 0 || looped != 0) {
            func_0204987c()->unk19d++;
            if (func_0204987c()->unk19d >= func_0204987c()->unk33c) {
                func_0204987c()->unk19d = 0;
            }
        }
        if (looped != 0 && start == func_0204987c()->unk19d) {
            func_0204987c()->unk1c0 = 0xbb8;
            s = (Single *)func_0204987c();
            t = OS_GetTick();
            s->f1c4 = (int)t;
            s->f1c8 = (int)(t >> 32);
            func_0204987c()->unk1b4 = 0;
            return 0;
        }
        looped = 1;
        ctx = func_02048094();
        s1 = (Single *)func_0204987c();
        s2 = (Single *)func_0204987c();
        s3 = (Single *)func_0204987c();
        id = DWC_GetGsProfileId(ctx, s1->table + s2->slots[s3->cur] * 12);
        if (id == 0 || id == -1) continue;
        if (func_020530f0(((Single *)func_0204987c())->table + ((Single *)func_0204987c())->slots[func_0204987c()->unk19d] * 12) == 0) continue;
        for (i = 1; i <= func_0204987c()->count; i++) {
            if (id == func_0204987c()->unkf4[i]) break;
        }
        if (i <= func_0204987c()->count) continue;
        r = func_020556c4(func_0204987c()->unk0, id, &idx);
        if ((r | func_02055744(func_0204987c()->unk0, idx, &entry)) != 0) continue;
        if (entry.type != 4) continue;
        i = func_02045a74(data_020ff8e8, n1, entry.text, 0x2f);
        r = func_02045a74(data_020ff8ec, n2, entry.text, 0x2f);
        k = func_02045a74(data_020ff8f0, n3, entry.text, 0x2f);
        if (i <= 0 || r <= 0 || k <= 0) continue;
        if (strtoul(n1, 0, 10) != 3) continue;
        if (strtoul(n2, 0, 10) != func_0204987c()->unk16) continue;
        if (id == c) a = 1;
        return func_0204d210(id, a);
    }
}
