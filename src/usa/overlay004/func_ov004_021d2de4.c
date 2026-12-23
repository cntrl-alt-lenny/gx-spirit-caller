#include "../game/ov004_core.h"

extern char data_ov004_02291388[], data_02104e6c[];
extern int func_0201ccc8(int, unsigned short *, int);
extern int func_0201cf4c(void), func_0201cf8c(void), func_0201d2f8(void), func_02021bb8(void);
extern int func_0202bfd4(int);
extern char *func_0202c06c(int id);
extern void NNS_G3dGlbFlushP(void), NNS_G3dGeFlushBuffer(void);
/* Original caller supplies a fourth argument, although the callee ignores it. */
extern void func_ov004_021c9cf4(void *, void *, int, int);
extern void func_ov004_021d0088(int), func_ov004_021d0214(void), func_ov004_021d0450(int), func_ov004_021d0514(int), func_ov004_021d0db8(int);
extern void func_ov004_021d1280(void), func_ov004_021d12fc(void), func_ov004_021d1368(void), func_ov004_021d1a28(void), func_ov004_021d2548(void);
extern int func_ov004_021d29cc(void), func_ov004_021d2b60(void);
extern void func_ov004_021d86ac(void *, const char *, int), func_ov004_021d8be4(void *), func_ov004_021d8c6c(void *), func_ov004_021d9000(void *);
static inline int active(void *p) { int result = 0; if (*(int *)p != 0) result = 1; return result; }
static inline void clear(int x) { *(volatile unsigned int *)0x04000540 = x; }
int func_ov004_021d2de4(void) {
    unsigned short buf1[12];
    unsigned short buf2[12];
    unsigned short small;
    Ov004Scene *b;
    int n, i, t;
    unsigned int cost;
    b = &data_ov004_0220b2a0;
    b->unk3c88 = -1;
    b->unk9c = b->unka0 = -1;
    b->unk3c8c = 0;
    if (func_0201cf4c() == 0) {
        b->nextScreen = 0;
        b->step = 0;
        b->transition = 0;
        b->slide = 0;
        if (active(data_ov004_02291388)) func_ov004_021d8be4(data_ov004_02291388);
        if (data_ov004_0220b2a0.unk44 != 0) {
            func_ov004_021d8c6c(data_ov004_02291388);
            func_ov004_021d0214(); func_02021bb8(); func_ov004_021d2548();
            func_ov004_021d9000(data_ov004_02291388);
            NNS_G3dGlbFlushP(); NNS_G3dGeFlushBuffer();
            clear(0);
            return 0;
        }
    } else if (data_ov004_0220b2a0.unk44 != 0) {
        if (func_ov004_021d2b60() == 0 && func_0201d2f8() == 0) {
            switch (b->step) {
            case 14:
                if (b->unk3c6c[0] != 0) ++b->unk3c6c[0];
                if (b->unk3c6c[1] != 0) ++b->unk3c6c[1];
                if (b->unk3c6c[0] > 30 && b->unk3c6c[1] > 30) {
                    b->unk3c74[1] = 0;
                    b->unk3c74[0] = 0;
                    ++b->step;
                }
                break;
            case 15:
                if ((unsigned int)(*(int *)data_ov004_02291388 != 0) == 0) {
                    if (1 - *(int *)(data_ov004_02291388 + 8)) {
                        cost = (func_0202bfd4(b->cards[1][b->selectedCard[1]]) * 7) / 10;
                        if (cost <= *(unsigned int *)(data_02104e6c + 0xa60)) func_ov004_021d1280();
                        else {
                            func_ov004_021d86ac(data_ov004_02291388, func_0202c06c(0x101), 1);
                            func_ov004_021d12fc(); func_ov004_021d0088(0);
                        }
                    } else {
                        func_ov004_021d86ac(data_ov004_02291388, func_0202c06c(0x101), 1);
                        func_ov004_021d12fc(); func_ov004_021d0088(0);
                    }
                }
                break;
            case 16:
                if (b->unk3c74[0] != 0) ++b->unk3c74[0];
                if (b->unk3c74[1] != 0) ++b->unk3c74[1];
                if (b->unk3c74[0] != 0) {
                    t = b->unk3c74[1];
                    if (b->unk3c74[0] <= t) t = b->unk3c74[0];
                    if (func_0201cf8c() != 0 && t == 192) {
                        small = 16; func_0201ccc8(6, &small, 2);
                    }
                }
                break;
            case 17:
                n = b->cardCount[0];
                if (n != 0) {
                    buf1[0] = 12; buf1[1] = n;
                    for (i = 0; i < n; i++) buf1[i + 2] = b->cards[0][i];
                    func_0201ccc8(6, buf1, 24);
                }
                b->step = 14;
                break;
            }
        }
        func_ov004_021d8c6c(data_ov004_02291388);
        func_ov004_021d0214(); func_02021bb8(); func_ov004_021d2548();
        func_ov004_021d9000(data_ov004_02291388);
        NNS_G3dGlbFlushP(); NNS_G3dGeFlushBuffer();
        clear(0);
        return 0;
    } else {
        if (func_ov004_021d29cc() == 0 && func_0201d2f8() == 0) {
            switch (b->step) {
            case 14:
                if (b->unk3c6c[0] != 0) ++b->unk3c6c[0];
                if (b->unk3c6c[1] != 0) ++b->unk3c6c[1];
                func_ov004_021d1368();
                if (b->unk3c6c[0] > 30 && b->unk3c6c[1] > 30) {
                    func_ov004_021d0db8(1);
                    b->unk3c74[1] = 0;
                    b->unk3c74[0] = 0;
                    ++b->step;
                    func_ov004_021d0514(0); func_ov004_021d0450(0x3c3);
                }
                break;
            case 15:
                if (b->unk3c74[0] != 0) ++b->unk3c74[0];
                if (b->unk3c74[1] != 0) ++b->unk3c74[1];
                func_ov004_021d1368();
                break;
            case 17:
                n = b->cardCount[0];
                if (n != 0) {
                    buf2[0] = 12; buf2[1] = n;
                    for (i = 0; i < n; i++) buf2[i + 2] = b->cards[0][i];
                    func_0201ccc8(6, buf2, 24);
                }
                b->step = 14;
                break;
            }
        }
    }
    func_ov004_021d1a28();
    func_ov004_021c9cf4((void *)0x05000638, &b->palette[12], 4, 0x00600100);
    NNS_G3dGlbFlushP(); NNS_G3dGeFlushBuffer();
    clear(0);
    return 0;
}
