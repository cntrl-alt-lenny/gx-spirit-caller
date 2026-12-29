#include "../game/dwc_session.h"

extern unsigned char gDwcApFreeSpotName[];
extern unsigned char DwcAp_CollectSavedNetworks(DwcApWork *g);

unsigned char DwcAp_BuildSavedAndFreeSpotList(DwcApWork *g) {
    DwcApCandidate *it = g->candidates;
    unsigned char n = DwcAp_CollectSavedNetworks(g);

    it += n;

    if (g->unkA == 0 || g->unkA == 6) {
        MI_CpuCopyBytes(gDwcApFreeSpotName, it->ssid, 8);
        it->ssidLength = 8;
        it->kind = 8;
        n++;
    }
    return n;
}
