#include "../game/irq_control.h"
#include "../game/irq_callback.h"
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include <nitro/os_thread.h>

extern OSThreadQueue OSi_IrqCheckBuf; /* the threads that wait here */

/* Waits until one of the interrupts in mask has come. With clear, those that came before the call
 * do not count. */
void OS_WaitIrq(int clear, unsigned int mask) {
    int irq = OS_DisableIrq();

    if (clear) {
        IRQ_CHECK_FLAGS &= ~mask;
    }
    OS_RestoreIrq(irq);
    while (!(mask & IRQ_CHECK_FLAGS)) {
        OS_SleepThread(&OSi_IrqCheckBuf);
    }
}
