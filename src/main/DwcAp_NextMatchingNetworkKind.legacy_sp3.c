#include "game/dwc_ap.h"
#include "game/dwc_ap_scan.h"
#include <runtime/string_compare.h>

#include "game/dwc_session.h"

typedef struct entry_0203e204_t entry_0203e204_t;
extern int DwcAp_ClassifyFreeSpot(entry_0203e204_t *rec);

/* Return the first match and mark later candidates. Each subsequent call takes and clears
 * one marked match until none remain. */
unsigned char DwcAp_NextMatchingNetworkKind(DwcApWork *work) {
    DwcApFound *network = &work->found[work->joinIndex];
    int result = 0;
    int i, matches;
    if (work->hasMoreMatches == 0) {
        matches = 0;
        if (network->ssidLength == sizeof(network->ssid)) {
            result = DwcAp_GetUsbOrShapKind(network);
            if (result > 0) {
                matches++;
            } else {
                result = 0;
            }
        } else if (network->ssidLength == 8) {
            result = DwcAp_ClassifyFreeSpot((entry_0203e204_t *)network);
            if (result != 0) {
                matches++;
            } else {
                result = 0;
            }
        }
        for (i = 0; i < work->candidateCount; i++) {
            if (network->ssidLength == work->candidates[i].ssidLength &&
                strncmp(network->ssid, work->candidates[i].ssid, network->ssidLength) == 0) {
                if (matches == 0) {
                    result = work->candidates[i].kind;
                } else {
                    work->candidates[i].matchState = 1;
                    work->hasMoreMatches = 1;
                }
                matches++;
            }
        }
    } else {
        i = 0;
        matches = 0;
        for (; i < work->candidateCount; i++) {
            if (work->candidates[i].matchState == 1) {
                if (matches == 0) {
                    work->candidates[i].matchState = 0;
                    result = work->candidates[i].kind;
                }
                matches++;
            }
        }
        if (matches == 1) {
            work->hasMoreMatches = 0;
        }
    }
    return result;
}

