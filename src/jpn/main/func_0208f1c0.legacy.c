#include <nitro/gx.h>
#include <nitro/mi.h>

extern int data_021023bc;
extern int data_021a6240;

void func_0208f1c0(void)
{
    if (data_021023bc != -1) {
        MI_WaitDma(data_021023bc);
    }
    GX_SetBankForSubBGExtPltt(data_021a6240);
    data_021a6240 = 0;
}
