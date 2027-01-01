/* Waits for the copy to end and gives the extended sprite palettes back to the screen. */
#include "game/gx_dma.h"
#include "game/gx_banks.h"
#include "game/scene2d.h"
#include <nitro/gx.h>
#include <nitro/mi.h>

void Vram_EndSpritePaletteLoad(void) {
    if (gGxDmaChannel != -1) {
        MI_WaitDma(gGxDmaChannel);
    }
    GX_SetBankForOBJExtPltt(gGxObjExtPlttBank);
    gGxObjExtPlttBank = 0;
    gObjExtPlttAddress = 0;
}
