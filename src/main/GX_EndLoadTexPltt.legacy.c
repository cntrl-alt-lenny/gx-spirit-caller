#include <nitro/gx.h>
#include <nitro/mi.h>

extern int data_0210249c;
extern int data_021a6344;
extern int data_021a6340;

void GX_EndLoadTexPltt(void) {
    if (data_0210249c != -1) {
        MI_WaitDma(data_0210249c);
    }
    GX_SetBankForTexPltt(data_021a6344);
    data_021a6344 = 0;
    data_021a6340 = 0;
}
