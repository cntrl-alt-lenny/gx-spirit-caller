#include <nitro/mi.h>

extern int count_digits(void *digits, int n);
extern void CPSi_big_add_part(void *arr, int carry, int idx, int count);

void CPSi_big_mult(void *out, unsigned short *left, unsigned short *right, int arg3) {
    int i, j;
    int v1, v2;

    MI_CpuFill8(out, 0, arg3 * 2);
    v1 = count_digits(left, arg3);
    v2 = count_digits(right, arg3);
    for (i = 0; i < v2; i++) {
        int bound = arg3 - i;

        for (j = 0; j < v1 && j < bound; j++) {
            CPSi_big_add_part(out, left[j] * right[i], i + j, arg3);
        }
    }
}
