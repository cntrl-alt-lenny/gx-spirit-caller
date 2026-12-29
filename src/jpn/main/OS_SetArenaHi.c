/* OS_SetArenaHi: write to NDS IPC region — `*(0x27ffdc4 + idx*4) = v`. */

#include "../game/system_start.h"

void OS_SetArenaHi(unsigned int idx, unsigned int v) {
    *(volatile unsigned int *)(0x027ffdc4 + idx * 4) = v;
}
