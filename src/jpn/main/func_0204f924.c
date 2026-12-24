/* func_0204f924: if DwcMatch_GetWork() is null return 0; set a0->f0 = it + 0x2c8;
 * return its f13 byte + 1. (Re-calls the accessor each use.) */
#include "../game/match_record.h"

int func_0204f924(int *a0){
    if (!DwcMatch_GetWork()) return 0;
    *a0 = (int)((char *)DwcMatch_GetWork() + 0x2c8);
    return DwcMatch_GetWork()->count + 1;
}
