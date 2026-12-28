#include <nitro/os_sync.h>
#include "../game/dwc_http.h"

int DwcNetCheck_GetStatus(void) {
    int status;

    OS_LockMutex(&gDwcNetCheckWork->mutex);
    status = gDwcNetCheckWork->status;
    OS_UnlockMutex(&gDwcNetCheckWork->mutex);
    return status;
}
