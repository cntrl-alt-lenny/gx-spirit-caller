#include <nitro/os_thread.h>
#include <nitro/wcm.h>
#include "game/library_objects.h"

extern int WcmCpsifTryLockMutexInIRQ(void *mutex);
typedef union WmEvent WmEvent;
typedef void (*WmCallback)(WmEvent *event);
extern int WM_SetDCFData(WmCallback callback, const void *mac, void *data, unsigned int size);
extern void WcmCpsifUnlockMutexInIRQ(OSMutex *mutex);
extern void WcmCpsifKACallback(union WmEvent *event);
extern char gWcmCpsifMutex[]; /* the send mutex, WcmCpsifWork.mutex */

/* Sends an empty frame to the access point, to keep the connection. Skipped while another thread
 * sends. */
void WCMi_CpsifSendNullPacket(void) {
    WcmWork *work = WCMi_GetSystemWork();

    if (work == 0) {
        return;
    }
    if (work->phase != WCM_PHASE_CONNECTED) {
        return;
    }
    if (work->resetting == 1) {
        return;
    }
    if (WcmCpsifTryLockMutexInIRQ(gWcmCpsifMutex) == 0) {
        return;
    }
    if (WM_SetDCFData(WcmCpsifKACallback, work->bssDesc + 4, work->sendBuffer, 0) == 2) {
        return;
    }
    WcmCpsifUnlockMutexInIRQ((OSMutex *)gWcmCpsifMutex);
}
