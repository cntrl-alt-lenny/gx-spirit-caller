/* func_ov002_0229cd5c: clear size bytes at dst. */
#include <nitro/mi.h>

void func_ov002_0229cd5c(void *dst, int size) {
    MI_CpuFill8(dst, 0, size);
}
