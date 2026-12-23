#include <nitro/gx.h>
#include <nitro/mi.h>

extern int data_0210249c;
extern int data_021a6334;
extern int data_021a6330;
extern int data_021a632c;

void GX_EndLoadBGExtPltt(void) {
    if (data_0210249c != -1) {
        MI_WaitDma(data_0210249c);
    }
    GX_SetBankForBGExtPltt(data_021a6334);
    data_021a6334 = 0;
    data_021a6330 = 0;
    data_021a632c = 0;
}
