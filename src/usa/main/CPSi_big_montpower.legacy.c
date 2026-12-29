#include "../game/base_ten.h"
#include "../game/cps_numbers.h"
#include <nitro/cps_big.h>
#include <nitro/mi.h>
#include "../game/socket_callbacks.h"

extern void *(*gCpsAlloc)(int);

void CPSi_big_montpower(unsigned short *out, unsigned short *base, unsigned short *exponent, int n,
    unsigned short *modulus) {
    int modulusDigits, bit;
    unsigned short *radix, *scaledBase, *savedValue, *reductionFactor;
    unsigned short *product, *correction, *divisionWork;
    unsigned int bitCount;

    radix = gCpsAlloc(n * 22);
    if (radix == 0) {
        return;
    }
    MI_CpuFill8(radix, 0, n * 22);
    reductionFactor = radix + n;
    scaledBase = reductionFactor + n;
    product = scaledBase + n;
    correction = product + n;
    savedValue = correction + n;
    divisionWork = savedValue + n;
    modulusDigits = count_digits(modulus, n);
    radix[modulusDigits] = 1;
    CPSi_big_modinv(reductionFactor, radix, modulus, n, scaledBase);
    CPSi_big_mult(product, radix, reductionFactor, n);
    CPSi_big_subsmall(reductionFactor, product, 1, n);
    CPSi_big_div(reductionFactor, reductionFactor, modulus, 0, n, divisionWork);
    CPSi_big_mult(scaledBase, base, radix, n);
    CPSi_big_div(0, scaledBase, modulus, scaledBase, n, divisionWork);
    CPSi_big_div(0, radix, modulus, out, n, divisionWork);
    bit = 0;
    bitCount = modulusDigits << 4;
    for (; (unsigned int)bit < bitCount; bit++) {
        CPSi_big_montmult(out, savedValue, (unsigned short *)1, n, modulusDigits,
            modulus, reductionFactor, product, correction);
        if ((0x8000U >> (bit & 15)) & exponent[modulusDigits - (bit >> 4) - 1]) {
            CPSi_big_montmult(out, savedValue, scaledBase, n, modulusDigits,
                modulus, reductionFactor, product, correction);
        }
    }
    CPSi_big_montmult(out, savedValue, 0, n, modulusDigits,
        modulus, reductionFactor, product, correction);
    gCpsFree(radix);
}
