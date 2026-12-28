#include "../game/dwc_session.h"

extern void *DwcAp_GetWorkBlock(int sel);
extern int DwcNetCheck_GetStatus(void);
extern unsigned int DwcAp_NormaliseNetworkKind(unsigned int x);
extern int DwcNetCheck_GetResultCode(void);
extern void DwcNetCheck_FreeResources(void);

/* State 14: waits for the connection check. Returns 14 while it runs, 15 when connected, and
 * 11 when it failed, marking the found network. */
int DwcAp_PollNetworkCheck(DwcApWork *work) {
    DwcApContext *context;
    int status;

    context = DwcAp_GetWorkBlock(1);
    status = DwcNetCheck_GetStatus();
    if (status != 0) {
        if (context->networkKind == DwcAp_NormaliseNetworkKind(work->networkKind)) {
            context->checkError = DwcNetCheck_GetResultCode();
        }

        DwcNetCheck_FreeResources();
        if (status == 11) {
            return 15;
        }

        work->foundState[work->joinIndex].result = 1;
        return 11;
    }
    return 14;
}
