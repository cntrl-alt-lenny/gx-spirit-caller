/* Divides the shared work memory between the two processors. */

#include "game/hw_registers.h"
#include "game/system_start.h"

void OS_SetWramAllocation(unsigned int v) {
    REG_WRAMCNT = (unsigned char)v;
}
