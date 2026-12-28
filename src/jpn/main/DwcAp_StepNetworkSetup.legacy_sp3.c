#include <nitro/wcm.h>
#include "../game/dwc_session.h"

extern unsigned int DwcAp_GetState(void);
extern void *DwcAp_GetWorkBlock(int sel);
extern int DwcAp_StartSockets(DwcApWork *work);
extern int DwcAp_WaitForHostAddress(DwcApWork *work);
extern int DwcAp_StartNetworkCheck(void);
extern int DwcAp_PollNetworkCheck(DwcApWork *work);
extern int DwcAp_RecordSelectedKind(DwcApWork *work);
extern int DwcAp_StepSocketCleanup(void);
extern void DwcNetCheck_StopWorker(void);
extern void DwcNetCheck_FreeResources(void);

/* One step from association to a checked connection (states 10 to 15). Outside wireless phase 9,
 * states 11 (the clean-up) and 15 go on as usual; any other marks the found network as failed and
 * goes to state 11. */
unsigned int DwcAp_StepNetworkSetup(void) {
    unsigned int state = DwcAp_GetState();
    DwcApWork *work = DwcAp_GetWorkBlock(0x10);

    if (WCM_GetPhase() == 9) {
        switch (state) {
        case 10:
            state = DwcAp_StartSockets(work);
            break;
        case 12:
            state = DwcAp_WaitForHostAddress(work);
            break;
        case 13:
            state = DwcAp_StartNetworkCheck();
            break;
        case 14:
            state = DwcAp_PollNetworkCheck(work);
            break;
        case 15:
            state = DwcAp_RecordSelectedKind(work);
            break;
        case 11:
            state = DwcAp_StepSocketCleanup();
            break;
        }
    } else {
        switch (state) {
        case 15:
            state = DwcAp_RecordSelectedKind(work);
            break;
        case 11:
            state = DwcAp_StepSocketCleanup();
            break;
        case 14:
            DwcNetCheck_StopWorker();
            DwcNetCheck_FreeResources();
        default:
            work->foundState[work->joinIndex].result = 2;
            state = 11;
            break;
        }
    }
    return state;
}
