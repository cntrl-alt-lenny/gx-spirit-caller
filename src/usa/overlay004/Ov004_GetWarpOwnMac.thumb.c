#pragma thumb on
#include "ov004_warp.h"

/* Our address. */
int Ov004_GetWarpOwnMac(u8 *mac) {
    OS_GetMacAddress(mac);
    return 1;
}
