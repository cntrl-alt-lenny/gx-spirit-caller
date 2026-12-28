#include <nitro/mi.h>

extern int count_digits(unsigned short *digits, int n);
extern void CPSi_big_add_part(unsigned short *arr, unsigned int carry, int i, int count);

/* product = a * b, all big numbers of `digits` 16-bit digits; what does not fit is dropped. */
void CPSi_big_mult(void *product, unsigned short *a, unsigned short *b, int digits) {
    int i, j;
    int aLength, bLength;

    MI_CpuFill8(product, 0, digits * 2);
    aLength = count_digits(a, digits);
    bLength = count_digits(b, digits);
    for (i = 0; i < bLength; i++) {
        int bound = digits - i;

        for (j = 0; j < aLength && j < bound; j++) {
            CPSi_big_add_part(product, a[j] * b[i], i + j, digits);
        }
    }
}
