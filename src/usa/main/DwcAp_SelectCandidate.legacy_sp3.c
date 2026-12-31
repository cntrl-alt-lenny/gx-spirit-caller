#include "../game/dwc_ap.h"
#include "../game/dwc_ap_scan.h"
#include "../game/wireless_scan.h"
#include "../game/dwc_session.h"
#include "../game/library_objects.h"

/* Only step 6 can select a network below signal level 20. */
int DwcAp_SelectCandidate(DwcApWork *work, int state) {
    unsigned int i;
    unsigned int count;

    if (state == 0x11) {
        return state;
    }
    count = work->foundCount;
    for (i = 0; i < count; i = (unsigned char)(i + 1)) {
        if (work->foundState[i].result == 0) {
            break;
        }
    }
    if (state == 6) {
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
            return state;
        }
        if (count == i) {
            return state;
        }
        if (work->foundState[i].level < 20) {
            return state;
        }
    }
    work->joinIndex = i;
    if (WCM_EndSearchAsync() != WCM_RESULT_FAILED) {
        work->searchStateAtSelection = state;
        state = 7;
    }
    return state;
}
