#include <nitro/gx.h>

extern unsigned short data_021a6224;

void GX_SetBankForLCDC(int a0) {
    data_021a6224 = data_021a6224 | a0;
    GX_VRAMCNT_SetLCDC_(a0);
}
