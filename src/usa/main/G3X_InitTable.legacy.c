/* G3X_InitTable: zero 2 hardware register ranges (0x04000330 len 0x10,
 * 0x04000360 len 0x60) via the subsystem-aware MI_DmaFill32Async/
 * MI_DmaFill32 helpers when gGxDmaChannel is initialized (!=-1), or
 * via plain Fill32 otherwise. Then pulses 0x040004d0 with 32 zero
 * writes (volatile: the target keeps all 32, not just the last). */
#include <nitro/mi.h>

extern int gGxDmaChannel;
#include "../game/irq_callback.h"

extern void MI_DmaFill32Async(int channel, void *destination, unsigned int value,
        unsigned int size, IrqCallback callback, void *extra2);
extern void MI_DmaFill32(unsigned int dmaNo, void *src, unsigned int value, unsigned int size);

void G3X_InitTable(void) {
    int i;

    if (gGxDmaChannel != -1) {
        MI_DmaFill32Async(gGxDmaChannel, (void *)0x04000330, 0, 0x10, 0, 0);
        MI_DmaFill32(gGxDmaChannel, (void *)0x04000360, 0, 0x60);
    } else {
        Fill32(0, (void *)0x04000330, 0x10);
        Fill32(0, (void *)0x04000360, 0x60);
    }
    for (i = 0; i < 0x20; i++) {
        *(volatile unsigned int *)0x040004d0 = 0;
    }
}
