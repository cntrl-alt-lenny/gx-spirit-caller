#include <nitro/mi.h>
#include "../game/dwc_session.h"

extern void *DwcAp_GetWorkBlock(int sel);
extern unsigned char DwcAp_BuildSavedAndFreeSpotList(DwcApWork *work);
extern unsigned char DwcAp_UpdateReadyFlagsAndCountUnready(DwcApWork *work);
extern unsigned char DwcAp_FindFirstUntried(void *a);
extern int DwcAp_BuildNetworkNameList(DwcApWork *work);

/* Makes the list of networks to try: 0 the saved ones and free spots, 1 starts again on the
 * found ones that have something left to try, 2 network names. Returns candidateCount. */
int DwcAp_BuildScanList(int kind) {
    DwcApWork *work = DwcAp_GetWorkBlock(0x10);

    switch (kind) {
    case 0:
        Fill32(0, work->candidates, sizeof(work->candidates));
        work->candidateCount = DwcAp_BuildSavedAndFreeSpotList(work);
        break;
    case 1:
        work->candidateCount = DwcAp_UpdateReadyFlagsAndCountUnready(work);
        work->candidate = DwcAp_FindFirstUntried(work);
        break;
    case 2:
        Fill32(0, work->candidates, sizeof(work->candidates));
        work->candidate = 0;
        work->candidateCount = DwcAp_BuildNetworkNameList(work);
        break;
    default:
        break;
    }
    return work->candidateCount;
}
