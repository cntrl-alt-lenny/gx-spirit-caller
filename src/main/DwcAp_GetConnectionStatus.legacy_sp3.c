/* How far the connection is, from the detailed state: 0 not begun, 1 to 3 on the way, 5 connected,
 * 4 for three states that are neither (meaning open), and the error, below 0, after a failure. */

#include "game/dwc_ap.h"

int DwcAp_GetConnectionStatus(void) {
    unsigned int r = DwcAp_GetState();
    if (r <= 1) {
        return 0;
    }
    if (r < 7) {
        return 1;
    }
    if (r == 9) {
        return 4;
    }
    if (r < 0xa) {
        return 2;
    }
    if (r == 0xb) {
        return 4;
    }
    if (r < 0x10) {
        return 3;
    }
    if (r == 0x10) {
        return 5;
    }
    if (r == 0x11) {
        return 4;
    }
    return DwcAp_GetConnectionError();
}
