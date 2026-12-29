#include "../game/dwc_ap_scan.h"
#include "../game/dwc_session.h"

unsigned char DwcAp_UpdateReadyFlagsAndCountUnready(DwcApWork *g) {
    int i;
    unsigned char n;

    n = 0;
    for (i = 0; i < g->foundCount; i++) {
        if (g->foundState[i].result == 0 && g->found[i].channel - 1 != g->foundState[i].channel) {
            g->foundState[i].isDone = 0;
            n++;
        } else {
            g->foundState[i].isDone = 1;
        }
    }
    return n;
}
