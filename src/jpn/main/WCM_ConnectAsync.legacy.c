#include <nitro/mi.h>
#include <nitro/os_irq.h>
#include <nitro/wcm.h>
#include "game/library_objects.h"
#include "../game/wireless_library.h"

#define WEP_KEY_SIZE 0x50
#define RATES_1_AND_2_MBIT 3    /* (guess) bits 0 and 1 of the rates */

typedef struct WepOptions {
    unsigned char mode;         /* 0: no key */
    unsigned char keyId;        /* (guess) as WcmWork.wepKeyId */
    unsigned char key[WEP_KEY_SIZE];
} WepOptions;

extern WcmWork *gWcmWork;
extern void func_02094688(const void *src, void *dst, unsigned int size);
extern unsigned int WCM_UpdateOption(unsigned int flags);
extern void WcmWmcbCommon(WmEvent *event);

/* Begins to join an access point; WcmWmcbCommon does the steps after the first. Without wep no key
 * is used. Returns a WCM_RESULT_. */
int WCM_ConnectAsync(WcmBssDesc *bssDesc, WepOptions *wep, unsigned int flags) {
    int irq = OS_DisableIrq();
    WcmWork *work = gWcmWork;

    if (work == 0) {
        OS_RestoreIrq(irq);
        return WCM_RESULT_FAILED;
    }
    switch (work->phase) {
    case WCM_PHASE_IDLE:
        if (bssDesc == 0) {
            OS_RestoreIrq(irq);
            return WCM_RESULT_FAILED;
        }
        if (bssDesc->gameInfoLength != 0) {
            OS_RestoreIrq(irq);
            return WCM_RESULT_FAILED;
        }
        if (wep != 0) {
            if (wep->mode >= 4 || wep->keyId >= 4) {
                OS_RestoreIrq(irq);
                return WCM_RESULT_FAILED;
            }
            gWcmWork->wepMode = wep->mode;
            gWcmWork->wepKeyId = wep->keyId;
            if (gWcmWork->wepMode == 0) {
                MI_CpuFill8(gWcmWork->wepKey, 0, WEP_KEY_SIZE);
            } else {
                func_02094688(wep->key, gWcmWork->wepKey, WEP_KEY_SIZE);
            }
        } else {
            /* wepMode and wepKeyId follow the key */
            MI_CpuFill8(work->wepKey, 0, WEP_KEY_SIZE + 2);
        }
        func_02094688(bssDesc, gWcmWork->bssDesc, WCM_BSS_DESC_SIZE);
        gWcmWork->bss.supportedRates = gWcmWork->bss.basicRates | RATES_1_AND_2_MBIT;
        WCM_UpdateOption(flags);
        break;
    case WCM_PHASE_CONNECTING:
        OS_RestoreIrq(irq);
        return WCM_RESULT_IN_PROGRESS;
    case WCM_PHASE_CONNECTED:
        OS_RestoreIrq(irq);
        return WCM_RESULT_OK;
    default:
        OS_RestoreIrq(irq);
        return WCM_RESULT_FAILED;
    }
    switch (WM_SetLifeTime((int)WcmWmcbCommon, 0xffff, 0x50, 0xffff, 0xffff)) {
    case WM_ERRCODE_OPERATING:
        WcmSetPhase(WCM_PHASE_CONNECTING);
        gWcmWork->notifyId = WCM_NOTICE_CONNECT;
        break;
    case WM_ERRCODE_FIFO_ERROR:
        OS_RestoreIrq(irq);
        return WCM_RESULT_FIFO_ERROR;
    case WM_ERRCODE_ILLEGAL_STATE:
    default:
        WcmSetPhase(WCM_PHASE_FATAL);
        OS_RestoreIrq(irq);
        return WCM_RESULT_FATAL;
    }
    OS_RestoreIrq(irq);
    return WCM_RESULT_STARTED;
}
