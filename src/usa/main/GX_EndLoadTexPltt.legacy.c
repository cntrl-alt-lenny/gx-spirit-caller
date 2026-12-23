#include <nitro/gx.h>
#include <nitro/mi.h>

extern int data_021023bc;
extern int data_021a6264;
extern int data_021a6260;

void GX_EndLoadTexPltt(void) {
    if (data_021023bc != -1) {
        MI_WaitDma(data_021023bc);
    }
    GX_SetBankForTexPltt(data_021a6264);
    data_021a6264 = 0;
    data_021a6260 = 0;
}
