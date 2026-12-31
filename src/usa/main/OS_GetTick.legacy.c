#include "../game/tick_count.h"
#include <nitro/os.h>
#include <nitro/os_irq.h>
#include <nitro/os_time.h>

#define REG_TM0CNT_L (*(volatile u16 *)0x04000100)
#define REG_IF (*(volatile u32 *)0x04000214)
#define IRQ_TIMER0 8

/* The time since OS_InitTick: the overflows of timer 0 above its 16-bit count. An overflow whose
 * interrupt has not run yet is added here, but only when the count read is below 0x8000: a higher
 * one can be from before the overflow.
 * Exception allowed by the owner: both locals are volatile, because the original writes them to the
 * stack and reads them back at every use. */
OSTick OS_GetTick(void) {
    volatile u16 low;
    volatile u64 overflows;
    int enabled = OS_DisableIrq();

    low = REG_TM0CNT_L;
    overflows = gOsTickOverflows & 0x0000ffffffffffff;
    if ((REG_IF & IRQ_TIMER0) && !(low & 0x8000)) {
        overflows++;
    }
    OS_RestoreIrq(enabled);
    return (overflows << 16) | low;
}
