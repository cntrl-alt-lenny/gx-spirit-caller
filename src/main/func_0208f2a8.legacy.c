#include <nitro/gx.h>
#include <nitro/mi.h>

extern int data_0210249c;
extern int data_021a6320;

void func_0208f2a8(void)
{
    if (data_0210249c != -1) {
        MI_WaitDma(data_0210249c);
    }
    GX_SetBankForSubBGExtPltt(data_021a6320);
    data_021a6320 = 0;
}
