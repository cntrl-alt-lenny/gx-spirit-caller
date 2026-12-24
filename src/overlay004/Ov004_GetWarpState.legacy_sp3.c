#include "ov004_wifi.h"

extern int Ov004_GetWarpSettings(WarpSettings *settings);

int Ov004_GetWarpState(void) {
    WarpSettings settings;

    switch (gOv004_WarpStatus->step) {
    case 0:
    case 1:
    case 3:
    case 5:
        return 0;
    case 2:
        return 1;
    case 4:
        return 2;
    case 6:
        if (Ov004_GetWarpSettings(&settings) != 1) {
            func_02093bfc();
        }
        if (settings.security >= 0 && settings.security <= 3 && settings.keyIndex == 1) {
            return 3;
        }
        return 5;
    case 7:
        return 4;
    }
}
