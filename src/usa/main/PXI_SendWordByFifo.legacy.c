/* Return -1 on an error and -2 if the queue is full. */
#include "../game/pxi_callbacks.h"
#include <nitro/pxi.h>
#include <nitro/os_irq.h>

int PXI_SendWordByFifo(int tag, int data, int flag) {
    PxiWord word;
    volatile unsigned short *cnt = (volatile unsigned short *)0x04000184;
    word.bits.tag = tag;
    word.bits.error = flag;
    word.bits.data = data;
    if (*cnt & 0x4000) {
        *cnt |= 0xc000;
        return -1;
    }
    {
        int irqState = OS_DisableIrq();
        if (*cnt & 0x2) {
            OS_RestoreIrq(irqState);
            return -2;
        }
        *(volatile unsigned int *)0x04000188 = word.raw;
        OS_RestoreIrq(irqState);
        return 0;
    }
}
