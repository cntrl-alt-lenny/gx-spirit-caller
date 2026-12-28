#include "../game/dwc_session.h"

extern void DwcAp_RecordError(int a0);
extern int WCM_EndSearchAsync(void);

int DwcAp_SelectCandidate(DwcApWork *g, int r) {
    unsigned int i;
    unsigned int count;

    if (r == 0x11) {
        return r;
    }
    count = g->foundCount;
    for (i = 0; i < count; i = (unsigned char)(i + 1)) {
        if (g->foundState[i].result == 0) {
            break;
        }
    }
    if (r == 6) {
        if (count == i) {
            if (i == 0) {
                DwcAp_RecordError(5);
            } else {
                DwcAp_RecordError(6);
            }
            return 0x11;
        }
    } else {
        if (count == 0) {
            return r;
        }
        if (count == i) {
            return r;
        }
        if (g->foundState[i].level < 0x14) {
            return r;
        }
    }
    g->joinIndex = i;
    if (WCM_EndSearchAsync() != 1) {
        g->unkd0e = r;
        r = 7;
    }
    return r;
}
