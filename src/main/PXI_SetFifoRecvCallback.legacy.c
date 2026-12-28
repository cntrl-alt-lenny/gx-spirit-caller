#include <nitro/os_irq.h>

extern void (*gPxiFifoCallbacks[])(int, unsigned int, int);

void PXI_SetFifoRecvCallback(int slot, void (*value)(int, unsigned int, int)) {

    volatile int *block = (volatile int *)0x027ffc00;
    int mask = OS_DisableIrq();
    gPxiFifoCallbacks[slot] = value;
    if (value != 0) {
        block[226] = block[226] | (1U << slot);   /* 226 * 4 = 0x388 */
    } else {
        block[226] = block[226] & ~(1U << slot);
    }
    OS_RestoreIrq(mask);
}
