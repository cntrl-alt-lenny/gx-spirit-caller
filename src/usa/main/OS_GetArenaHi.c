/* The upper ends of the arenas are a table in memory that both processors share. */

#include "../game/system_start.h"

unsigned int OS_GetArenaHi(unsigned int idx) {
    return ((volatile unsigned int *)0x027ffdc4)[idx];
}
