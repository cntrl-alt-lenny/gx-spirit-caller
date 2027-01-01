#include "game/hw_registers.h"
#include "game/power.h"

int PM_GetLCDPower(void) {
    return (REG_POWCNT1 & 1) != 0;
}
