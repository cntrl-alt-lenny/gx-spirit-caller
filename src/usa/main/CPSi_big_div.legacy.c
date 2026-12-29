#include <nitro/cps_big.h>
#include <nitro/mi.h>
#include <runtime/string.h>

extern int count_digits(unsigned short *digits, int n);
extern void MI_CpuCopyBytes(void *src, void *dst, int n);
/* The three leading-limb helpers return both r0 and r1 to this caller. */
extern unsigned long long get48bits_1(unsigned short *digit);
/* This call uses both return registers. A 32-bit return clears the high word. */
extern unsigned long long get48bits_2(volatile unsigned short *p);
extern unsigned long long get48bits_3(unsigned short *last);
extern unsigned long long get64bits(unsigned short *p);
extern unsigned long long _ll_udiv(unsigned long long a, unsigned long long b);
extern void CPSi_big_mult_small(unsigned short *out, unsigned short *in, unsigned int multiplier,
    int capacity);
extern int CPSi_big_compare(unsigned short *left, unsigned short *right, int n);

void CPSi_big_div(unsigned short *quot, unsigned short *num, unsigned short *den,
    unsigned short *rem, int n, unsigned short *buf) {
    unsigned long long dtop;
    int nlen, dlen, pos;
    unsigned int q;
    unsigned short *work;
    unsigned short *r;
    unsigned short *t;

    work = buf;
    r = work + n;
    t = r + n;
    MI_CpuFill8(r, 0, n * 4);
    nlen = count_digits(num, n);
    dlen = count_digits(den, n);
    if (nlen > 0 && dlen > 0) {
        pos = n - nlen + dlen - 1;
        if (pos >= n) {
            MI_CpuCopyBytes(num, t, n * 2);
        } else {
            MI_CpuCopyBytes(num, r + pos, nlen * 2);
            if (dlen > 2) {
                dtop = get48bits_3(den + dlen - 1);
            } else if (dlen > 1) {
                dtop = get48bits_2(den + dlen - 1);
            } else {
                dtop = get48bits_1(den + dlen - 1);
            }
            while (pos < n) {
                memmove((signed char *)(r + 1), (signed char *)r, (n * 2 - 1) * 2);
                q = _ll_udiv(get64bits(t + dlen), dtop);
                if (q > 0xffff) {
                    q = 0xffff;
                }
                for (;;) {
                    CPSi_big_mult_small(work, den, (unsigned short)q, n);
                    if (CPSi_big_compare(t, work, n) >= 0) {
                        break;
                    }
                    q--;
                }
                CPSi_big_sub(t, t, work, n);
                r[0] = q;
                pos++;
            }
        }
    }
    if (quot) {
        MI_CpuCopyBytes(r, quot, n * 2);
    }
    if (rem) {
        MI_CpuCopyBytes(t, rem, n * 2);
    }
}
