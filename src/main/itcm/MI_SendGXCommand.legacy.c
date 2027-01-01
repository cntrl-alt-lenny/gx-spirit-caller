/* Send `size` bytes of geometry commands to the FIFO by DMA, at most 0x1d8 bytes at a time, and
 * wait for the last piece to finish. */
#include "game/hw_registers.h"

typedef unsigned int u32;
typedef volatile unsigned int vu32;

extern void MIi_CheckDma0SourceAddress(u32 dmaNo, u32 src, u32 size, u32 dir);
extern void MIi_DmaSetParams(int ch, int sad, int dad, int ctrl);

void MI_SendGXCommand(u32 dmaNo, void *src, u32 size) {
    vu32 *control;
    u32 from = (u32)src;

    if (size == 0) {
        return;
    }
    MIi_CheckDma0SourceAddress(dmaNo, from, size, 0);
    control = &((vu32 *)REG_ADDR_DMA0SAD)[dmaNo * 3 + 2];
    while (*control & 0x80000000) {}
    while (size != 0) {
        u32 piece = size > 0x1d8 ? 0x1d8 : size;
        MIi_DmaSetParams(dmaNo, from, REG_ADDR_GXFIFO, 0x84400000 | (piece >> 2));
        size -= piece;
        from += piece;
    }
    while (*control & 0x80000000) {}
}
