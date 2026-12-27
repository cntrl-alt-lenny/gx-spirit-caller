#include <nitro/gx.h>

extern unsigned short gVramBankState;

void GX_SetBankForLCDC(int banks) {
    gVramBankState = gVramBankState | banks;
    GX_VRAMCNT_SetLCDC_(banks);
}
