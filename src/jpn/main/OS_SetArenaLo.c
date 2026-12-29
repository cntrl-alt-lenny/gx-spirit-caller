#include "../game/system_start.h"

void OS_SetArenaLo(unsigned int idx, unsigned int v) {
    *(volatile unsigned int *)(0x027ffda0 + idx * 4) = v;
}
