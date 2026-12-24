#include "ov004_wifi.h"

void *Ov004_AllocAossMemory(u32 size) {
    return Ov004_AllocMemory(size, 0x20);
}
