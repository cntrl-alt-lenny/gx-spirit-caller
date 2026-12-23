/* resetBankForX_: reads *p, zeroes *p, OR-accumulates the read value
 * into data_021a6224, notifies GX_VRAMCNT_SetLCDC_ with it, and returns it.
 */
#include <nitro/gx.h>

extern unsigned short data_021a6224;

unsigned short resetBankForX_(unsigned short *p) {
    unsigned short val = *p;
    *p = 0;
    data_021a6224 |= val;
    GX_VRAMCNT_SetLCDC_(val);
    return val;
}
