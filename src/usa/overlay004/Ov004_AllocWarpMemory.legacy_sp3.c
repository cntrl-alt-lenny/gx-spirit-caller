#include "ov004_wifi.h"

void *Ov004_AllocWarpMemory(int size) {
    return Ov004_AllocMemory(size, 0x20);
}
