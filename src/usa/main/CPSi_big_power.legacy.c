#include <nitro/cps_big.h>
#include <nitro/mi.h>
#include "../game/socket_callbacks.h"

extern void *(*gCpsAlloc)(int);
extern void MI_CpuCopyBytes(void *src, void *dst, int n);
extern void CPSi_big_sqr(unsigned short *out, unsigned short *in, int capacity);
extern int count_digits(unsigned short *digits, int n);

void CPSi_big_power(unsigned short *out, unsigned short *base, unsigned short *exp, int n,
    unsigned short *mod) {
    unsigned short *temp;
    unsigned short *work;
    int bit;
    unsigned int end;

    temp = gCpsAlloc(n * 8);
    if (temp == 0) {
        return;
    }
    work = temp + n;
    MI_CpuFill8(out + 1, 0, (n - 1) * 2);
    out[0] = 1;
    bit = (n - count_digits(exp, n)) * 16;
    end = n * 16;
    for (; (unsigned int)bit < end; bit++) {
        if (exp[n - (bit >> 4) - 1] & (0x8000U >> (bit & 15))) {
            MI_CpuCopyBytes(base, out, n * 2);
            bit++;
            break;
        }
    }
    for (; (unsigned int)bit < end; bit++) {
        CPSi_big_sqr(temp, out, n);
        MI_CpuCopyBytes(temp, out, n * 2);
        if (mod != 0) {
            CPSi_big_div(0, out, mod, out, n, work);
        }
        if (exp[n - (bit >> 4) - 1] & (0x8000U >> (bit & 15))) {
            CPSi_big_mult(temp, out, base, n);
            MI_CpuCopyBytes(temp, out, n * 2);
            if (mod != 0) {
                CPSi_big_div(0, out, mod, out, n, work);
            }
        }
    }
    gCpsFree(temp);
}
