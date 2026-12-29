/* OS_GetArenaHi: read from NDS IPC region — `*(0x27ffdc4 + idx*4)`. */

#include "../game/system_start.h"

unsigned int OS_GetArenaHi(unsigned int idx) {
    return *(volatile unsigned int *)(0x027ffdc4 + idx * 4);
}
