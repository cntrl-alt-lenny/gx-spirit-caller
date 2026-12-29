#include "../game/display_load.h"
#include <nitro/gx.h>
#include <nitro/mi.h>

extern int gGxDmaChannel;
extern int gGX_LoadBgExtPlttBank;
extern int gGxBgExtPlttLoadAddress;
extern int gGxBgExtPlttStartOffset;

void GX_EndLoadBGExtPltt(void) {
    if (gGxDmaChannel != -1) {
        MI_WaitDma(gGxDmaChannel);
    }
    GX_SetBankForBGExtPltt(gGX_LoadBgExtPlttBank);
    gGX_LoadBgExtPlttBank = 0;
    gGxBgExtPlttLoadAddress = 0;
    gGxBgExtPlttStartOffset = 0;
}
