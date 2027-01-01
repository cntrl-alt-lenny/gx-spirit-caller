#include "game/alarm_ops.h"
#include "game/hw_registers.h"
#include "game/tick_count.h"

#include "game/irq_callback.h"

void OSi_CountUpTick(void *unused) {
    gOsTickOverflows++;
    if (gOsTickResetPending) {
        REG_TM0CNT_H = 0;
        REG_TM0CNT_L = 0;
        REG_TM0CNT_H = 0xc1;
        gOsTickResetPending = 0;
    }
    OSi_EnterTimerCallback(0, OSi_CountUpTick, 0);
}
