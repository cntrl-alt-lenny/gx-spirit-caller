#include "../game/dwc_session.h"

extern void DwcAp_StoreNewCandidate(unsigned char kind, DwcApFound *rec, int flag, DwcApWork *g);
extern void DwcAp_UpdateFoundAp(int idx, DwcApFound *rec, int flag, DwcApWork *g);

int DwcAp_RecordAccessPoint(int kind, DwcApFound *rec, int flag, DwcApWork *g) {
    unsigned char *mac;
    int i;
    int found = -1;

    for (i = 0; i < g->foundCount; i++) {
        mac = g->found[i].bssid;
        if (rec->bssid[0] == mac[0] && rec->bssid[1] == mac[1] && rec->bssid[2] == mac[2] &&
            rec->bssid[3] == mac[3] && rec->bssid[4] == mac[4] && rec->bssid[5] == mac[5]) {
            found = i;
            break;
        }
    }
    if (found == -1) {
        DwcAp_StoreNewCandidate(kind, rec, flag, g);
        found = 10;
        if (g->foundCount < 10) {
            g->foundCount++;
        }
    } else {
        DwcAp_UpdateFoundAp(found, rec, flag, g);
    }
    return found;
}
