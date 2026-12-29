#include "../game/dwc_auth_text.h"
#include "../game/dwc_http.h"

void DwcAuth_FreeResources(void) {
    if (gDwcAuthWork == 0) {
        return;
    }

    DwcHttpFreeFunc freeFunc = gDwcAuthWork->config.free;

    if (gDwcAuthWork->http != 0) {
        DwcHttp_CleanupRequest(gDwcAuthWork->http);
    }
    freeFunc(gDwcAuthFreeWorkTag, gDwcAuthWork, 0);
    gDwcAuthWork = 0;
}
