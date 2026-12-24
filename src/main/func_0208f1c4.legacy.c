#include <nitro/gx.h>
#include <nitro/mi.h>

extern int gGxDmaChannel;
extern int data_021a6338;

void func_0208f1c4(void)
{
    if (gGxDmaChannel != -1) {
        MI_WaitDma(gGxDmaChannel);
    }
    GX_SetBankForSubOBJExtPltt(data_021a6338);
    data_021a6338 = 0;
}
