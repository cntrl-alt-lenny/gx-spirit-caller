/* The upper ends of the arenas are a table in memory that both processors share. */

#include "../game/system_start.h"

void OS_SetArenaHi(unsigned int idx, unsigned int v) {
    ((volatile unsigned int *)0x027ffdc4)[idx] = v;
}
