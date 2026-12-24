#pragma thumb on
#include "ov004_warp.h"

/* Hands the settings out. */
int Ov004_GetWarpSettings(WarpSettings *out) {
    memcpy(out, &gOv004_WarpSettings, sizeof(*out));
    return 1;
}
