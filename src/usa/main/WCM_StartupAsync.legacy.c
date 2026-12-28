#include <nitro/os_irq.h>
#include <nitro/wcm.h>
#include <nitro/wm_state.h>
#include "../game/library_objects.h"
#include "../game/wireless_library.h"

extern WcmWork *gWcmWork;

extern void WcmConfigure(const WcmConfig *config, void (*notify)(void *event));
extern int WM_Enable(int callback);
extern void WcmWmcbIndication(WmEvent *event);
extern void WcmWmcbCommon(WmEvent *event);

/* Starts the wireless library for the manager; WcmWmcbCommon does the steps after the first.
 * `notify` gets every notice, `config` may be NULL. Returns a WCM_RESULT_. */
int WCM_StartupAsync(const WcmConfig *config, void (*notify)(void *event)) {
    int irq = OS_DisableIrq();
    WcmWork *work = gWcmWork;

    if (work == 0) {
        OS_RestoreIrq(irq);
        return WCM_RESULT_FAILED;
    }
    switch (work->phase) {
    case WCM_PHASE_INITIALIZED:
        WcmConfigure(config, notify);
        break;
    case WCM_PHASE_STARTING:
        OS_RestoreIrq(irq);
        return WCM_RESULT_IN_PROGRESS;
    case WCM_PHASE_IDLE:
        OS_RestoreIrq(irq);
        return WCM_RESULT_OK;
    default:
        OS_RestoreIrq(irq);
        return WCM_RESULT_FAILED;
    }
    switch (WM_Init((int)gWcmWork, (unsigned short)gWcmWork->dmaNo)) {
    case WM_ERRCODE_ILLEGAL_STATE:
        WcmSetPhase(WCM_PHASE_FATAL);
        OS_RestoreIrq(irq);
        return WCM_RESULT_FATAL;
    case WM_ERRCODE_WM_DISABLE:
        OS_RestoreIrq(irq);
        return WCM_RESULT_NO_WIRELESS;
    case WM_ERRCODE_FAILED:
    case WM_ERRCODE_OPERATING:
    case WM_ERRCODE_NO_DATASET:
    case WM_ERRCODE_INVALID_PARAM:
    default:
        WcmSetPhase(WCM_PHASE_FATAL);
        OS_RestoreIrq(irq);
        return WCM_RESULT_FATAL;
    case WM_ERRCODE_SUCCESS:
        break;
    }
    if (WM_GetAllowedChannel() == 0) {
        if (WM_Finish() != WM_ERRCODE_SUCCESS) {
            WcmSetPhase(WCM_PHASE_FATAL);
            OS_RestoreIrq(irq);
            return WCM_RESULT_FATAL;
        }
        OS_RestoreIrq(irq);
        return WCM_RESULT_NO_WIRELESS;
    }
    if (WM_SetIndCallback((void *)WcmWmcbIndication) != WM_ERRCODE_SUCCESS) {
        WcmSetPhase(WCM_PHASE_FATAL);
        OS_RestoreIrq(irq);
        return WCM_RESULT_FATAL;
    }
    switch (WM_Enable((int)WcmWmcbCommon)) {
    case WM_ERRCODE_OPERATING:
        WcmSetPhase(WCM_PHASE_STARTING);
        gWcmWork->notifyId = WCM_NOTICE_STARTUP;
        break;
    case WM_ERRCODE_FIFO_ERROR:
        WcmSetPhase(WCM_PHASE_ERROR);
        OS_RestoreIrq(irq);
        return WCM_RESULT_FAILED;
    case WM_ERRCODE_ILLEGAL_STATE:
    default:
        WcmSetPhase(WCM_PHASE_FATAL);
        OS_RestoreIrq(irq);
        return WCM_RESULT_FATAL;
    }
    OS_RestoreIrq(irq);
    return WCM_RESULT_STARTED;
}
