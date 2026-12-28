#include <nitro/os_sync.h>
#include "../game/dwc_http.h"

int DwcAuth_GetStatus(void) {
    int status;

    if (gDwcAuthWork == 0) {
        return DWC_AUTH_NOT_STARTED;
    }
    OS_LockMutex(&gDwcAuthWork->mutex);
    status = gDwcAuthWork->status;
    OS_UnlockMutex(&gDwcAuthWork->mutex);
    return status;
}
