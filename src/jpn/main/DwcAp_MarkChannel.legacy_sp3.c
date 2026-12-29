#include "../game/dwc_session.h"
#include "../game/dwc_ap.h"
#include "../game/dwc_ap_scan.h"

void DwcAp_MarkChannel(unsigned int n) {
    DwcApWork *g = DwcAp_GetWorkBlock(0x10);

    if (n > 0xd) {
        n = 0xd;
    }
    g->channelMask |= 1 << (n - 1);
}
