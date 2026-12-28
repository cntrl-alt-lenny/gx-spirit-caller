#include "../game/dwc_session.h"

extern unsigned int DwcAp_GetState(void);
extern void *DwcAp_GetWorkBlock(int sel);
extern int DwcAp_RecordAccessPoint(int kind, DwcApFound *rec, int flag, DwcApWork *g);
extern int DwcAp_GetSsidType(DwcApFound *rec,int n,DwcApCandidate *items);
extern int DwcAp_FindApType(DwcApFound *rec,DwcApWork *g);
extern void DwcAp_MoveFoundApUp(int idx,DwcApWork *g);
extern void DwcAp_MarkChannel(unsigned int n);
void DwcAp_HandleFoundAccessPoint(DwcApFound *rec) {
    int result = -1;
    unsigned char flag;
    DwcApWork *g;
    g = DwcAp_GetWorkBlock(0x10);

    ((unsigned char *)DwcAp_GetWorkBlock(1))[0xb] = 1;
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
        if (result >= 0) g->foundState[g->candidate].isDone = 1;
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



