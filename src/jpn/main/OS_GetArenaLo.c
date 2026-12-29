/* OS_GetArenaLo: read from NDS IPC region — `*(0x27ffda0 + idx*4)`. */

#include "../game/system_start.h"

unsigned int OS_GetArenaLo(unsigned int idx) {
    return *(volatile unsigned int *)(0x027ffda0 + idx * 4);
}
