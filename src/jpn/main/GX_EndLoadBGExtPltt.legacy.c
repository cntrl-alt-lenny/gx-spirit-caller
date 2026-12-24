#include <nitro/gx.h>
#include <nitro/mi.h>

extern int gGxDmaChannel;
extern int data_021a6254;
extern int data_021a6250;
extern int data_021a624c;

void GX_EndLoadBGExtPltt(void) {
    if (gGxDmaChannel != -1) {
        MI_WaitDma(gGxDmaChannel);
    }
    GX_SetBankForBGExtPltt(data_021a6254);
    data_021a6254 = 0;
    data_021a6250 = 0;
    data_021a624c = 0;
}
