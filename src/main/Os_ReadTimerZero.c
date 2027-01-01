#include "game/hw_registers.h"
#include "game/system_start.h"

unsigned int Os_ReadTimerZero(void) {
    return REG_TM0CNT_L;
}
