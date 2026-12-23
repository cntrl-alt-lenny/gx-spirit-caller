extern char data_ov004_022915e8[], data_02104f4c[];
extern int func_0201cd1c(int, unsigned short *, int);
extern int func_0201cfa0(void), func_0201cfe0(void), func_0201d34c(void), func_02021c0c(void);
extern int func_0202c028(int);
extern char *func_0202c0c0(int);
extern void func_020822f0(void), func_02084fe0(void);
typedef struct {
    char pad0[0x44];
    int unk44;
    int nextScreen;
    char pad4c[0x8];
    int step;
    int unk58;
    char pad5c[0x30];
    int unk8c;
    char pad90[0xc];
    int unk9c;
    int unka0;
    char pada4[0x3b68];
    int cardCount;
    char pad3c10[0x4];
    int cards[10];
    int unk3c3c[10];
    char pad3c64[0x4];
    int choice;
    int unk3c6c;
    int unk3c70;
    int unk3c74;
    int unk3c78;
    char pad3c7c[0xc];
    int unk3c88, unk3c8c;
    char pad3c90[0x2260];
    char palette2[8];
} State;
extern State data_ov004_0220b500;
/* Original caller supplies a fourth argument, although the callee ignores it. */
extern void func_ov004_021c9dd4(void *, void *, int, int);
extern void func_ov004_021d0168(int), func_ov004_021d02f4(void), func_ov004_021d0530(void *), func_ov004_021d05f4(int), func_ov004_021d0e98(int);
extern void func_ov004_021d1360(void), func_ov004_021d13dc(void), func_ov004_021d1448(void), func_ov004_021d1b08(void), func_ov004_021d2628(void);
extern int func_ov004_021d2aac(void), func_ov004_021d2c40(void);
extern void func_ov004_021d8798(void *, const char *, int), func_ov004_021d8cd0(void *), func_ov004_021d8d58(void *), func_ov004_021d9134(void *);
static inline int active(void *p) { int result = 0; if (*(int *)p != 0) result = 1; return result; }
static inline void clear(int x) { *(volatile unsigned int *)0x04000540 = x; }
int func_ov004_021d2ec4(void) {
    unsigned short buf1[12];
    unsigned short buf2[12];
    unsigned short small;
    State *b;
    int n, i, t;
    unsigned int cost;
    b = &data_ov004_0220b500;
    b->unk3c88 = -1;
    b->unk9c = b->unka0 = -1;
    b->unk3c8c = 0;
    if (func_0201cfa0() == 0) {
        b->nextScreen = 0;
        b->step = 0;
        b->unk58 = 0;
        b->unk8c = 0;
        if (active(data_ov004_022915e8)) func_ov004_021d8cd0(data_ov004_022915e8);
        if (data_ov004_0220b500.unk44 != 0) {
            func_ov004_021d8d58(data_ov004_022915e8);
            func_ov004_021d02f4(); func_02021c0c(); func_ov004_021d2628();
            func_ov004_021d9134(data_ov004_022915e8);
            func_020822f0(); func_02084fe0();
            clear(0);
            return 0;
        }
    } else if (data_ov004_0220b500.unk44 != 0) {
        if (func_ov004_021d2c40() == 0 && func_0201d34c() == 0) {
            switch (b->step) {
            case 14:
                if (b->unk3c6c != 0) ++b->unk3c6c;
                if (b->unk3c70 != 0) ++b->unk3c70;
                if (b->unk3c6c > 30 && b->unk3c70 > 30) {
                    b->unk3c78 = 0;
                    b->unk3c74 = 0;
                    ++b->step;
                }
                break;
            case 15:
                if ((unsigned int)(*(int *)data_ov004_022915e8 != 0) == 0) {
                    if (1 - *(int *)(data_ov004_022915e8 + 8)) {
                        cost = (func_0202c028(b->unk3c3c[b->choice]) * 7) / 10;
                        if (cost <= *(unsigned int *)(data_02104f4c + 0xa60)) func_ov004_021d1360();
                        else {
                            func_ov004_021d8798(data_ov004_022915e8, func_0202c0c0(0x101), 1);
                            func_ov004_021d13dc(); func_ov004_021d0168(0);
                        }
                    } else {
                        func_ov004_021d8798(data_ov004_022915e8, func_0202c0c0(0x101), 1);
                        func_ov004_021d13dc(); func_ov004_021d0168(0);
                    }
                }
                break;
            case 16:
                if (b->unk3c74 != 0) ++b->unk3c74;
                if (b->unk3c78 != 0) ++b->unk3c78;
                if (b->unk3c74 != 0) {
                    t = b->unk3c78;
                    if (b->unk3c74 <= t) t = b->unk3c74;
                    if (func_0201cfe0() != 0 && t == 192) {
                        small = 16; func_0201cd1c(6, &small, 2);
                    }
                }
                break;
            case 17:
                n = b->cardCount;
                if (n != 0) {
                    buf1[0] = 12; buf1[1] = n;
                    for (i = 0; i < n; i++) buf1[i + 2] = b->cards[i];
                    func_0201cd1c(6, buf1, 24);
                }
                b->step = 14;
                break;
            }
        }
        func_ov004_021d8d58(data_ov004_022915e8);
        func_ov004_021d02f4(); func_02021c0c(); func_ov004_021d2628();
        func_ov004_021d9134(data_ov004_022915e8);
        func_020822f0(); func_02084fe0();
        clear(0);
        return 0;
    } else {
        if (func_ov004_021d2aac() == 0 && func_0201d34c() == 0) {
            switch (b->step) {
            case 14:
                if (b->unk3c6c != 0) ++b->unk3c6c;
                if (b->unk3c70 != 0) ++b->unk3c70;
                func_ov004_021d1448();
                if (b->unk3c6c > 30 && b->unk3c70 > 30) {
                    func_ov004_021d0e98(1);
                    b->unk3c78 = 0;
                    b->unk3c74 = 0;
                    ++b->step;
                    func_ov004_021d05f4(0); func_ov004_021d0530((void *)0x3c3);
                }
                break;
            case 15:
                if (b->unk3c74 != 0) ++b->unk3c74;
                if (b->unk3c78 != 0) ++b->unk3c78;
                func_ov004_021d1448();
                break;
            case 17:
                n = b->cardCount;
                if (n != 0) {
                    buf2[0] = 12; buf2[1] = n;
                    for (i = 0; i < n; i++) buf2[i + 2] = b->cards[i];
                    func_0201cd1c(6, buf2, 24);
                }
                b->step = 14;
                break;
            }
        }
    }
    func_ov004_021d1b08();
    func_ov004_021c9dd4((void *)0x05000638, b->palette2, 4, 0x00600100);
    func_020822f0(); func_02084fe0();
    clear(0);
    return 0;
}









