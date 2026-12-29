/* Match the absolute error code and return the first matching index, or -1. */

#include "../game/wifi_error.h"

int Wifi_FindErrorText(int p, int b) {
    int i;
    if (b < 0) b = -b;
    for (i = 0; i < 0xd; i++) {
        if (gWifiErrorTextMatchers[i](p, b) == 1) return i;
    }
    return ~0;
}
