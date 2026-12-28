#include <nitro/mi.h>

#include "../game/dwc_session.h"
extern int DwcAp_FillOptionsForNetworkKind(DwcApWork *g, int kind, WepOptions *out);
extern unsigned char DwcAp_NextMatchingNetworkKind(DwcApWork *g);
static inline int flag(DwcApFound *e) {
    int bit = (e->flags >> 4) & 1;
    return bit;
}
int DwcAp_PrepareFoundNetwork(DwcApWork *g) {
    DwcApFound *e = &g->found[g->joinIndex];
    g->networkKind = DwcAp_NextMatchingNetworkKind(g);
    MI_CpuFill8(&g->wep, 0, sizeof(g->wep));
    if (DwcAp_FillOptionsForNetworkKind(g, g->networkKind, &g->wep)) {
        g->unkd0b = 1;
        if (flag(e) == 0) {
            g->foundState[g->joinIndex].result = 3;
            return 9;
        }
        if (g->networkKind == 6 && e->ssid[9] == 0) {
            g->foundState[g->joinIndex].result = 3;
            return 9;
        }
    } else {
        g->unkd0b = 0;
        if (flag(e) == 1) {
            g->foundState[g->joinIndex].result = 3;
            return 9;
        }
    }
    g->unkd14[1] = 0;
    g->unkd14[0] = 0;
    return 8;
}

