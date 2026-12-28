/* Mb_ResetCache: clears the 0x70 bytes at a. */
#include <nitro/mi.h>

void Mb_ResetCache(void *a) {
    MI_CpuFill8(a, 0, 0x70);
}
