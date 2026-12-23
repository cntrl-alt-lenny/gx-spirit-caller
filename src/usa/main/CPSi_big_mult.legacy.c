#include <nitro/mi.h>

extern int count_digits(void *p, int n);
extern void CPSi_big_add_part(void *dst, int product, int idx, int n);

void CPSi_big_mult(void *arg0, unsigned short *arg1, unsigned short *arg2, int arg3) {
    int i, j;
    int v1, v2;

    MI_CpuFill8(arg0, 0, arg3 * 2);
    v1 = count_digits(arg1, arg3);
    v2 = count_digits(arg2, arg3);
    for (i = 0; i < v2; i++) {
        int bound = arg3 - i;
        for (j = 0; j < v1 && j < bound; j++) {
            CPSi_big_add_part(arg0, arg1[j] * arg2[i], i + j, arg3);
        }
    }
}
