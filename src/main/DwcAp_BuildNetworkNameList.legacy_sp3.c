#include "game/network_text.h"

typedef unsigned char u8;
#include "game/dwc_session.h"

extern unsigned char DwcAp_CollectSavedNetworks(DwcApWork *work);
extern u8 gDwcApWayportNetworkName[];
extern u8 gDwcApWfcNetworkName[];

int DwcAp_BuildNetworkNameList(DwcApWork *work) {
    int count;
    DwcApCandidate *out = work->candidates;
    count = DwcAp_CollectSavedNetworks(work);
    out += count;
    if (work->unkA == 0 || work->unkA == 4) {
        func_02094688(gDwcApUsbNetworkName, out->ssid, 8);
        out->ssidLength = 8;
        out->kind = DWC_AP_USB;
        count = (u8)(count + 1);
        out++;
    }
    if (work->unkA == 0 || work->unkA == 7) {
        func_02094688(gDwcApWayportNetworkName, out->ssid, 8);
        out->ssidLength = 8;
        out->kind = DWC_AP_WAYPORT;
        count = (u8)(count + 1);
        out++;
    }
    if (work->unkA == 0 || work->unkA == 8) {
        func_02094688(gDwcApWfcNetworkName, out->ssid, 11);
        out->ssidLength = 11;
        out->kind = DWC_AP_WFC;
        count = (u8)(count + 1);
    }
    return count;
}

