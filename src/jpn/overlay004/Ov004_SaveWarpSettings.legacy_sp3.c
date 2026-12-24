#include "ov004_wifi.h"

extern int Ov004_GetWarpSettings(WarpSettings *settings);

void Ov004_SaveWarpSettings(void) {
    WarpSettings settings;

    if (Ov004_GetWarpSettings(&settings) != 1) {
        func_02093b08();
    }
    Ov004_SaveWarpProfile(&settings);
}
