#include "game/cps_numbers.h"
#include <nitro/cps_big.h>
#include <nitro/mi.h>
#include <runtime/string.h>

extern void MI_CpuCopyBytes(void *src, void *dst, int n);

/* Montgomery multiplication: out = out * factor / 2^(16 * modulusDigits), modulo `modulus`. A factor
 * of 1 squares, 0 only reduces. All numbers have n digits of 16 bits, the lowest first; `saved`,
 * `quotient` and `product` are work memory. */
void CPSi_big_montmult(unsigned short *out, unsigned short *saved, unsigned short *factor, int n,
    int modulusDigits, unsigned short *modulus, unsigned short *reductionFactor,
    unsigned short *quotient, unsigned short *product) {
    int bytes;
    int rest;

    MI_CpuCopyBytes(out, saved, n * 2);
    if (factor == (unsigned short *)1) {
        CPSi_big_sqr(out, saved, n);
    } else if (factor != 0) {
        CPSi_big_mult(out, saved, factor, n);
    }
    CPSi_big_mult(quotient, out, reductionFactor, modulusDigits);
    rest = (n - modulusDigits) * 2;
    MI_CpuFill8(quotient + modulusDigits, 0, rest);
    CPSi_big_mult(product, quotient, modulus, n);
    CPSi_big_add(out, out, product, n);
    memmove((signed char *)out, (signed char *)(out + modulusDigits), rest);
    MI_CpuFill8(out + n - modulusDigits, 0, modulusDigits * 2);
    switch (CPSi_big_compare(out, modulus, n)) {
    case 0:
        MI_CpuFill8(out, 0, n * 2);
        break;
    case 1:
        CPSi_big_sub(out, out, modulus, n);
        break;
    }
}
