#include <nitro/os_irq.h>

extern int  data_021a8288[];

void PXI_SetFifoRecvCallback(int slot, int value) {

    volatile int *block = (volatile int *)0x027ffc00;
    int mask = OS_DisableIrq();
    data_021a8288[slot] = value;
    if (value != 0) {
        block[226] = block[226] | (1U << slot);   /* 226 * 4 = 0x388 */
    } else {
        block[226] = block[226] & ~(1U << slot);
    }
    OS_RestoreIrq(mask);
}
