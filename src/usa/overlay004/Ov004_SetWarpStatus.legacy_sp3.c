#include "ov004_wifi.h"

/* WARPSTAR's thread reports here. */
void Ov004_SetWarpStatus(WarpStatus *status) {
    *gOv004_WarpStatus = *status;
}
