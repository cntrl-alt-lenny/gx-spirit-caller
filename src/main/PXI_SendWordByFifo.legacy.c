/* Return -1 on an error and -2 if the queue is full. */
#include "game/hw_registers.h"
#include "game/pxi_callbacks.h"
#include <nitro/pxi.h>
#include <nitro/os_irq.h>

int PXI_SendWordByFifo(int tag, int data, int flag) {
    PxiWord word;
    volatile unsigned short *cnt = &REG_IPCFIFOCNT;
    word.bits.tag = tag;
    word.bits.error = flag;
    word.bits.data = data;
    if (*cnt & IPCFIFOCNT_ERROR) {
        *cnt |= IPCFIFOCNT_ENABLE | IPCFIFOCNT_ERROR;
        return -1;
    }
    {
        int irqState = OS_DisableIrq();
        if (*cnt & IPCFIFOCNT_SEND_FULL) {
            OS_RestoreIrq(irqState);
            return -2;
        }
        REG_IPCFIFOSEND = word.raw;
        OS_RestoreIrq(irqState);
        return 0;
    }
}
