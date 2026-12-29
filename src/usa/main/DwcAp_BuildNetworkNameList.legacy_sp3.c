typedef unsigned char u8;
#include "../game/dwc_session.h"

extern unsigned char DwcAp_CollectSavedNetworks(DwcApWork *g);
extern u8 gDwcApUsbNetworkName[];
extern u8 gDwcApWayportNetworkName[];
extern u8 gDwcApWfcNetworkName[];
int DwcAp_BuildNetworkNameList(DwcApWork *g) {
    int n;
    DwcApCandidate *out = g->candidates;
    n = DwcAp_CollectSavedNetworks(g);
    out += n;
    if (g->unkA == 0 || g->unkA == 4) {
        MI_CpuCopyBytes(gDwcApUsbNetworkName, out->ssid, 8);
        out->ssidLength = 8;
        out->kind = 6;
        n = (u8)(n + 1);
        out++;
    }
    if (g->unkA == 0 || g->unkA == 7) {
        MI_CpuCopyBytes(gDwcApWayportNetworkName, out->ssid, 8);
        out->ssidLength = 8;
        out->kind = 9;
        n = (u8)(n + 1);
        out++;
    }
    if (g->unkA == 0 || g->unkA == 8) {
        MI_CpuCopyBytes(gDwcApWfcNetworkName, out->ssid, 0xb);
        out->ssidLength = 0xb;
        out->kind = 0xa;
        n = (u8)(n + 1);
    }
    return n;
}


