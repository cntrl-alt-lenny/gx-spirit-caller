#include <nitro/gx.h>
#include <nitro/mi.h>

extern int data_021023bc;
extern int data_021a6254;
extern int data_021a6250;
extern int data_021a624c;

void GX_EndLoadBGExtPltt(void) {
    if (data_021023bc != -1) {
        MI_WaitDma(data_021023bc);
    }
    GX_SetBankForBGExtPltt(data_021a6254);
    data_021a6254 = 0;
    data_021a6250 = 0;
    data_021a624c = 0;
}
