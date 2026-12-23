/* The IRQ primitive returns the previous CPSR mask in r0. */
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

extern unsigned char data_027e0000[];
extern unsigned char OSi_IrqCheckBuf[];
void OS_WaitIrq(int clear, unsigned int mask) {
    int saved = OS_DisableIrq();
    if (clear) {
        *(unsigned int *)((unsigned int)data_027e0000 + 0x3ff8) &= ~mask;
    }
    OS_RestoreIrq(saved);
    while (!(mask & *(unsigned int *)((unsigned int)data_027e0000 + 0x3ff8))) {
        OS_SleepThread(OSi_IrqCheckBuf);
    }
}
