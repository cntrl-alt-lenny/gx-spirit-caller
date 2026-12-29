#include "../game/vram_banks.h"
#include <nitro/gx.h>
#include <nitro/mi.h>

extern int gGxDmaChannel;
extern int gGxSubBgExtPlttSavedBank;

void Vram_EndSubBgPaletteLoad(void)
{
    if (gGxDmaChannel != -1) {
        MI_WaitDma(gGxDmaChannel);
    }
    GX_SetBankForSubBGExtPltt(gGxSubBgExtPlttSavedBank);
    gGxSubBgExtPlttSavedBank = 0;
}
