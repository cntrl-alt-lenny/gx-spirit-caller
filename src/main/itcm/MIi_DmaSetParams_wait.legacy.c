/* MIi_DmaSetParams_wait: program one DMA channel with interrupts off, wait two reads
 * of the DMA registers, and leave channel 0 in its reset state. */

#include "game/hw_registers.h"
#include <nitro/os_irq.h>

typedef unsigned int u32;
typedef volatile unsigned int vu32;

void MIi_DmaSetParams_wait(u32 dmaNo, u32 src, u32 dest, u32 ctrl) {
    int saved = OS_DisableIrq();
    vu32 *p = (vu32 *)(dmaNo * 12 + REG_ADDR_DMA0SAD);

    *p = src;
    p[1] = dest;
    p[2] = ctrl;
    {
        u32 dummy = REG_DMA0SAD;
    }
    {
        u32 dummy = REG_DMA0SAD;
    }
    if (dmaNo == 0) {
        p[0] = 0;
        p[1] = 0;
        p[2] = 0x81400001;
    }
    OS_RestoreIrq(saved);
}
