#include <nitro/cps_big.h>
#include <nitro/mi.h>
#include <runtime/string.h>

extern void MI_CpuCopyBytes(void *src, void *dst, int n);
extern void CPSi_big_sqr(unsigned short *out, unsigned short *in, int capacity);
extern void CPSi_big_add(unsigned short *out, unsigned short *left, unsigned short *right,
        int capacity);
extern int CPSi_big_compare(unsigned short *left, unsigned short *right, int n);

void CPSi_big_montmult(unsigned short *a, unsigned short *b, unsigned short *c, int n, int k,
    unsigned short *d, unsigned short *e, unsigned short *f, unsigned short *g) {
    int bytes;
    int rest;

    MI_CpuCopyBytes(a, b, n * 2);
    if (c == (unsigned short *)1) {
        CPSi_big_sqr(a, b, n);
    } else if (c != 0) {
        CPSi_big_mult(a, b, c, n);
    }
    CPSi_big_mult(f, a, e, k);
    rest = (n - k) * 2;
    MI_CpuFill8(f + k, 0, rest);
    CPSi_big_mult(g, f, d, n);
    CPSi_big_add(a, a, g, n);
    memmove((signed char *)a, (signed char *)(a + k), rest);
    MI_CpuFill8(a + n - k, 0, k * 2);
    switch (CPSi_big_compare(a, d, n)) {
    case 0:
        MI_CpuFill8(a, 0, n * 2);
        break;
    case 1:
        CPSi_big_sub(a, a, d, n);
        break;
    }
}
