#include <nitro/os_cache.h>
#include <nitro/os_irq.h>
#include <nitro/wcm.h>
#include "../game/library_objects.h"
#include "../game/wireless_library.h"

extern WcmWork *gWcmWork;
extern void WcmEditScanExParam(char *bssid, unsigned char *ssid, unsigned int option);
extern void WcmWmcbScanEx(WmEvent *event);

int WCM_BeginSearchAsync(void *a, void *b, unsigned int c) {
    int mask = OS_DisableIrq();
    WcmWork *work = gWcmWork;

    if (work == 0) {
        OS_RestoreIrq(mask);
        return WCM_RESULT_FAILED;
    }
    switch (work->phase) {
    case WCM_PHASE_SEARCH_STARTING:
        WcmEditScanExParam(a, b, c);
        OS_RestoreIrq(mask);
        return WCM_RESULT_IN_PROGRESS;
    case WCM_PHASE_SEARCHING:
        WcmEditScanExParam(a, b, c);
        OS_RestoreIrq(mask);
        return WCM_RESULT_OK;
    default:
        OS_RestoreIrq(mask);
        return WCM_RESULT_FAILED;
    case WCM_PHASE_IDLE:
        WcmEditScanExParam(a, b, c);
        break;
    }
    DC_InvalidateRange(gWcmWork->scanParam.scanBuffer, gWcmWork->scanParam.scanBufferSize);
    gWcmWork->scanCount++;
    switch (WM_StartScanEx(WcmWmcbScanEx, &gWcmWork->scanParam)) {
    case WM_ERRCODE_OPERATING:
        WcmSetPhase(WCM_PHASE_SEARCH_STARTING);
        gWcmWork->notifyId = WCM_NOTICE_BEGIN_SEARCH;
        break;
    case WM_ERRCODE_FIFO_ERROR:
        OS_RestoreIrq(mask);
        return WCM_RESULT_FIFO_ERROR;
    case WM_ERRCODE_ILLEGAL_STATE:
    default:
        WcmSetPhase(WCM_PHASE_FATAL);
        OS_RestoreIrq(mask);
        return WCM_RESULT_FATAL;
    }
    OS_RestoreIrq(mask);
    return WCM_RESULT_STARTED;
}
