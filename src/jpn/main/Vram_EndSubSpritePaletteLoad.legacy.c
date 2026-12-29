#include "../game/vram_banks.h"
#include <nitro/gx.h>
#include <nitro/mi.h>

extern int gGxDmaChannel;
extern int gGxSubObjExtPlttLoadBank;

void Vram_EndSubSpritePaletteLoad(void)
{
    if (gGxDmaChannel != -1) {
        MI_WaitDma(gGxDmaChannel);
    }
    GX_SetBankForSubOBJExtPltt(gGxSubObjExtPlttLoadBank);
    gGxSubObjExtPlttLoadBank = 0;
}
