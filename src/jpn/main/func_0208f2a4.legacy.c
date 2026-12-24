/* func_0208f2a4: if gGxDmaChannel isn't the sentinel -1, notifies
 * MI_WaitDma with it. Always forwards data_021a6248 to
 * GX_SetBankForOBJExtPltt, then clears both data_021a6248 and data_021a6244.
 */
#include <nitro/gx.h>
#include <nitro/mi.h>

extern int gGxDmaChannel;
extern int data_021a6248;
extern int data_021a6244;

void func_0208f2a4(void) {
    if (gGxDmaChannel != -1) {
        MI_WaitDma(gGxDmaChannel);
    }
    GX_SetBankForOBJExtPltt(data_021a6248);
    data_021a6248 = 0;
    data_021a6244 = 0;
}
