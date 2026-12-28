typedef unsigned char u8;
#include "../game/dwc_session.h"

static inline int copy(DwcApCandidate *out, u8 *src, int kind) {
    u8 n = 0;
    while (n < 32) {
        if (src[n] == 0) break;
        out->ssid[n] = src[n];
        n++;
    }
    if (n != 0) {
        out->ssidLength = n;
        out->kind = kind;
        return 1;
    }
    return 0;
}
unsigned char DwcAp_CollectSavedNetworks(DwcApWork *g) {
    int i;
    u8 count = 0;
    DwcSettingsPage *rec = g->pages;
    i = 0;
    DwcApCandidate *out = g->candidates;
    for (; i < 3; i++, rec++) {
        if (g->unkA == 0 || g->unkA == i + 1) {
            if (rec->status != 0xff) {
                if (copy(out, rec->ssid, i)) { count++; out++; }
                if (rec->status == 1) {
                    if (copy(out, rec->alternateSsid, i + 3)) { count++; out++; }
                }
            }
        }
    }
    return count;
}


