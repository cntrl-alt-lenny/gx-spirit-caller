#include "game/alarm.h"
#include "game/hw_registers.h"
#include "game/irq_callback.h"
#include <nitro/os_irq.h>
#include <nitro/os_time.h>

typedef unsigned long long u64;
typedef signed long long s64;
extern void OSi_AlarmHandler(void *x);

void OSi_SetTimer(Alarm *alarm) {
    s64 delta;
    unsigned short count;
    u64 now = OS_GetTick();
    REG_TM1CNT_H = 0;
    delta = alarm->time - now;
    OSi_EnterTimerCallback(1, OSi_AlarmHandler, 0);
    count = 0;
    if (delta < 0) {
        count = 0xfffe;
    } else if (delta < 0x10000) {
        count = ~delta;
    }
    REG_TM1CNT_L = count;
    REG_TM1CNT_H = 0xc1;
    OS_EnableIrqMask(0x10);
}
