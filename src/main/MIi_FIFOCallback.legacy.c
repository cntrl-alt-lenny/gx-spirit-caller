#include "game/dma.h"
#include "game/hw_registers.h"
#include <nitro/os_irq.h>

typedef unsigned int u32;
extern void MIi_DMACallback(void *unused);

void MIi_FIFOCallback(void) {
    int source;
    u32 size;

    size = gMiGxCommandState.remaining;
    if (size == 0) {
        return;
    }
    if (size >= 0x1d8) {
        size = 0x1d8;
    }
    source = gMiGxCommandState.source;
    gMiGxCommandState.remaining -= size;
    gMiGxCommandState.source = source + size;
    if (gMiGxCommandState.remaining == 0) {
        OSi_EnterDmaCallback(gMiGxCommandState.channel, MIi_DMACallback, 0);
        MIi_DmaSetParams(gMiGxCommandState.channel, source, REG_ADDR_GXFIFO,
            0xc4400000 | (size >> 2));
        OS_ResetRequestIrqMask(0x200000);
    } else {
        MIi_DmaSetParams(gMiGxCommandState.channel, source, REG_ADDR_GXFIFO,
            0x84400000 | (size >> 2));
        OS_ResetRequestIrqMask(0x200000);
    }
}
