/* func_020a5864: clears the 0x20 bytes at a. */
#include <nitro/mi.h>

void func_020a5864(void *a) {
    MI_CpuFill8(a, 0, 0x20);
}
