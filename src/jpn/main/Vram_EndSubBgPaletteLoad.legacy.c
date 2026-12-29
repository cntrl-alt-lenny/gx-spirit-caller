#include "../game/gx_dma.h"
#include "../game/gx_banks.h"
#include "../game/vram_banks.h"
#include <nitro/gx.h>
#include <nitro/mi.h>

void Vram_EndSubBgPaletteLoad(void)
{
    if (gGxDmaChannel != -1) {
        MI_WaitDma(gGxDmaChannel);
    }
    GX_SetBankForSubBGExtPltt(gGxSubBgExtPlttSavedBank);
    gGxSubBgExtPlttSavedBank = 0;
}
