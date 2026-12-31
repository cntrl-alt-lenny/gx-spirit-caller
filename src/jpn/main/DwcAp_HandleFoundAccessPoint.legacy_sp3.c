#include "../game/dwc_ap.h"
#include "../game/dwc_ap_scan.h"
#include "../game/dwc_session.h"

void DwcAp_HandleFoundAccessPoint(DwcApFound *rec) {
    int result = -1;
    unsigned char flag;
    DwcApWork *g;
    g = DwcAp_GetWorkBlock(0x10);

    ((DwcApContext *)DwcAp_GetWorkBlock(1))->foundAccessPoint = 1;
    switch (DwcAp_GetState()) {
    case 3:
        flag = g->channel;
        if (rec->ssidLength == 0 || rec->ssid[0] == 0) {
            DwcAp_MarkChannel(rec->channel);
        } else if (rec->ssidLength == 1 || rec->ssid[0] == 0x20) {
            DwcAp_MarkChannel(rec->channel);
            result = DwcAp_GetSsidType(rec,g->candidateCount,g->candidates);
        } else {
            result = DwcAp_GetSsidType(rec,g->candidateCount,g->candidates);
        }
        break;
    case 4:
        flag = g->found[g->candidate].channel - 1;
        result = DwcAp_FindApType(rec,g);
        if (result >= 0) {
            g->foundState[g->candidate].isDone = 1;
        }
        break;
    case 5:
        flag = g->channel;
        result = DwcAp_GetSsidType(rec,1,&(g->candidates)[g->candidate]);
        if (result >= 0) {
            DwcApCandidate *item = &(g->candidates)[g->candidate];
            item->searchState = 1;
        }
        break;
    default: return;
    }
    if (result >= 0) {
        int index = DwcAp_RecordAccessPoint(result,rec,flag,g);
        DwcAp_MoveFoundApUp(index,g);
    }
}



