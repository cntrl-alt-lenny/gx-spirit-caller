#include "game/hw_registers.h"
#include "game/system_start.h"

void OSi_AllocateCartridgeBus(void) {
    volatile unsigned short *p = &REG_EXMEMCNT;
    *p &= ~EXMEMCNT_CARTRIDGE_ARM7;
}
