#include <nitro/mi.h>

extern int count_digits(short *digits, int n);

void CPSi_big_mult_small(unsigned short *out, unsigned short *in, unsigned int multiplier,
    int capacity) {
    int i;
    unsigned int carry;
    int count = count_digits((short *)in, capacity);

    carry = 0;
    for (i = 0; i < count; i++) {
        unsigned int value = multiplier * in[i] + carry;

        out[i] = value;
        carry = value >> 16;
    }
    if (i < capacity) {
        out[i++] = carry;
    }
    MI_CpuFill8(out + i, 0, (capacity - i) * 2);
}
