#include <nitro/mi.h>

void func_0208a968(short *a, short *b, unsigned int size)
{
    unsigned int count = size >> 1;
    unsigned int i;
    for (i = 0; i < count; i++) {
        a[i] = (a[i] + b[i] + 1) >> 1;
    }
    MIi_CpuCopyFast((int *)a, (int *)b, size);
}
