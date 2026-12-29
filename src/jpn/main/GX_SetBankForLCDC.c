#include "../game/vram_banks.h"
#include <nitro/gx.h>

void GX_SetBankForLCDC(int banks) {
    gVramBankState[0] = gVramBankState[0] | banks;
    GX_VRAMCNT_SetLCDC_(banks);
}
