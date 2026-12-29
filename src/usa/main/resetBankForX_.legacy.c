/* resetBankForX_: reads *p, zeroes *p, OR-accumulates the read value
 * into gVramBankState, notifies GX_VRAMCNT_SetLCDC_ with it, and returns it.
 */
#include "../game/vram_banks.h"
#include "../game/vram_reset.h"
#include <nitro/gx.h>

unsigned short resetBankForX_(unsigned short *p) {
    unsigned short val = *p;
    *p = 0;
    gVramBankState[0] |= val;
    GX_VRAMCNT_SetLCDC_(val);
    return val;
}
