#include <nitro/gx.h>

extern unsigned short gVramBankState;

void GX_SetBankForLCDC(int a0) {
    gVramBankState = gVramBankState | a0;
    GX_VRAMCNT_SetLCDC_(a0);
}
