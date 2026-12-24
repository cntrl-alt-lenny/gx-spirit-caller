#include <nitro/gx.h>
#include <nitro/mi.h>

extern int gGxDmaChannel;
extern int data_021a6240;

void func_0208f1c0(void)
{
    if (gGxDmaChannel != -1) {
        MI_WaitDma(gGxDmaChannel);
    }
    GX_SetBankForSubBGExtPltt(data_021a6240);
    data_021a6240 = 0;
}
