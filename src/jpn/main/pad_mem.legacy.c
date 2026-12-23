/* pad_mem: Family G conditional fill. */
#include <nitro/mi.h>

int pad_mem(int a0, unsigned a1, int a2, unsigned a3) {
    if (a3 < a1) {
        unsigned n = a1 - a3;
        MI_CpuFill8((void *)a2, a0, n);
        a2 += n;
    }
    return a2;
}
