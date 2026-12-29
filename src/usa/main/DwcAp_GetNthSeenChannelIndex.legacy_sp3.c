#include "../game/dwc_session.h"
#include "../game/dwc_ap.h"
#include "../game/dwc_ap_scan.h"

signed char DwcAp_GetNthSeenChannelIndex(int k) {
    DwcApWork *g = DwcAp_GetWorkBlock(0x10);
    unsigned char i;
    unsigned char n;
    unsigned int mask = g->channelMask;

    if (mask == 0) {
        return -1;
    }
    for (i = 0, n = 0; i < 0xd; i++) {
        if (mask & (1 << i)) {
            if (n == k) {
                return i;
            }
            n++;
        }
    }
    return -1;
}
