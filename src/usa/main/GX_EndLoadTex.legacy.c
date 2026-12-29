#include "../game/gx_dma.h"
#include "../game/texture_load.h"
#include <nitro/gx.h>
#include <nitro/mi.h>

void GX_EndLoadTex(void) {
    if (gGxDmaChannel != -1) {
        MI_WaitDma(gGxDmaChannel);
    }
    GX_SetBankForTex(gGxLoadTexBanks);
    gGxTexFirstBlockSize = 0;
    gGxLoadTexSecondAddress = 0;
    gGxLoadTexFirstAddr = 0;
    gGxLoadTexBanks = 0;
}
