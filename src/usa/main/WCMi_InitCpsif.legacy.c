#include <nitro/os_sync.h>
#include "../game/library_objects.h"

/* Seen here as one WcmCpsifWork, though it spans three data: gWcmCpsifWork (0x00, 4 bytes),
 * gWCM_SendDcfThreadQueue (0x04, 8 bytes) and gWcmCpsifMutex (0x0c: the mutex, then sendResult and
 * recvCallback). The code reaches the fields from the first one's address; with three separate
 * objects the bytes differ. */
extern WcmCpsifWork gWcmCpsifWork;
extern char gWcmCpsifMutex[]; /* gWcmCpsifWork.mutex */

void WCMi_InitCpsif(void) {
    if (gWcmCpsifWork.initialized != 0) {
        return;
    }
    gWcmCpsifWork.initialized = 1;
    gWcmCpsifWork.sendResult = 0;
    gWcmCpsifWork.sendQueueTail = 0;
    gWcmCpsifWork.sendQueueHead = 0;
    OS_InitMutex(gWcmCpsifMutex);
}
