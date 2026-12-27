#include <nitro/gx.h>
#include <nitro/mi.h>

extern int gGxDmaChannel;
extern int data_021a6268, data_021a6270, data_021a626c, data_021a625c;

void GX_EndLoadTex(void) {
    if (gGxDmaChannel != -1) {
        MI_WaitDma(gGxDmaChannel);
    }
    GX_SetBankForTex(data_021a6268);
    data_021a6270 = 0;
    data_021a626c = 0;
    data_021a625c = 0;
    data_021a6268 = 0;
}
