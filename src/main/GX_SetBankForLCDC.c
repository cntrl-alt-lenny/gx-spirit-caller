#include <nitro/gx.h>

extern unsigned short data_021a6304;

void GX_SetBankForLCDC(int a0) {
    data_021a6304 = data_021a6304 | a0;
    GX_VRAMCNT_SetLCDC_(a0);
}
