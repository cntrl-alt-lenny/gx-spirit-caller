#include "game/hw_registers.h"
#include "game/system_start.h"

void OSi_AllocateCardBus(void) {
    volatile unsigned short *p = &REG_EXMEMCNT;
    *p &= ~EXMEMCNT_CARD_ARM7;
}
