/* Mb_ResetTask: clears the 0x20 bytes at a. */
#include <nitro/mi.h>

void Mb_ResetTask(void *a) {
    MI_CpuFill8(a, 0, 0x20);
}
