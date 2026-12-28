#include "ov004_wifi.h"

extern int Ov004_GetWarpSettings(WarpSettings *out);

void Ov004_SaveWarpSettings(void) {
    WarpSettings settings;

    if (Ov004_GetWarpSettings(&settings) != 1) {
        OS_HaltForever();
    }
    Ov004_SaveWarpProfile(&settings);
}
