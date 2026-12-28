#include "game/dwc_session.h"

extern unsigned char gDwcApFreeSpotName[];
extern unsigned char DwcAp_CollectSavedNetworks(DwcApWork *work);

unsigned char DwcAp_BuildSavedAndFreeSpotList(DwcApWork *work) {
    DwcApCandidate *out = work->candidates;
    unsigned char count = DwcAp_CollectSavedNetworks(work);

    out += count;

    if (work->unkA == 0 || work->unkA == 6) {
        func_02094688(gDwcApFreeSpotName, out->ssid, 8);
        out->ssidLength = 8;
        out->kind = DWC_AP_FREE_SPOT;
        count++;
    }
    return count;
}
