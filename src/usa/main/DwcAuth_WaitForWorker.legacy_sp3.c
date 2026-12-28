#include <nitro/os_sync.h>
#include "../game/dwc_http.h"

void DwcAuth_WaitForWorker(void) {
    if (gDwcAuthWork->thread.id == 0) {
        return;
    }
    OS_JoinThread(&gDwcAuthWork->thread);
}
