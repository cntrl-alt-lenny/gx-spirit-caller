#include "../game/gx_dma.h"
#include "../game/gx_banks.h"
#include "../game/texture_load.h"
#include <nitro/gx.h>
#include <nitro/mi.h>

void GX_EndLoadTexPltt(void) {
    if (gGxDmaChannel != -1) {
        MI_WaitDma(gGxDmaChannel);
    }
    GX_SetBankForTexPltt(gGxTexPlttLoadBank);
    gGxTexPlttLoadBank = 0;
    gGxTexPlttLoadAddress = 0;
}
