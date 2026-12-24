#include <nitro/gx.h>
#include <nitro/mi.h>

extern int gGxDmaChannel;
extern int data_021a6344;
extern int data_021a6340;

void GX_EndLoadTexPltt(void) {
    if (gGxDmaChannel != -1) {
        MI_WaitDma(gGxDmaChannel);
    }
    GX_SetBankForTexPltt(data_021a6344);
    data_021a6344 = 0;
    data_021a6340 = 0;
}
