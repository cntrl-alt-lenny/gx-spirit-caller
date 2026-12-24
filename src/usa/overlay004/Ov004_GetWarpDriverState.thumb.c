#pragma thumb on
#include "ov004_warp.h"

/* How far the driver has come. */
int Ov004_GetWarpDriverState(void) {
    return gOv004_WarpDriverState;
}
