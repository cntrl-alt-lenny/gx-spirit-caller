#include <nitro/mi.h>

extern int count_digits(short *arr, int n);
void CPSi_big_sub(unsigned short *out, unsigned short *a, unsigned short *b, int capacity)
{
    int i;
    int carry;
    int count = count_digits((short *)a, capacity);
    int other = count_digits((short *)b, capacity);
    if (count < other) count = other;
    if (count != capacity) count++;
    carry = 0;
    i = 0;
    while (i < count || (i < capacity && carry != 0)) {
        int value = carry + (a[i] - b[i]);
        out[i++] = value;
        carry = value >> 16;
    }
    if (out == a || out == b) return;
    MI_CpuFill8(out+i, 0, (capacity-i)*2);
}
