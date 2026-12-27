#include <nitro/mi.h>

extern int count_digits(short *digits, int n);
extern void CPSi_big_add_part(unsigned short *arr, unsigned int carry, int i, int count);

void CPSi_big_sqr(unsigned short *out, unsigned short *in, int capacity) {
    int count;
    int i, j, k;
    unsigned int product;

    count = count_digits((short *)in, capacity);
    if (count * 2 < capacity) {
        MI_CpuFill8(out + count * 2, 0, (capacity - count * 2) * 2);
    }
    i = 0;
    if (count > 0) {
        k = i;
        do {
            if (k >= capacity) {
                break;
            }
            product = in[i] * in[i];
            out[k] = product;
            if (k == capacity - 1) {
                break;
            }
            out[k + 1] = product >> 16;
            i++;
            k += 2;
        } while (i < count);
    }
    for (i = 0; i < count; i++) {
        for (j = i + 1; j < count && i + j < capacity; j++) {
            product = in[j] * in[i];
            if (product <= 0x7fff8000) {
                CPSi_big_add_part(out, product * 2, i + j, capacity);
            } else {
                CPSi_big_add_part(out, product, i + j, capacity);
                CPSi_big_add_part(out, product, i + j, capacity);
            }
        }
    }
}
