#include "ov004_wifi.h"

extern int Ov004_GetWarpSettings(WarpSettings *out);

int Ov004_GetWarpState(void) {
    WarpSettings settings;

    switch (gOv004_WarpStatus->step) {
    case 0:
    case WARP_STEP_STARTED:
    case WARP_STEP_FOUND:
    case WARP_STEP_HAS_KEY:
        return 0;
    case WARP_STEP_SCANNED:
        return 1;
    case WARP_STEP_ANSWERED:
        return 2;
    case WARP_STEP_DONE:
        if (Ov004_GetWarpSettings(&settings) != 1) {
            OS_HaltForever();
        }
        if (settings.security >= 0 && settings.security <= 3 && settings.keyIndex == 1) {
            return 3;
        }
        return 5;
    case WARP_STEP_ENDED:
        return 4;
    }
}
