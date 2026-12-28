#include <nitro/cps_big.h>
#include <nitro/mi.h>
#include "../game/socket_callbacks.h"

extern void *(*gCpsAlloc)(int);
extern int count_digits(unsigned short *digits, int n);
extern void CPSi_big_modinv(unsigned short *out, unsigned short *a, unsigned short *b, int digits,
    unsigned short *work);
extern void CPSi_big_subsmall(unsigned short *out, unsigned short *in, unsigned int borrow,
    int count);
extern void CPSi_big_montmult(unsigned short *a, unsigned short *b, unsigned short *c, int n, int k,
    unsigned short *d, unsigned short *e, unsigned short *f, unsigned short *g);

void CPSi_big_montpower(unsigned short *out, unsigned short *a, unsigned short *exponent, int n,
    unsigned short *mod) {
    int k, i;
    unsigned short *p0, *p2, *p5, *p1, *p3, *p4, *p6;
    unsigned int limit;

    p0 = gCpsAlloc(n * 22);
    if (p0 == 0) {
        return;
    }
    MI_CpuFill8(p0, 0, n * 22);
    p1 = p0 + n;
    p2 = p1 + n;
    p3 = p2 + n;
    p4 = p3 + n;
    p5 = p4 + n;
    p6 = p5 + n;
    k = count_digits(mod, n);
    p0[k] = 1;
    CPSi_big_modinv(p1, p0, mod, n, p2);
    CPSi_big_mult(p3, p0, p1, n);
    CPSi_big_subsmall(p1, p3, 1, n);
    CPSi_big_div(p1, p1, mod, 0, n, p6);
    CPSi_big_mult(p2, a, p0, n);
    CPSi_big_div(0, p2, mod, p2, n, p6);
    CPSi_big_div(0, p0, mod, out, n, p6);
    i = 0;
    limit = k << 4;
    for (; (unsigned int)i < limit; i++) {
        CPSi_big_montmult(out, p5, (unsigned short *)1, n, k, mod, p1, p3, p4);
        if ((0x8000U >> (i & 15)) & exponent[k - (i >> 4) - 1]) {
            CPSi_big_montmult(out, p5, p2, n, k, mod, p1, p3, p4);
        }
    }
    CPSi_big_montmult(out, p5, 0, n, k, mod, p1, p3, p4);
    gCpsFree(p0);
}
