#include <nitro/gx.h>
#include <nitro/mi.h>

extern int gGxDmaChannel;
extern int gGxTexPlttLoadBank;
extern int gGxTexPlttLoadAddress;

void GX_EndLoadTexPltt(void) {
    if (gGxDmaChannel != -1) {
        MI_WaitDma(gGxDmaChannel);
    }
    GX_SetBankForTexPltt(gGxTexPlttLoadBank);
    gGxTexPlttLoadBank = 0;
    gGxTexPlttLoadAddress = 0;
}
