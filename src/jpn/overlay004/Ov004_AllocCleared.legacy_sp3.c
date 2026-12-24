#include "ov004_wifi.h"

void *Ov004_AllocCleared(u32 size, int align) {
    void *block = Ov004_AllocMemory(size, align);

    MI_CpuFill8(block, 0, size);
    return block;
}
