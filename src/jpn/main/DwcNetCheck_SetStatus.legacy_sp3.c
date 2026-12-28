#include <nitro/os_sync.h>
#include "../game/dwc_http.h"

void DwcNetCheck_SetStatus(int status) {
    OS_LockMutex(&gDwcNetCheckWork->mutex);
    gDwcNetCheckWork->status = status;
    OS_UnlockMutex(&gDwcNetCheckWork->mutex);
}
