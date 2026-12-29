#include "../game/wcm_state.h"
#include "../game/wireless_mutex.h"

#include <nitro/os_sync.h>
#include "../game/library_objects.h"

void WCMi_InitCpsif(void) {
    if (gWcmCpsifWork.initialized != 0) {
        return;
    }
    gWcmCpsifWork.initialized = 1;
    gWcmCpsifWork.sendResult = 0;
    gWcmCpsifWork.sendQueueTail = 0;
    gWcmCpsifWork.sendQueueHead = 0;
    OS_InitMutex(&gWcmCpsifMutex.mutex);
}
