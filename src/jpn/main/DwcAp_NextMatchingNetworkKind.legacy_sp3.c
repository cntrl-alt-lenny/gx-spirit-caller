#include <runtime/string_compare.h>

#include "../game/dwc_session.h"
typedef struct { char pad[0xc]; unsigned char name[0x20]; } entry_0203e204_t;
extern int DwcAp_GetUsbOrShapKind(DwcApFound *rec);
extern int DwcAp_ClassifyFreeSpot(entry_0203e204_t *rec);
unsigned char DwcAp_NextMatchingNetworkKind(DwcApWork *g) {
    DwcApFound *e = &g->found[g->joinIndex];
    int result = 0;
    int i, n;
    if (g->unkd0c == 0) {
        n = 0;
        if (e->ssidLength == 0x20) {
            result = DwcAp_GetUsbOrShapKind(e);
            if (result > 0) n++;
            else result = 0;
        } else if (e->ssidLength == 8) {
            result = DwcAp_ClassifyFreeSpot((entry_0203e204_t *)e);
            if (result != 0) n++;
            else result = 0;
        }
        for (i = 0; i < g->candidateCount; i++) {
            if (e->ssidLength == g->candidates[i].ssidLength && strncmp(e->ssid, g->candidates[i].ssid, e->ssidLength) == 0) {
                if (n == 0) result = g->candidates[i].kind;
                else { g->candidates[i].matchState = 1; g->unkd0c = 1; }
                n++;
            }
        }
    } else {
        i = 0;
        n = 0;
        for (; i < g->candidateCount; i++) {
            if (g->candidates[i].matchState == 1) {
                if (n == 0) { g->candidates[i].matchState = 0; result = g->candidates[i].kind; }
                n++;
            }
        }
        if (n == 1) g->unkd0c = 0;
    }
    return result;
}


