/* GX_DisableBankForLCDC: thunk — `disableBankForX_(gVramBankState)`. */

#include "../game/vram_banks.h"
#include "../game/scene2d.h"

extern unsigned int disableBankForX_(unsigned short *p);

int GX_DisableBankForLCDC(void) {
    return disableBankForX_(gVramBankState);
}
