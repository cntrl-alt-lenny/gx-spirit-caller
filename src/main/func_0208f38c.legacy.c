/* func_0208f38c: if data_0210249c isn't the sentinel -1, notifies
 * MI_WaitDma with it. Always forwards data_021a6328 to
 * GX_SetBankForOBJExtPltt, then clears both data_021a6328 and data_021a6324.
 */
#include <nitro/gx.h>
#include <nitro/mi.h>

extern int data_0210249c;
extern int data_021a6328;
extern int data_021a6324;

void func_0208f38c(void) {
    if (data_0210249c != -1) {
        MI_WaitDma(data_0210249c);
    }
    GX_SetBankForOBJExtPltt(data_021a6328);
    data_021a6328 = 0;
    data_021a6324 = 0;
}
