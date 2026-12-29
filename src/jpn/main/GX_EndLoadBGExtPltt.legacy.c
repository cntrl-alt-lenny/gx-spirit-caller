#include "../game/gx_dma.h"
#include "../game/gx_banks.h"
#include "../game/display_load.h"
#include <nitro/gx.h>
#include <nitro/mi.h>

void GX_EndLoadBGExtPltt(void) {
    if (gGxDmaChannel != -1) {
        MI_WaitDma(gGxDmaChannel);
    }
    GX_SetBankForBGExtPltt(gGX_LoadBgExtPlttBank);
    gGX_LoadBgExtPlttBank = 0;
    gGxBgExtPlttLoadAddress = 0;
    gGxBgExtPlttStartOffset = 0;
}
