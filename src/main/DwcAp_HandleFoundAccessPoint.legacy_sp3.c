#include "game/dwc_ap.h"
#include "game/dwc_ap_scan.h"
#include "game/dwc_session.h"

/* The scan found an access point: keeps it if it is one that we look for. An access point that hides
 * its name only marks its channel. */
void DwcAp_HandleFoundAccessPoint(DwcApFound *rec) {
    int result = -1;
    unsigned char channel;
    DwcApWork *work;
    work = DwcAp_GetWorkBlock(0x10);

    ((DwcApContext *)DwcAp_GetWorkBlock(1))->foundAccessPoint = 1;
    switch (DwcAp_GetState()) {
    case 3:
        channel = work->channel;
        if (rec->ssidLength == 0 || rec->ssid[0] == 0) {
            DwcAp_MarkChannel(rec->channel);
        } else if (rec->ssidLength == 1 || rec->ssid[0] == 0x20) {
            DwcAp_MarkChannel(rec->channel);
            result = DwcAp_GetSsidType(rec, work->candidateCount, work->candidates);
        } else {
            result = DwcAp_GetSsidType(rec, work->candidateCount, work->candidates);
        }
        break;
    case 4:
        channel = work->found[work->candidate].channel - 1;
        result = DwcAp_FindApType(rec, work);
        if (result >= 0) {
            work->foundState[work->candidate].isDone = 1;
        }
        break;
    case 5:
        channel = work->channel;
        result = DwcAp_GetSsidType(rec, 1, &(work->candidates)[work->candidate]);
        if (result >= 0) {
            DwcApCandidate *item = &(work->candidates)[work->candidate];
            item->searchState = 1;
        }
        break;
    default: return;
    }
    if (result >= 0) {
        int index = DwcAp_RecordAccessPoint(result, rec, channel, work);
        DwcAp_MoveFoundApUp(index, work);
    }
}
