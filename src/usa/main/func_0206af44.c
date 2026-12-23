/* func_0206af44: appends `size` bytes at *dst, then moves *dst and *total on by that. */
#include <runtime/string.h>

void func_0206af44(char **dst, const void *src, int size, int *total) {
    memcpy(*dst, src, size);
    *total += size;
    *dst += size;
}
