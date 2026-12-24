#include "../game/ov011_core.h"

/* Where the bar of the upper screen is, with 12 fraction bits: it slides in and out. */
int Ov011_GetBarY(void) {
    return FX((Ov000_GetTimeBarHeight() << 3) - 32);
}
