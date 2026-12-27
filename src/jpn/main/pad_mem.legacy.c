/* pad_mem: Family G conditional fill. */
#include <nitro/mi.h>

int pad_mem(int value, unsigned minimum, int dst, unsigned used) {
    if (used < minimum) {
        unsigned n = minimum - used;
        MI_CpuFill8((void *)dst, value, n);
        dst += n;
    }
    return dst;
}
