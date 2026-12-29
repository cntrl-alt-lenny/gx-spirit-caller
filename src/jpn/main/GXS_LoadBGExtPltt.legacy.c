#include "../game/gx_dma.h"
#include <nitro/gx_load.h>
#include <nitro/mi.h>
#include <nitro/mi_dma.h>

/* Bank H as the processor sees it. */
#define LCDC_BANK_H 0x06898000

void GXS_LoadBGExtPltt(const void *src, unsigned int offset, unsigned int size) {
    int channel = gGxDmaChannel;

    if (channel != -1) {
        MI_DmaCopy32Async(channel, src, (char *)(offset + LCDC_BANK_H), size, 0, 0);
    } else {
        Copy32(src, (char *)(offset + LCDC_BANK_H), size);
    }
}
