#include <nitro/types.h>
#include <nitro/os_sync.h>
#include "../game/dwc_http.h"

void DwcAuth_SetStatus(int status) {
    OS_LockMutex(&gDwcAuthWork->mutex);
    gDwcAuthWork->status = status;
    OS_UnlockMutex(&gDwcAuthWork->mutex);
}
