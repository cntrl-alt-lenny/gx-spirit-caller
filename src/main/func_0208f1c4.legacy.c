#include <nitro/gx.h>
#include <nitro/mi.h>

extern int data_0210249c;
extern int data_021a6338;

void func_0208f1c4(void)
{
    if (data_0210249c != -1) {
        MI_WaitDma(data_0210249c);
    }
    GX_SetBankForSubOBJExtPltt(data_021a6338);
    data_021a6338 = 0;
}
