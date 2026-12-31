/* Match the type and absolute code. Index 12 accepts all remaining errors. */

#include "../game/wifi_error.h"

int Wifi_FindErrorText(int p, int b) {
    int i;
    if (b < 0) {
        b = -b;
    }
    for (i = 0; i < 0xd; i++) {
        if (gWifiErrorTextMatchers[i](p, b) == 1) {
            return i;
        }
    }
    return ~0;
}
