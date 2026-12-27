#include <nitro/mi.h>

extern int count_digits(short *digits, int n);

void CPSi_big_sub(unsigned short *out, unsigned short *left, unsigned short *right, int capacity) {
    int i;
    int carry;
    int count = count_digits((short *)left, capacity);
    int other = count_digits((short *)right, capacity);

    if (count < other) {
        count = other;
    }
    if (count != capacity) {
        count++;
    }
    carry = 0;
    i = 0;
    while (i < count || (i < capacity && carry != 0)) {
        int value = carry + (left[i] - right[i]);

        out[i++] = value;
        carry = value >> 16;
    }
    if (out == left || out == right) {
        return;
    }
    MI_CpuFill8(out + i, 0, (capacity - i) * 2);
}
