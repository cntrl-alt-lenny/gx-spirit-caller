#include <nitro/gx.h>
#include <nitro/mi.h>

extern int gGxDmaChannel;
extern int data_021a6258;

void func_0208f0dc(void)
{
    if (gGxDmaChannel != -1) {
        MI_WaitDma(gGxDmaChannel);
    }
    GX_SetBankForSubOBJExtPltt(data_021a6258);
    data_021a6258 = 0;
}
