/* Clears the tables of the 3D engine: edge colours, fog and toon shading, by DMA if a channel is
 * set, and then the shininess table, which takes 32 writes to one address. */
#include "game/gx_dma.h"
#include "game/display_load.h"
#include "game/dma.h"
#include "game/hw_registers.h"
#include <nitro/mi.h>

#include "game/irq_callback.h"

void G3X_InitTable(void) {
    int i;

    if (gGxDmaChannel != -1) {
        MI_DmaFill32Async(gGxDmaChannel, (void *)REG_ADDR_EDGE_COLOR, 0, 0x10, 0, 0);
        MI_DmaFill32(gGxDmaChannel, (void *)REG_ADDR_FOG_TABLE, 0, 0x60);
    } else {
        Fill32(0, (void *)REG_ADDR_EDGE_COLOR, 0x10);
        Fill32(0, (void *)REG_ADDR_FOG_TABLE, 0x60);
    }
    for (i = 0; i < 0x20; i++) {
        REG_SHININESS = 0;
    }
}
