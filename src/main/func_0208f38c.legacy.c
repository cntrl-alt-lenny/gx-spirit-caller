/* func_0208f38c: if gGxDmaChannel isn't the sentinel -1, notifies
 * MI_WaitDma with it. Always forwards data_021a6328 to
 * GX_SetBankForOBJExtPltt, then clears both data_021a6328 and data_021a6324.
 */
#include <nitro/gx.h>
#include <nitro/mi.h>

extern int gGxDmaChannel;
extern int data_021a6328;
extern int data_021a6324;

void func_0208f38c(void) {
    if (gGxDmaChannel != -1) {
        MI_WaitDma(gGxDmaChannel);
    }
    GX_SetBankForOBJExtPltt(data_021a6328);
    data_021a6328 = 0;
    data_021a6324 = 0;
}
