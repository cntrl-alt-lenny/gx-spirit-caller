#include "../game/wireless_mutex.h"

#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include <nitro/wcm.h>

#include "../game/wireless_library.h"

#include "../game/library_objects.h"

extern WcmCpsifWork gWcmCpsifWork;
extern char gWCM_SendDcfThreadQueue[];
extern void WcmCpsifWmCallback(union WmEvent *e);
extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);
extern int WM_SetDCFData(WmCallback callback, const void *mac, void *data, unsigned int size);

/* Only WM_ERRCODE_OPERATING keeps the mutex locked while waiting for the callback. */
int WCM_SendDCFData(const void *address, const void *src, int size) {
    int irq;
    WcmWork *work;

    irq = OS_DisableIrq();
    if (WCMi_GetSystemWork() == 0) {
        OS_RestoreIrq(irq);
        return -1;
    }
    OS_LockMutex(&gWcmCpsifMutex.mutex);
    work = WCMi_GetSystemWork();
    if (work == 0) {
        OS_UnlockMutex(&gWcmCpsifMutex.mutex);
        OS_RestoreIrq(irq);
        return -1;
    }
    if (work->phase != WCM_PHASE_CONNECTED || work->resetting == 1) {
        OS_UnlockMutex(&gWcmCpsifMutex.mutex);
        OS_RestoreIrq(irq);
        return -4;
    }
    MI_CpuCopyBytes(src, work->sendBuffer, size);
    switch (WM_SetDCFData(WcmCpsifWmCallback, address, work->sendBuffer,
        (unsigned short)size)) {
    case WM_ERRCODE_SUCCESS:
    case WM_ERRCODE_FAILED:
    case WM_ERRCODE_ILLEGAL_STATE:
    case WM_ERRCODE_WM_DISABLE:
    case WM_ERRCODE_NO_DATASET:
    case WM_ERRCODE_INVALID_PARAM:
    case WM_ERRCODE_NO_CHILD:
    case WM_ERRCODE_FIFO_ERROR:
    default:
        OS_UnlockMutex(&gWcmCpsifMutex.mutex);
        OS_RestoreIrq(irq);
        return -5;
    case WM_ERRCODE_OPERATING:
        break;
    }
    OS_SleepThread(gWCM_SendDcfThreadQueue);
    switch (gWcmCpsifWork.sendResult) {
    case WM_ERRCODE_SUCCESS:
        break;
    case WM_ERRCODE_FAILED:
    default:
        OS_UnlockMutex(&gWcmCpsifMutex.mutex);
        OS_RestoreIrq(irq);
        return -5;
    }
    OS_UnlockMutex(&gWcmCpsifMutex.mutex);
    OS_RestoreIrq(irq);
    return size;
}
