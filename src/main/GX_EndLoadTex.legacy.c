#include <nitro/gx.h>
#include <nitro/mi.h>

extern int gGxDmaChannel;
extern int data_021a6348, data_021a6350, data_021a634c, data_021a633c;

void GX_EndLoadTex(void) {
    if (gGxDmaChannel != -1) {
        MI_WaitDma(gGxDmaChannel);
    }
    GX_SetBankForTex(data_021a6348);
    data_021a6350 = 0;
    data_021a634c = 0;
    data_021a633c = 0;
    data_021a6348 = 0;
}
