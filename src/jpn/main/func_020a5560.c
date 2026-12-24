/* func_020a5560: clears the 0x70 bytes at a. */
#include <nitro/mi.h>

void func_020a5560(void *a) {
    MI_CpuFill8(a, 0, 0x70);
}
