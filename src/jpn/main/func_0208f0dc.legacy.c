#include <nitro/gx.h>
#include <nitro/mi.h>

extern int data_021023bc;
extern int data_021a6258;

void func_0208f0dc(void)
{
    if (data_021023bc != -1) {
        MI_WaitDma(data_021023bc);
    }
    GX_SetBankForSubOBJExtPltt(data_021a6258);
    data_021a6258 = 0;
}
